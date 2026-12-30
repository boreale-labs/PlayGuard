// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/linked_flow.hpp"

#include <aurore.hpp>

#include <algorithm>
#include <chrono>
#include <format>
#include <map>
#include <optional>
#include <set>
#include <utility>

#include "action/group_activity.hpp"
#include "action/history_flow.hpp"
#include "action/settings_facts.hpp"
#include "action/sync_agent.hpp"
#include "action/sync_flow.hpp"
#include "action/sync_id.hpp"
#include "action/week_budget_flow.hpp"
#include "app.hpp"
#include "core/local_time.h"
#include "core/platform.h"
#include "core/playstats.h"
#include "ui/play_ui.hpp"
#include "util/agent_client.hpp"
#include "util/date.hpp"
#include "util/group_history_store.hpp"
#include "util/group_store.hpp"
#include "util/klog.hpp"
#include "util/people_store.hpp"
#include "util/rules_store.hpp"
#include "util/settings_lines.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;
using linked_logic::Change;
using linked_logic::Console;

namespace linked_flow
{

namespace
{
// A console id as a journal may show it: its last two digits.
const char* tail(const std::string& id)
{
    return id.size() == SYNC_ID_LEN ? id.c_str() + SYNC_ID_LEN - 2 : "??";
}

std::string self_id(const linked_logic::View& view)
{
    if (sync_group_console_ok(view.self.c_str())) return view.self;
    SyncConf c = sync_files::load();
    sync_id::resolve(c);
    return sync_conf_id_valid(c.console_id) ? std::string(c.console_id) : std::string();
}

// Read-only mode, then the PIN: as for any change of the console's rules.
bool allowed(const char* what)
{
    if (ui::refuse_read_only()) {
        klog::info("group", "{}: refused, read-only mode", what);
        return false;
    }
    if (const Result gate = core_change_allowed(); R_FAILED(gate)) {
        klog::info("group", "{}: refused (0x{:08X})", what, (unsigned)gate);
        ui::refuse(gate);
        return false;
    }
    return true;
}

bool has_rule(const rules_file::Rules& r)
{
    return r.week_budget_min > 0 || (r.breaks_interval_min > 0 && r.breaks_pause_min > 0);
}

// rules.json on, with the week the parent set: without it the agent tells the
// common time and lowers nothing. False, with `why`, when it could not be.
bool rules_on(std::string* why)
{
    rules_file::Rules r = rules_store::load();
    if (r.newer) {
        *why = "rules.json was written by a newer version";
        return false;
    }
    if (r.valid && r.active) {
        klog::verbose("group", "rules.json is already on");
        return true;
    }
    PtState pt = {};
    pctl_play_timer_query(&pt);
    if (!pt.valid) {
        *why = "playguard/linked/err/no_week"_i18n;
        return false;
    }
    // A file whose rules were off holds the week of the day they were turned off.
    r.valid = true;
    r.active = true;
    std::ranges::copy(week_budget_flow::parent_week(pt), r.nominal);
    // The callers passed allowed(); a rule is never written without it.
    if (R_FAILED(core_change_allowed())) return false;
    if (!rules_store::save(r, why)) return false;
    klog::info("group", "rules.json turned on for the group, from the console's week");
    return true;
}

// No link left: rules.json goes off again unless another rule keeps it on.
void rules_release()
{
    rules_file::Rules r = rules_store::load();
    if (!r.valid || r.newer || !r.active || has_rule(r)) return;
    r.active = false;
    std::string why;
    if (R_FAILED(core_change_allowed())) return;   // as in rules_on()
    if (rules_store::save(r, &why)) klog::info("group", "no link left and no other rule: rules.json turned off");
    else klog::warn("group", "rules.json could not be turned off: {}", why);
}

void tell_agent()
{
    if (!sync_agent::state().active) {
        klog::debug("group", "no session on the agent: it reads group.json at its next minute, or when PlayGuard closes");
        return;
    }
    sync_agent::ok(agent_client::reload(), "reload");
    klog::debug("group", "the agent was asked to read group.json again");
}

std::optional<Status> s_recent;
std::chrono::steady_clock::time_point s_recent_at;

// group.json written (rules.json first when a link holds), the history, the
// agent, the toast. False when nothing was saved (it said why).
bool commit(group_store::Loaded& l, const std::string& said)
{
    std::string why;
    bool holds = false;
    for (size_t i = 0; i < l.group.n_members; i++) holds |= l.group.members[i].state != SyncMember_Left;
    if (holds && !rules_on(&why)) {
        klog::error("group", "not saved: rules.json could not be turned on: {}", why);
        ui::error("playguard/linked/err/save"_i18n, why);
        return false;
    }
    if (!group_store::save(l, &why)) {
        ui::error("playguard/linked/err/save"_i18n, why);
        return false;
    }
    if (!holds) rules_release();
    // Nothing is kept of a console unlinked here; who plays goes with the group.
    people_store::prune(holds ? l.group : SyncGroup{});
    std::set<std::string> members;
    for (size_t i = 0; holds && i < l.group.n_members; i++)
        if (l.group.members[i].state != SyncMember_Left) members.insert(l.group.members[i].id);
    group_history_store::prune(members);
    group_activity::drop();
    s_recent.reset();
    history_flow::record_event("group", "", said);
    ui::notify(said);
    return true;
}

void refused(Change c)
{
    if (c == Change::OtherGroup) ui::info("playguard/linked/err/other_group"_i18n);
    else if (c == Change::Refused) ui::info("playguard/linked/err/full"_i18n);
}

void finish(const std::function<void()>& done)
{
    if (done) done();
}

// A setting of the group: `set` changes it (false: already so).
void setting(const char* what, const std::function<bool(SyncGroup&)>& set, const std::string& said, const std::function<void()>& done)
{
    if (!allowed(what)) return finish(done);
    group_store::Loaded l = group_store::load();   // read again: the agent may have changed it
    if (l.group.newer || !l.group.valid || !l.group.id[0]) {
        klog::warn("group", "{}: no group to set it on ({})", what, l.group.newer ? "a newer version's file" : "none");
        ui::info(l.group.newer ? "playguard/linked/err/newer"_i18n : "playguard/linked/err/no_group"_i18n);
        return finish(done);
    }
    const uint32_t rev = l.group.rev;
    if (!set(l.group)) {
        klog::debug("group", "{}: already so, nothing written", what);
        return finish(done);
    }
    klog::info("group", "{}: revision {} -> {}", what, rev, l.group.rev);
    commit(l, said);
    finish(done);
}

std::string minutes_text(uint16_t minutes)
{
    return minutes ? ui::fmt_played(minutes) : "playguard/common/off"_i18n;
}
}   // namespace

void watch()
{
    // rules.json as much as group.json: the week, the weekly limit and the
    // pauses saved here are what the agent tells the linked consoles.
    const auto tell = []() {
        s_recent.reset();
        tell_agent();
    };
    group_store::on_saved(tell);
    rules_store::on_saved(tell);
}

Status status()
{
    Status st;
    settings_rules::Facts facts;
    settings_facts::agent(facts);
    st.agent = facts.agent || sync_agent::state().active || agent_client::available();
    const sync_flow::Status link = sync_flow::status();
    st.link = link.enabled;
    st.online = link.running && link.link.state == SyncLink_Online;
    const group_store::Loaded l = group_store::load();
    st.group = l.group;
    st.newer = l.group.newer;
    const linked_logic::View view = linked_logic::parse_view(group_store::view_text());
    st.view_ok = view.valid;
    st.self = self_id(view);
    st.consoles = linked_logic::consoles(st.group, view);
    st.time_rev = view.time_rev;
    st.linked = linked_logic::linked_count(st.consoles);
    st.common = linked_logic::parse_common(group_store::common_text());
    st.today = linked_logic::today(st.group, st.common);
    klog::debug("group", "status: agent {}, link {} ({}), {} console(s) of which {} linked, settings revision {}, view {}", st.agent,
                st.link ? "on" : "off", st.online ? "online" : "not online", st.consoles.size(), st.linked, st.time_rev,
                st.view_ok ? "read" : "none");
    return st;
}

const Status& recent()
{
    const auto now = std::chrono::steady_clock::now();
    if (!s_recent || now - s_recent_at > std::chrono::seconds(3)) {
        s_recent = status();
        s_recent_at = now;
    }
    return *s_recent;
}

std::string name_of(const Console& c)
{
    return c.name.empty() ? aurore::getStr("playguard/linked/name_unknown", std::string(tail(c.id))) : c.name;
}

std::string name_of_id(const std::string& id)
{
    if (!sync_group_console_ok(id.c_str())) return "";
    for (const Console& c : linked_logic::parse_view(group_store::view_text()).consoles)
        if (c.id == id) return name_of(c);
    Console unknown;
    unknown.id = id;
    return name_of(unknown);
}

std::string model_of(const Console& c)
{
    // Product names, the same in every language.
    if (c.model == "switch2") return "Switch 2";
    if (c.model == "lite") return "Switch Lite";
    if (c.model == "oled") return "Switch OLED";
    if (c.model == "erista" || c.model == "mariko") return "Switch";
    return "";
}

std::string summary(const Status& st, bool* todo)
{
    if (todo) *todo = false;
    const size_t requests = (size_t)std::ranges::count_if(st.consoles, [](const Console& c) { return c.status == linked_logic::Status::Request; });
    if (requests > 0) {
        if (todo) *todo = true;
        return requests == 1 ? "playguard/linked/summary/request_one"_i18n : aurore::getStr("playguard/linked/summary/request", (int)requests);
    }
    if (st.linked == 0) {
        const bool waiting = std::ranges::any_of(st.consoles, [](const Console& c) { return c.status == linked_logic::Status::Waiting; });
        return waiting ? "playguard/linked/summary/waiting"_i18n : "playguard/common/off"_i18n;
    }
    std::vector<std::string> parts = { st.linked == 1 ? "playguard/linked/summary/linked_one"_i18n
                                                      : aurore::getStr("playguard/linked/summary/linked", (int)st.linked) };
    if (st.today.kind != linked_logic::Today::Kind::Off)
        parts.push_back(aurore::getStr("playguard/linked/per_day", ui::fmt_played((uint16_t)st.today.quota_min)));
    if (todo) *todo = st.common.valid && (st.common.conflict || (st.today.kind == linked_logic::Today::Kind::Known && !st.today.applied));
    return settings_lines::summary(parts);
}

std::string today_line(const Status& st)
{
    using Kind = linked_logic::Today::Kind;
    const linked_logic::Today& t = st.today;
    if (t.kind == Kind::Off) return "";
    const std::string quota = ui::fmt_played((uint16_t)t.quota_min);
    if (t.kind == Kind::Unknown) return aurore::getStr("playguard/linked/today_unknown", quota);
    if (t.others_min <= 0) return aurore::getStr("playguard/linked/today_none", quota);
    return aurore::getStr("playguard/linked/today", quota, ui::fmt_played((uint16_t)t.others_min));
}

std::string group_line(const Status& st)
{
    const std::string consoles = aurore::getStr("playguard/linked/settings_on", (int)st.linked + 1);
    const std::string today = today_short(st);
    return today.empty() ? consoles : settings_lines::summary({ consoles, today });
}

std::string today_short(const Status& st)
{
    using Kind = linked_logic::Today::Kind;
    const linked_logic::Today& t = st.today;
    if (t.kind == Kind::Off) return "";
    const std::string quota = ui::fmt_played((uint16_t)t.quota_min);
    if (t.kind != Kind::Known || t.others_min <= 0) return quota;
    return aurore::getStr("playguard/linked/today_short", quota, ui::fmt_played((uint16_t)t.others_min));
}

void ask(const Console& c, std::function<void()> done)
{
    klog::debug("group", "ask: console ..{}", tail(c.id));
    if (!allowed("ask")) return finish(done);
    const Status st = status();
    if (st.self.empty()) {
        klog::warn("group", "ask: this console has no id on the broker yet");
        ui::info("playguard/linked/err/no_id"_i18n);
        return finish(done);
    }
    uint8_t random[4] = {};
    if (!st.group.id[0] && !platform_random(random, sizeof(random))) {
        klog::error("group", "ask: no random bytes for the group's id");
        ui::error("playguard/sync/no_random"_i18n);
        return finish(done);
    }
    group_store::Loaded l = group_store::load();
    const Change change = linked_logic::ask(l.group, st.self, c.id, linked_logic::group_id(random));
    klog::info("group", "link asked of console ..{}: {}", tail(c.id),
               change == Change::Done ? "written" : change == Change::Nothing ? "already asked" : "refused");
    if (change == Change::Done) commit(l, aurore::getStr("playguard/linked/done/asked", name_of(c)));
    else refused(change);
    finish(done);
}

void accept(const Console& c, std::function<void()> done)
{
    klog::debug("group", "accept: console ..{}", tail(c.id));
    if (!allowed("accept")) return finish(done);
    const Status st = status();
    if (st.self.empty()) {
        ui::info("playguard/linked/err/no_id"_i18n);
        return finish(done);
    }
    group_store::Loaded l = group_store::load();
    std::vector<std::string> more;
    const Change change = linked_logic::accept(l.group, st.self, c, st.consoles, &more);
    klog::info("group", "request of console ..{}: {}, {} other console(s) of its group asked too", tail(c.id),
               change == Change::Done ? "accepted" : change == Change::OtherGroup ? "refused, linked in another group" : "not accepted",
               more.size());
    if (change == Change::Done)
        commit(l, aurore::getStr(more.empty() ? "playguard/linked/done/accepted" : "playguard/linked/done/accepted_more", name_of(c)));
    else refused(change);
    finish(done);
}

void leave(const Console& c, std::function<void()> done)
{
    klog::debug("group", "leave: console ..{} ({})", tail(c.id), (int)c.status);
    if (!allowed("leave")) return finish(done);
    const Status st = status();
    if (st.self.empty()) {
        ui::info("playguard/linked/err/no_id"_i18n);
        return finish(done);
    }
    group_store::Loaded l = group_store::load();
    const Change change = linked_logic::leave(l.group, st.self, c.id);
    const char* key = c.status == linked_logic::Status::Request ? "playguard/linked/done/refused"
                      : c.status == linked_logic::Status::Waiting ? "playguard/linked/done/taken_back" : "playguard/linked/done/unlinked";
    klog::info("group", "console ..{}: {}", tail(c.id), change == Change::Done ? "left (unlinked, refused or taken back)" : "nothing to leave");
    if (change == Change::Done) commit(l, aurore::getStr(key, name_of(c)));
    else refused(change);
    finish(done);
}

void set_offline_cap(uint16_t minutes, std::function<void()> done)
{
    setting("offline buffer", [minutes](SyncGroup& g) { return sync_group_set_offline_cap(&g, minutes); },
            aurore::getStr("playguard/linked/done/cap", ui::fmt_played(minutes)), done);
}

void set_reserved(uint16_t minutes, std::function<void()> done)
{
    setting("reserved part", [minutes](SyncGroup& g) { return sync_group_set_reserved(&g, minutes); },
            aurore::getStr("playguard/linked/done/reserved", minutes_text(minutes)), done);
}

People people(const Status& st)
{
    People p;
    if (!st.group.valid || !st.group.id[0] || st.newer || st.self.empty()) return p;
    std::vector<std::string> consoles = { st.self };
    for (const Console& c : st.consoles)
        if (c.status == linked_logic::Status::Linked) consoles.push_back(c.id);
    if (consoles.size() < 2) return p;
    p.shown = true;
    p.self = st.self;

    PlayAccount buf[PLAYSTATS_MAX_ACCOUNTS];
    Result      rc = 0;
    const size_t n = playstats_accounts(buf, PLAYSTATS_MAX_ACCOUNTS, &rc);
    if (R_FAILED(rc)) klog::warn("people", "this console's accounts not read (0x{:08X})", (unsigned)rc);
    std::vector<people_logic::Account> accounts;
    for (size_t i = 0; i < n; i++)
        accounts.push_back({ st.self, std::format("{:016x}{:016x}", buf[i].uid[0], buf[i].uid[1]), buf[i].nickname });
    for (const Console& c : st.consoles) {
        if (c.status != linked_logic::Status::Linked) continue;
        const std::vector<people_logic::Account> theirs = people_logic::parse_names(c.id, people_store::names_text(c.id));
        if (theirs.empty()) p.waiting.push_back(name_of(c));
        accounts.insert(accounts.end(), theirs.begin(), theirs.end());
        p.consoles[c.id] = name_of(c);
    }
    const people_store::Loaded l = people_store::load();
    p.newer = l.people.newer;
    // A table left from another group is not this group's.
    SyncPeople table = l.people;
    if (std::string_view(table.group) != st.group.id) sync_people_clear(&table);
    p.view = people_logic::view(table, accounts, consoles);
    p.proposals = people_logic::proposals(p.view);
    klog::debug("people", "{} account(s) of {} console(s): {} person(s), {} apart, {} not matched, {} proposal(s), {} console(s) without accounts",
                accounts.size(), consoles.size(), p.view.persons.size(), p.view.apart.size(), p.view.unmatched.size(), p.proposals.size(),
                p.waiting.size());
    return p;
}

void change_people(const std::function<bool(SyncPeople&, const people_logic::NewId&)>& change, const std::string& said,
                   std::function<void()> done)
{
    if (!allowed("who plays")) return finish(done);
    const Status st = status();
    group_store::Loaded g = group_store::load();
    if (g.group.newer || !g.group.valid || !g.group.id[0] || st.self.empty()) {
        klog::warn("people", "no group to match accounts in");
        ui::info(g.group.newer ? "playguard/linked/err/newer"_i18n : "playguard/linked/err/no_group"_i18n);
        return finish(done);
    }
    people_store::Loaded l = people_store::load();   // read again: the agent may have taken a newer one
    if (l.people.newer) {
        ui::info("playguard/linked/people/newer"_i18n);
        return finish(done);
    }
    if (std::string_view(l.people.group) != g.group.id) {
        sync_people_clear(&l.people);
        l.raw.clear();
    }
    bool failed = false;
    const people_logic::NewId new_id = [&failed]() {
        uint8_t random[4] = {};
        if (!platform_random(random, sizeof(random))) failed = true;
        return linked_logic::group_id(random);
    };
    const bool changed = change(l.people, new_id);
    if (failed) {
        klog::error("people", "no random bytes for a person's id");
        ui::error("playguard/sync/no_random"_i18n);
        return finish(done);
    }
    if (!changed) {
        klog::debug("people", "already so, or no room: nothing written");
        ui::info("playguard/linked/people/not_possible"_i18n);
        return finish(done);
    }
    sync_people_stamp(&l.people, g.group.id, st.self.c_str());
    std::string why;
    if (!people_store::save(l, &why)) {
        ui::error("playguard/linked/err/save"_i18n, why);
        return finish(done);
    }
    history_flow::record_event("group", "", said);
    tell_agent();
    ui::notify(said);
    finish(done);
}

void save_again(std::function<void()> done)
{
    setting("save again", [](SyncGroup& g) {
        g.rev++;   // the same settings, as a revision above the other console's
        return true;
    }, "playguard/linked/done/saved_again"_i18n, done);
}

namespace
{
int64_t today_number()
{
    u64 now = 0;
    LocalTime local{};
    if (!time_local_now(&now, &local) || !now) return 0;
    return date::days_from_civil({ local.year, local.month, local.day });
}
}   // namespace

History history(const std::string& console)
{
    History h;
    h.today    = today_number();
    h.choice   = group_activity::choice_of(group_history_store::text(), console, h.today);
    h.progress = group_activity::progress(group_history_store::index_text(console));
    return h;
}

std::string back_words(const group_activity::Choice& c)
{
    using group_activity::Back;
    switch (c.back) {
        case Back::None: return "playguard/linked/history/none"_i18n;
        case Back::All: return "playguard/linked/history/all"_i18n;
        case Back::Recent: return "playguard/linked/history/recent"_i18n;
        default: return aurore::getStr("playguard/linked/history/from", ui::day_text(c.from));
    }
}

void set_history(const Console& c, group_activity::Back back, std::function<void()> done)
{
    if (!allowed("how far back")) return finish(done);
    const int64_t today = today_number();
    if (!today) {
        klog::warn("group", "history choice not saved: the date is not known");
        ui::error("playguard/linked/err/save"_i18n, "");
        return finish(done);
    }
    std::string why;
    if (!group_history_store::choose(c.id, back, today, &why)) {
        ui::error("playguard/linked/err/save"_i18n, why);
        return finish(done);
    }
    const std::string said = aurore::getStr("playguard/linked/history/done", name_of(c),
                                            back_words(group_activity::choice_of(group_history_store::text(), c.id, today)));
    klog::info("group", "history of console ··{}: choice {}", tail(c.id), (int)back);
    group_activity::drop();
    s_recent.reset();
    history_flow::record_event("group", "", said);
    ui::notify(said);
    tell_agent();   // it reads the choice at its next turn: now
    finish(done);
}

}   // namespace linked_flow

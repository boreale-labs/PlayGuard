// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/full_backup_flow.hpp"

#include <algorithm>
#include <aurore.hpp>
#include <cstring>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/hooks.hpp>
#include <aurore/cadran/ui/live_prefs.hpp>

#include "action/backup_flow.hpp"
#include "action/game_cover.hpp"
#include "action/game_rename.hpp"
#include "action/history_flow.hpp"
#include "action/homebrews.hpp"
#include "action/partial_restore_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/sync_flow.hpp"
#include "action/sync_id.hpp"
#include "action/week_budget_flow.hpp"
#include "app.hpp"
#include "core/led.h"
#include "ui/haptics.hpp"
#include "ui/play_ui.hpp"
#include "ui/wait_ui.hpp"
#include "util/account_totals.hpp"
#include "util/activity_archive.hpp"
#include "util/app_paths.hpp"
#include "util/config.hpp"
#include "util/critical_section.hpp"
#include "util/file_limit.hpp"
#include "util/full_backup.hpp"
#include "util/keep_awake.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/profiles.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;
namespace part = full_backup::part;

namespace full_backup_flow
{

namespace
{
bool s_busy = false;   // one at a time (UI thread)

// A part's name, the screens' own where they have one.
std::string label_of(const std::string& id)
{
    if (id == part::ACTIVITY) return "playguard/full_backup/item_activity"_i18n;
    if (id == part::OWNERS) return "playguard/activity/homebrew/title"_i18n;
    if (id == part::NAMES) return "playguard/full_backup/item_names"_i18n;
    if (id == part::COVERS) return "playguard/full_backup/item_covers"_i18n;
    if (id == part::PROFILES) return "playguard/play_timer/profiles"_i18n;
    if (id == part::RULES) return "playguard/play_timer/section_breaks"_i18n + " · " + "playguard/week_budget/title"_i18n;
    return "playguard/full_backup/item_settings"_i18n;
}

std::tm local_tm()
{
    const LocalTime t = ui::local_now();
    std::tm out{};
    out.tm_year = t.year - 1900, out.tm_mon = t.month - 1, out.tm_mday = t.day;
    out.tm_hour = t.hour, out.tm_min = t.minute, out.tm_sec = t.second;
    return out;
}

// What the UI thread knows of the console, and what it will write.
struct Now
{
    full_backup::Console console;
    std::shared_ptr<const PlayStats> known;   // the last read: the names and the deleted games
    std::string controls, shared;
    std::vector<uint16_t> week;
    std::tm at{};
};

Now read_now()
{
    Now n;
    n.at = local_tm();
    n.console.system = paths::nand_key();
    n.console.switch2 = app::switch2();
    SyncConf conf = sync_files::load();
    // Only the id made from the console itself: one kept on the SD card says
    // nothing of the console the card is in.
    const char* source = sync_id::resolve(conf);
    if (std::string_view(source) == "nand") n.console.id = conf.console_id;
    for (const PlayAccount& a : play_data::accounts()) n.console.accounts.push_back({ play_data::key_of(&a), a.nickname });
    n.known = play_data::latest("");
    PtState pt;
    pctl_play_timer_query(&pt);
    if (pt.valid) {   // what rules turned on by a restore start from
        const auto week = week_budget_flow::parent_week(pt);
        n.week.assign(week.begin(), week.end());
    }
    const backup::Snapshot s = backup_flow::capture();
    if (!s.empty()) n.controls = backup::to_json(s);
    config::Snapshot files;
    if (config::snapshot(files)) n.shared = files.shared;
    klog::debug("backup", "full backup: system {}, console id from {}, {} account(s), limits {}", n.console.system, source,
                n.console.accounts.size(), n.week.empty() ? "not read" : "read");
    return n;
}

// Games asked between two writes of the times per account: a backup stopped
// half-way (the app closing) leaves that much less to ask the next time.
constexpr size_t KEEP_EVERY = 20;

// What the times per account were read for: the console's accounts. "" when
// they, or a name, could not be read.
std::string accounts_of(const Now& n)
{
    std::string out;
    for (const full_backup::Account& a : n.console.accounts) {
        if (a.nickname.empty()) return "";
        out += a.uid + "=" + a.nickname + "\n";
    }
    return out;
}

// The console's all-time figures, per game and account. On the queue the
// play data is read on (aurore::async): one reader of the console at a time.
// An account's share is asked only of a game played since the last backup.
void read_totals(Now& n)
{
    auto stats = std::make_unique<PlayStats>();
    playstats_remember(n.known.get());
    playstats_fetch(stats.get());
    if (R_FAILED(stats->rc) || R_FAILED(stats->stats_rc) || playstats_cancelled()) {
        klog::warn("backup", "full backup: the console's totals are not read ({:#010x}, {:#010x})", (unsigned)stats->rc, (unsigned)stats->stats_rc);
        return;
    }
    auto name = [](const GameStat& g) { return std::string(g.name, strnlen(g.name, sizeof g.name)); };
    account_totals::Store kept(paths::nand_cache_dir() + "/account_totals.json", accounts_of(n));
    const auto keep = [&kept]() {
        std::string error;
        if (!kept.save(&error)) klog::warn("backup", "full backup: the times per account are not kept: {}", error);
    };
    size_t asked = 0, reused = 0;
    bool whole = true;
    for (u32 i = 0; i < stats->count && i < PLAYSTATS_MAX && !playstats_cancelled(); i++) {
        const GameStat& g = stats->games[i];
        if (!g.totals_ok) continue;
        const std::string id = activity_archive::row_id(g.app_id);
        n.console.totals.push_back({ id, name(g), "", g.total_s, g.launches, g.first_played, g.last_played });
        const account_totals::Stamp stamp { g.total_s, g.launches, g.last_played };
        auto shares = kept.get(id, stamp);
        if (shares) {
            reused++;
        } else {
            AccountPlay each[PLAYSTATS_MAX_ACCOUNTS];
            Result rc = 0;
            const size_t count = playstats_by_account(g.app_id, each, PLAYSTATS_MAX_ACCOUNTS, &rc);
            shares.emplace();
            for (size_t a = 0; a < count; a++) shares->push_back({ each[a].nickname, each[a].total_s, each[a].launches });
            if (R_FAILED(rc)) whole = false;
            else kept.put(id, stamp, *shares);
            if (++asked % KEEP_EVERY == 0) keep();
        }
        for (const account_totals::Share& s : *shares) n.console.totals.push_back({ id, name(g), s.nickname, s.seconds, s.launches, 0, 0 });
    }
    keep();
    n.console.totals_ok = !playstats_cancelled();
    if (!whole) klog::warn("backup", "full backup: some games' time per account is not read");
    klog::info("backup", "full backup: {} total(s) read, per account: {} game(s) asked, {} unchanged", n.console.totals.size(), asked, reused);
}

// Off the UI thread. Its path, "" and why.
std::string write_file(const Now& n, bool before, std::string* error)
{
    ui::settle_writes();   // what was just chosen is on the SD card
    const std::string bytes = full_backup::make(n.at, app::version(), n.console, n.controls, n.shared, before, error);
    return bytes.empty() ? "" : full_backup::save(bytes, n.at, before, error);
}

void finished(bool ok)
{
    s_busy = false;
    led_work_end(ok);
    ui::haptic(ok ? haptics::Event::DONE : haptics::Event::ERROR);
}

void failed(const std::string& what, const std::string& why)
{
    finished(false);
    led_ack();   // the dialog is the user seeing it
    ui::error(what, why);
}

// --- the restore --------------------------------------------------------------------

struct Restore
{
    std::string name;   // the file's, without ".zip"
    full_backup::Contents from;
    Now now;
    full_backup::Origin origin = full_backup::Origin::Unknown;
    std::map<std::string, std::string> accounts;   // there -> here ("" none), as shown
    full_backup::Choice choice;
    full_backup::Report report;
    backup::Snapshot controls;
    bool has_controls = false;
    std::function<void()> refresh;
};
using RestorePtr = std::shared_ptr<Restore>;

const std::set<std::string> PARTS = { part::ACTIVITY, part::OWNERS, part::NAMES, part::COVERS, part::PROFILES, part::RULES, part::SETTINGS };
constexpr const char* CONTROLS = "controls";

bool same_console(const Restore& r) { return r.origin == full_backup::Origin::Same; }

// The settings of config.json, on the UI thread: merged over what is there
// now, written, read again.
bool restore_settings(const Restore& r)
{
    if (!ui::save_config_now()) return false;   // nothing older left to be written after
    config::Snapshot files;
    if (!config::snapshot(files)) return false;
    size_t changes = 0;
    files.shared = full_backup::settings_into(files.shared, r.from.pack.files.at("settings.json"), &changes, r.now.console.switch2);
    if (files.shared.empty() || !config::write(files)) return false;
    config::load();
    klog::info("backup", "restore: {} setting(s) put back", changes);
    return true;
}

// The link with the other consoles does not come back with a restore: how to make it again.
void explain_relink(const Restore& r)
{
    if (!full_backup::needs_relink(r.from, r.now.console)) return;
    klog::info("backup", "restore: the backup's console was linked, this one is not: how to link again is told");
    ui::info(aurore::getStr("playguard/full_backup/relink"));
}

// The screens read again, then the parental controls.
void after_restore(const RestorePtr& r, const std::vector<std::string>& ids, full_backup::Report report)
{
    const auto chosen = [&](const char* id) { return std::find(ids.begin(), ids.end(), id) != ids.end(); };
    std::string problems;
    const auto problem = [&](const char* id, const std::string& why) {
        problems += (problems.empty() ? "" : "\n") + label_of(id) + (why.empty() ? "" : ": " + why);
    };
    for (const auto& [id, p] : report)
        if (!p.error.empty()) problem(id.c_str(), p.error);
    const std::string language = config::get().look.language, size = config::get().look.text_size, density = config::get().look.density;
    bool look = false;
    if (chosen(part::SETTINGS)) {
        look = restore_settings(*r);
        if (!look && report[part::SETTINGS].error.empty()) problem(part::SETTINGS, "");
    }
    homebrews::reload();
    game_rename::reload();
    game_cover::reload();
    profiles::reload();
    sync_flow::profiles_changed();
    play_data::owners_changed({});
    history_flow::record_event("restore", "", r->from.created);
    finished(problems.empty());
    if (look) {
        if (ui::hooks::get().save_prefs) ui::hooks::get().save_prefs();   // the look the other homebrews share too
        live_prefs::apply_theme();
        const auto& now = config::get().look;
        if (now.language != language || now.text_size != size || now.density != density) live_prefs::language_changed();
    }
    // After the screens are built again, when the language changed.
    aurore::sync([r, problems, controls = chosen(CONTROLS), look]() {
        if (r->refresh) r->refresh();
        if (!problems.empty()) {
            led_ack();
            ui::error("playguard/full_backup/restore_err"_i18n, problems);
        } else ui::notify(aurore::getStr(look ? "playguard/full_backup/restored_settings" : "playguard/full_backup/restored"), ui::Toast::Done);
        if (controls) backup_flow::restore(r->controls, r->refresh);
        explain_relink(*r);
    });
}

void apply(const RestorePtr& r, const std::vector<std::string>& ids)
{
    // The parental controls alone: their own list asks, writes and is undone
    // from the history; nothing else changes.
    if (ids.size() == 1 && ids.front() == CONTROLS) {
        backup_flow::restore(r->controls, r->refresh);
        return explain_relink(*r);
    }
    if (s_busy) return;
    if (!pin_lock::confirm()) {
        klog::info("backup", "restore refused: no PIN");
        return ui::refuse(pin_lock::refusal_text());
    }
    s_busy = true;
    led_work_begin();
    ui::notify("playguard/full_backup/restoring"_i18n);
    r->now.at = local_tm();
    ui::in_background("full restore", [r, ids]() {
        keep_awake::Guard awake("full restore");
        critical_section::Guard critical("full restore");
        std::string error;
        const std::string kept = write_file(r->now, true, &error);
        if (kept.empty()) {
            klog::error("backup", "restore given up: the state before is not kept ({})", error);
            aurore::sync([error]() { failed("playguard/full_backup/before_err"_i18n, error); });
            return;
        }
        full_backup::prune_before();
        const std::set<std::string> parts(ids.begin(), ids.end());
        auto report = std::make_shared<full_backup::Report>(full_backup::restore(r->from, r->now.console, r->choice, parts, true));
        aurore::sync([r, ids, report]() { after_restore(r, ids, std::move(*report)); });
    });
}

partial_restore::Item item_of(const std::string& id, const full_backup::Part& p)
{
    partial_restore::Item it;
    it.id = id;
    it.label = label_of(id);
    const size_t known = p.changes + p.skipped;
    const size_t same = id == part::ACTIVITY ? p.kept : p.in_backup > known ? p.in_backup - known : 0;
    it.now = aurore::getStr("playguard/full_backup/now", (int)same);
    it.then = p.changes ? aurore::getStr("playguard/full_backup/then", (int)p.changes) : it.now;
    if (p.changes && p.carried_s) it.then += " · " + aurore::getStr("playguard/full_backup/carried", ui::fmt_duration(p.carried_s));
    if (p.changes && p.skipped) it.then += " · " + aurore::getStr("playguard/full_backup/left_out", (int)p.skipped);
    if (!p.changes && (p.skipped || !p.error.empty())) {   // there, and nothing of it to be written
        it.then = aurore::getStr("playguard/full_backup/left_out", (int)std::max<size_t>(p.skipped, 1));
        it.restorable = false;
        it.note = p.error;
    }
    return it;
}

void show_parts(const RestorePtr& r)
{
    partial_restore_flow::Request req;
    req.title = "playguard/full_backup/section"_i18n + " · " + r->from.created;
    for (const char* id : { part::ACTIVITY, part::OWNERS, part::NAMES, part::COVERS, part::PROFILES, part::RULES, part::SETTINGS })
        if (const auto it = r->report.find(id); it != r->report.end()) req.items.push_back(item_of(id, it->second));
    if (r->has_controls) {
        partial_restore::Item it;
        it.id = CONTROLS;
        it.label = "playguard/full_backup/item_controls"_i18n;
        it.now = "playguard/full_backup/controls_now"_i18n;
        it.then = "playguard/full_backup/controls_then"_i18n;
        req.items.push_back(std::move(it));
    }
    req.apply = [r](const std::vector<std::string>& ids) { apply(r, ids); };
    partial_restore_flow::run(std::move(req));
}

// What the whole of it would do, before the parts.
void show_summary(const RestorePtr& r)
{
    std::string body = aurore::getStr("playguard/full_backup/summary", r->from.created, r->from.pack.version);
    if (const auto it = r->report.find(part::ACTIVITY); it != r->report.end()) {
        body += "\n\n" + aurore::getStr(same_console(*r) ? "playguard/full_backup/summary_same" : "playguard/full_backup/summary_import");
        if (it->second.overlap_days) body += "\n" + aurore::getStr("playguard/full_backup/summary_overlap", (int)it->second.overlap_days);
    }
    body += "\n\n" + "playguard/full_backup/summary_before"_i18n;
    ui::confirm(body, "playguard/full_backup/summary_continue"_i18n, [r]() { show_parts(r); });
}

void preview(const RestorePtr& r)
{
    r->choice.origin = r->origin;
    r->choice.accounts = full_backup::match_accounts(r->from, r->now.console, r->accounts);
    const LocalTime t = ui::local_now();
    r->choice.source = activity_archive::batch_source(r->name, { t.year, t.month, t.day });
    r->choice.week = r->now.week;
    r->choice.shared = r->now.shared;
    ui::in_background("full backup preview", [r]() {
        ui::settle_writes();
        r->report = full_backup::restore(r->from, r->now.console, r->choice, PARTS, false);
        if (ui::quitting()) return;
        aurore::sync([r]() { show_summary(r); });
    });
}

// The backup's accounts, each with the one here it goes to; pressed, another
// is chosen.
void ask_accounts(const RestorePtr& r, int focus = -1)
{
    const auto& theirs = r->from.console.accounts;
    if (theirs.empty() || r->now.console.accounts.empty()) return preview(r);
    std::vector<std::string> labels, details, icons;
    for (const auto& a : theirs) {
        const std::string& to = r->accounts[a.nickname];
        labels.push_back(a.nickname);
        details.push_back(to.empty() ? "playguard/full_backup/account_keep"_i18n : to);
        icons.push_back("user");
    }
    labels.push_back("playguard/full_backup/accounts_go"_i18n);
    details.emplace_back();
    icons.push_back("check");
    ui::pick("playguard/full_backup/accounts_title"_i18n, labels, focus < 0 ? (int)theirs.size() : focus,
             [r](int i) {
                 const auto& listed = r->from.console.accounts;
                 if ((size_t)i >= listed.size()) return preview(r);
                 const std::string who = listed[(size_t)i].nickname;
                 std::vector<std::string> here = { "playguard/full_backup/account_keep"_i18n };
                 int selected = 0;
                 for (const auto& a : r->now.console.accounts) {
                     if (a.nickname == r->accounts[who]) selected = (int)here.size();
                     here.push_back(a.nickname);
                 }
                 ui::pick(aurore::getStr("playguard/full_backup/account_pick", who), here, selected, [r, who, here, i](int to) {
                     r->accounts[who] = to > 0 ? here[(size_t)to] : "";
                     klog::debug("backup", "restore: account {} of the backup {}", i, to > 0 ? "given to one here" : "kept as it is named");
                     ask_accounts(r, i);
                 });
             },
             false, details, icons);
}

void ask_origin(const RestorePtr& r)
{
    const auto go = [r]() {
        const full_backup::Accounts found = full_backup::match_accounts(r->from, r->now.console);
        for (const auto& a : r->from.console.accounts) {
            const auto it = found.names.find(a.nickname);
            r->accounts[a.nickname] = it == found.names.end() ? "" : it->second;
        }
        if (same_console(*r)) preview(r);
        else ask_accounts(r);
    };
    if (r->origin != full_backup::Origin::Unknown) return go();
    ui::pick("playguard/full_backup/origin_ask"_i18n, { "playguard/full_backup/origin_same"_i18n, "playguard/full_backup/origin_other"_i18n }, 0,
             [r, go](int i) {
                 r->origin = i == 0 ? full_backup::Origin::Same : full_backup::Origin::Other;
                 klog::info("backup", "restore: the parent says the backup is {}", i == 0 ? "this console's" : "another's");
                 go();
             },
             false, { "playguard/full_backup/origin_same_detail"_i18n, "playguard/full_backup/origin_other_detail"_i18n });
}

const char* reason_of(backup_pack::Status st)
{
    switch (st) {
        case backup_pack::Status::Newer:   return "playguard/full_backup/err_newer";
        case backup_pack::Status::TooBig:  return "playguard/full_backup/err_big";
        case backup_pack::Status::Damaged: return "playguard/full_backup/err_damaged";
        default:                           return "playguard/full_backup/err_other";
    }
}

// The backup against the console, on the queue the play data is read on.
void compare(const RestorePtr& r)
{
    read_totals(r->now);
    r->origin = full_backup::origin(r->from, r->now.console);
    r->has_controls = !r->from.controls.empty() && backup::from_json(r->from.controls, r->controls) && !r->controls.empty();
    klog::debug("backup", "full backup: origin {}, parental controls {}", (int)r->origin, r->has_controls ? "in it" : "not in it");
}

void open_file(const std::string& name, std::function<void()> refresh)
{
    auto r = std::make_shared<Restore>();
    r->name = name.substr(0, name.rfind(".zip"));
    r->refresh = std::move(refresh);
    r->now = read_now();
    klog::info("backup", "full backup {} chosen", name);
    aurore::async([r, name]() {
        std::string bytes;
        const file_limit::Read got = file_limit::read_whole(paths::full_backups_dir() + "/" + name, backup_pack::MAX_BYTES, bytes);
        const char* why = got == file_limit::Read::TooBig ? "playguard/full_backup/err_big" : got != file_limit::Read::Ok ? "playguard/full_backup/err_read" : nullptr;
        if (!why) {
            const backup_pack::Status st = full_backup::open(bytes, &r->from);
            if (st != backup_pack::Status::Ok) why = reason_of(st);
        }
        if (why) {
            klog::warn("backup", "full backup {} refused: {}", name, why);
            aurore::sync([why]() { ui::error("playguard/full_backup/err_title"_i18n, aurore::getStr(why)); });
            return;
        }
        compare(r);
        if (playstats_cancelled()) return;
        aurore::sync([r]() { ask_origin(r); });
    });
}
}   // namespace

void save_now(std::function<void()> done)
{
    if (s_busy) return;
    if (!pin_lock::confirm()) {
        klog::info("backup", "full backup refused: no PIN");
        return ui::refuse(pin_lock::refusal_text());
    }
    s_busy = true;
    led_work_begin();
    ui::notify("playguard/full_backup/saving"_i18n);
    auto now = std::make_shared<Now>(read_now());
    aurore::async([now, done = std::move(done)]() {
        keep_awake::Guard awake("full backup");
        critical_section::Guard critical("full backup");
        read_totals(*now);
        std::string error;
        const std::string path = write_file(*now, false, &error);
        aurore::sync([path, error, done]() {
            if (path.empty()) failed("playguard/full_backup/save_err"_i18n, error);
            else {
                finished(true);
                ui::notify(aurore::getStr("playguard/full_backup/saved", path), ui::Toast::Done);
            }
            if (done) done();
        });
    });
}

void choose_and_restore(std::function<void()> refresh)
{
    if (ui::refuse_read_only() || s_busy) return;
    if (!pin_lock::confirm()) {
        klog::info("backup", "restore of a full backup refused: no PIN");
        return ui::refuse(pin_lock::refusal_text());
    }
    const auto names = std::make_shared<const std::vector<std::string>>(full_backup::list());
    klog::debug("backup", "{} full backup(s) on the SD card", names->size());
    if (names->empty()) return ui::info(aurore::getStr("playguard/full_backup/none", paths::full_backups_dir()));
    std::vector<std::string> labels, details, icons;
    for (const std::string& name : *names) {
        labels.push_back(name);
        details.push_back(full_backup::is_before(name) ? "playguard/full_backup/before_label"_i18n : "");
        icons.push_back(full_backup::is_before(name) ? "history" : "save");
    }
    ui::pick("playguard/full_backup/pick_title"_i18n, labels, 0, [names, refresh](int i) { open_file((*names)[(size_t)i], refresh); }, false, details, icons);
}

std::vector<Kind> kinds()
{
    // In full_backup::part_ids' order.
    const std::vector<Kind> named = {
        { part::ACTIVITY, "playguard/server/parts/activity"_i18n, "history" },
        { full_backup::CONTROLS, "playguard/server/parts/controls"_i18n, "shield" },
        { part::RULES, "playguard/server/parts/rules"_i18n, "timer" },
        { part::PROFILES, "playguard/server/parts/profiles"_i18n, "list" },
        { part::SETTINGS, "playguard/server/parts/settings"_i18n, "settings" },
        { part::NAMES, "playguard/server/parts/names"_i18n, "tag" },
        { part::COVERS, "playguard/server/parts/covers"_i18n, "eye" },
        { part::OWNERS, "playguard/server/parts/owners"_i18n, "users" },
    };
    return named;
}

bool make(std::string* bytes, std::string* print, std::vector<std::string>* parts, std::string* why)
{
    // No PIN here: the caller asked, or the parent agreed to one a day.
    const auto asked = ui::from_ui<std::shared_ptr<Now>>([]() { return s_busy ? nullptr : std::make_shared<Now>(read_now()); });
    if (!asked || !*asked) {
        *why = asked ? "another backup or restore is under way" : "PlayGuard is closing";
        klog::warn("backup", "full backup not made: {}", *why);
        return false;
    }
    const std::shared_ptr<Now> now = *asked;
    // The console's totals go with the play history only.
    const bool history = !parts || std::find(parts->begin(), parts->end(), part::ACTIVITY) != parts->end();
    if (history && !ui::from_queue<bool>([now]() { return read_totals(*now), true; })) {
        *why = "PlayGuard is closing";
        return false;
    }
    ui::settle_writes();   // what was just chosen is on the SD card
    *bytes = full_backup::make(now->at, app::version(), now->console, now->controls, now->shared, false, why, print, parts);
    return !bytes->empty();
}

std::vector<Line> contents(const std::string& bytes)
{
    std::vector<Line> out;
    for (const full_backup::Held& held : full_backup::holds(bytes)) {
        std::string name = held.id == full_backup::CONTROLS ? "playguard/full_backup/item_controls"_i18n : label_of(held.id);
        if (held.count > 1)
            name += " (" + (held.id == part::ACTIVITY ? aurore::getStr("playguard/clock/days", (unsigned long long)held.count) : std::to_string(held.count)) + ")";
        out.push_back({ std::move(name), held.bytes });
    }
    return out;
}

std::shared_ptr<const full_backup::Contents> read(const std::string& bytes, std::string* why)
{
    auto from = std::make_shared<full_backup::Contents>();
    const backup_pack::Status st = full_backup::open(bytes, from.get());
    if (st == backup_pack::Status::Ok) return from;
    *why = aurore::getStr(reason_of(st));
    klog::warn("backup", "a full backup received is refused: {}", reason_of(st));
    return nullptr;
}

void restore(const full_backup::Contents& from, const std::string& name, std::function<void()> refresh)
{
    if (ui::refuse_read_only() || s_busy) return;
    auto r = std::make_shared<Restore>();
    r->name = name;
    r->from = from;
    r->refresh = std::move(refresh);
    r->now = read_now();
    aurore::async([r]() {
        compare(r);
        if (playstats_cancelled()) return;
        aurore::sync([r]() { ask_origin(r); });
    });
}

}   // namespace full_backup_flow

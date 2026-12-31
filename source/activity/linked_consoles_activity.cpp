// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/linked_consoles_activity.hpp"

#include <aurore/cadran/ui/cadran_list.hpp>

#include <algorithm>
#include <format>

#include "action/component_flow.hpp"
#include "action/components_setup.hpp"
#include "action/pt_flow.hpp"
#include "action/switch2_agent.hpp"
#include "activity/sync_activity.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/group_store.hpp"
#include "kit_text.hpp"
#include "action/sync_flow.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;
using linked_logic::Console;
using settings_lines::Line;
using settings_lines::Lines;
using Status = linked_logic::Status;

namespace
{
// The quick choices, minutes: the pickers' rows before "Another duration".
const std::vector<uint16_t> BUFFERS = { 0, 5, 10, 15, 30, 60 };
const std::vector<uint16_t> RESERVES = { 30, 60, 90, 120 };
// The agent's documents are read again while the screen is on top.
constexpr int AGAIN_MS = 1500;

std::string slot_id(size_t i)
{
    return std::format("lk_c{}", i);
}

// What a console is to this one, in a few words.
std::string says(const Console& c, const linked_flow::Status& st)
{
    switch (c.status) {
        case Status::Request: return "playguard/linked/state/request"_i18n;
        case Status::Waiting: return "playguard/linked/state/waiting"_i18n;
        case Status::Left: return "playguard/linked/state/left"_i18n;
        case Status::Seen:
            return settings_lines::summary({ linked_flow::model_of(c), c.refused      ? "playguard/linked/state/refused"_i18n
                                                                       : c.same_group ? "playguard/linked/state/same_group"_i18n
                                                                                      : "playguard/linked/state/seen"_i18n });
        case Status::Linked: break;
    }
    // Linked and there, with other settings than this console's: on their way.
    if (c.online == 1 && c.time_rev != 0 && st.time_rev != 0 && c.time_rev != st.time_rev)
        return "playguard/linked/state/settings_waiting"_i18n;
    // Linked: what the common time knows of it today, else whether it is there.
    for (const linked_logic::Member& m : st.common.members) {
        if (m.id != c.id) continue;
        if (m.how == linked_logic::How::Away)
            return aurore::getStr("playguard/linked/state/away", ui::fmt_played((uint16_t)std::max(m.buffer_min, 0)));
        if (m.how == linked_logic::How::Live && m.used_min >= 0)
            return aurore::getStr("playguard/linked/state/played", ui::fmt_played((uint16_t)m.used_min));
    }
    return c.online == 1 ? "playguard/linked/state/online"_i18n : c.online == 0 ? "playguard/linked/state/offline"_i18n
                                                                                 : "playguard/linked/state/linked"_i18n;
}
}   // namespace

// A line of the accounts' section: a person, or an account alone.
namespace
{
std::string account_slot(size_t i)
{
    return std::format("lk_a{}", i);
}
}   // namespace

void LinkedConsolesActivity::onContentAvailable()
{
    klog::debug("linked", "LinkedConsolesActivity: opened");
    status->setSingleLine(false);
    empty->setSingleLine(false);
    note->setSingleLine(false);
    people_note->setSingleLine(false);
    this->read();
    aurore::View* screen = this->getContentView();
    needs = std::make_unique<settings_rows::Rows>(needs_box.getView(), this->needs_lines());
    cadran::List(screen, needs_box.getView()).apply(needs->icons());
    consoles = std::make_unique<settings_rows::Rows>(consoles_box.getView(), this->console_lines());
    cadran::List(screen, consoles_box.getView()).apply(consoles->icons());
    accounts = std::make_unique<settings_rows::Rows>(people_box.getView(), this->people_lines());
    cadran::List(screen, people_box.getView()).apply(accounts->icons());
    past = std::make_unique<settings_rows::Rows>(past_box.getView(), this->history_lines());
    cadran::List(screen, past_box.getView()).apply(past->icons());
    cadran::List::section(past_header.getView());
    past_note->setSingleLine(false);
    settings = std::make_unique<settings_rows::Rows>(settings_box.getView(), this->settings_lines_());
    cadran::List(screen, settings_box.getView()).apply(settings->icons());
    cadran::List::section(consoles_header.getView());
    cadran::List::section(people_header.getView());
    cadran::List::section(settings_header.getView());
    screen->registerAction("hints/refresh"_i18n, aurore::BUTTON_X, [this](aurore::View*) {
        klog::debug("linked", "X: read again");
        this->refresh();
        return true;
    });
    this->refresh();
    this->again();
}

void LinkedConsolesActivity::onResume()
{
    aurore::Activity::onResume();
    klog::verbose("linked", "LinkedConsolesActivity: resumed");
    this->refresh();   // back from the components or the link's screen
}

// The other consoles answer while the screen is shown: read again now and then.
void LinkedConsolesActivity::again()
{
    aurore::delay(AGAIN_MS, ui::guarded(this->alive, [this]() {
        if (aurore::Application::getActivitiesStack().back() == this) this->refresh();
        this->again();
    }));
}

void LinkedConsolesActivity::read()
{
    this->st = linked_flow::status();
    pctl_play_timer_query(&this->pt);
    this->people = linked_flow::people(this->st);
    this->linked.clear();
    this->histories.clear();
    for (const Console& c : this->st.consoles)
        if (c.status == Status::Linked && this->linked.size() < PAST_SLOTS) {
            this->linked.push_back(c);
            this->histories.push_back(linked_flow::history(c.id));
        }
}

Lines LinkedConsolesActivity::needs_lines()
{
    // What the group cannot do without: each line opens the way to it.
    Line agent = settings_lines::opens("lk_agent", "bolt", "playguard/linked/needs_agent"_i18n, {}, []() {
        klog::debug("linked", "tap: install the agent");
        if (app::switch2()) return switch2_agent::open();
        components_setup::install();
        component_flow::open();
    });
    agent.applies = [this]() { return !this->st.agent; };
    agent.todo = []() { return true; };
    Line link = settings_lines::opens("lk_link", "home", "playguard/linked/needs_link"_i18n, {}, []() {
        klog::debug("linked", "tap: the link's screen");
        aurore::Application::pushActivity(new SyncActivity());
    });
    link.applies = [this]() { return this->st.agent && !this->st.link; };
    link.todo = []() { return true; };
    return { agent, link };
}

Lines LinkedConsolesActivity::console_lines()
{
    Lines lines;
    for (size_t i = 0; i < SLOTS; i++) {
        Line line = settings_lines::value(slot_id(i), "gamepad", " ", [this, i]() {
            return i < this->st.consoles.size() ? says(this->st.consoles[i], this->st) : std::string();
        }, [this, i](std::function<void()>) { this->press(i); });
        line.named = [this, i]() { return i < this->st.consoles.size() ? linked_flow::name_of(this->st.consoles[i]) : std::string(" "); };
        line.applies = [this, i]() { return i < this->st.consoles.size(); };
        line.todo = [this, i]() {
            if (i >= this->st.consoles.size()) return false;
            const Console& c = this->st.consoles[i];
            return c.status == Status::Request || c.same_group;
        };
        line.greyed = []() { return app::read_only(); };
        lines.push_back(std::move(line));
    }
    return lines;
}

std::string LinkedConsolesActivity::where(const people_logic::Account& a) const
{
    if (a.console == this->people.self) return "playguard/linked/people/here"_i18n;
    const auto it = this->people.consoles.find(a.console);
    return it != this->people.consoles.end() ? it->second : std::string();
}

namespace
{
// The line `i` of the section: a matched person, else an account alone (not
// matched first, then the ones kept apart).
struct Row
{
    const people_logic::Person*  person = nullptr;
    const people_logic::Account* account = nullptr;
    bool apart = false;
};
Row row_at(const people_logic::View& v, size_t i)
{
    if (i < v.persons.size()) return { &v.persons[i], nullptr, false };
    i -= v.persons.size();
    if (i < v.unmatched.size()) return { nullptr, &v.unmatched[i], false };
    i -= v.unmatched.size();
    if (i < v.apart.size()) return { nullptr, &v.apart[i], true };
    return {};
}

std::string account_name(const people_logic::Account& a)
{
    return a.name.empty() ? "playguard/linked/people/unnamed"_i18n : a.name;
}
}   // namespace

Lines LinkedConsolesActivity::people_lines()
{
    Lines lines;
    Line proposed = settings_lines::value("lk_propose", "check", "playguard/linked/people/propose"_i18n, [this]() {
        return this->people.proposals.size() == 1 ? "playguard/linked/people/matches_one"_i18n
                                                  : aurore::getStr("playguard/linked/people/matches", (int)this->people.proposals.size());
    }, [this](std::function<void()>) { this->press_proposals(); });
    proposed.applies = [this]() { return !this->people.proposals.empty() && !this->people.newer; };
    proposed.todo = []() { return true; };
    proposed.greyed = []() { return app::read_only(); };
    proposed.help = "playguard/help/linked_people";
    lines.push_back(std::move(proposed));
    for (size_t i = 0; i < PEOPLE_SLOTS; i++) {
        Line line = settings_lines::value(account_slot(i), "gamepad", " ", [this, i]() {
            const Row r = row_at(this->people.view, i);
            if (r.person) {
                std::vector<std::string> parts;
                for (const people_logic::Account& a : r.person->accounts) parts.push_back(this->where(a));
                return settings_lines::summary(parts);
            }
            if (!r.account) return std::string();
            return settings_lines::summary({ this->where(*r.account), r.apart ? "playguard/linked/people/apart"_i18n
                                                                              : "playguard/linked/people/unmatched"_i18n });
        }, [this, i](std::function<void()>) { this->press_account(i); });
        line.named = [this, i]() {
            const Row r = row_at(this->people.view, i);
            return r.person ? r.person->name : r.account ? account_name(*r.account) : std::string(" ");
        };
        line.applies = [this, i]() { const Row r = row_at(this->people.view, i); return r.person || r.account; };
        line.greyed = [this]() { return app::read_only() || this->people.newer; };
        lines.push_back(std::move(line));
    }
    return lines;
}

std::string LinkedConsolesActivity::history_words(size_t slot) const
{
    if (slot >= this->histories.size()) return std::string();
    const linked_flow::History& h = this->histories[slot];
    const group_activity::Progress& p = h.progress;
    using State = group_activity::Progress::State;
    std::vector<std::string> parts = { linked_flow::back_words(h.choice) };
    if (h.choice.back != group_activity::Back::None) {
        if (p.state == State::Asking) parts.push_back("playguard/linked/history/asking"_i18n);
        else if (p.state == State::Receiving && p.of > 0) parts.push_back(aurore::getStr("playguard/linked/history/receiving", p.got, p.of));
        else if (p.state == State::Refused) parts.push_back("playguard/linked/history/refused"_i18n);
        else if (p.days == 1) parts.push_back("playguard/linked/history/held_one"_i18n);
        else if (p.days > 1) parts.push_back(aurore::getStr("playguard/linked/history/held", p.days));
        if (p.bytes >= 1024) parts.push_back(aurore::getStr("playguard/linked/history/size", (p.bytes + 512) / 1024));
    }
    return settings_lines::summary(parts);
}

Lines LinkedConsolesActivity::history_lines()
{
    Lines lines;
    for (size_t i = 0; i < PAST_SLOTS; i++) {
        Line line = settings_lines::value(std::format("lk_h{}", i), "activity", " ", [this, i]() { return this->history_words(i); },
                                          [this, i](std::function<void()>) { this->press_history(i); });
        line.named = [this, i]() { return i < this->linked.size() ? linked_flow::name_of(this->linked[i]) : std::string(" "); };
        line.applies = [this, i]() { return i < this->linked.size(); };
        line.greyed = []() { return app::read_only(); };
        lines.push_back(std::move(line));
    }
    return lines;
}

// How far back, then what it would erase, asked before.
void LinkedConsolesActivity::press_history(size_t slot)
{
    using group_activity::Back;
    if (slot >= this->linked.size() || ui::refuse_read_only()) return;
    const Console              c = this->linked[slot];
    const linked_flow::History h = this->histories[slot];
    const std::string          name = linked_flow::name_of(c);
    klog::debug("linked", "tap: history of the console in slot {} ({} day(s) held)", slot, h.progress.days);
    const std::vector<Back> backs = { Back::Recent, Back::Days14, Back::Days30, Back::Days90, Back::Year, Back::All, Back::None };
    const std::vector<std::string> labels = {
        "playguard/linked/history/recent"_i18n, "playguard/linked/history/days14"_i18n, "playguard/linked/history/days30"_i18n,
        "playguard/linked/history/days90"_i18n, "playguard/linked/history/year"_i18n, "playguard/linked/history/all"_i18n,
        "playguard/linked/history/none"_i18n,
    };
    int selected = 0;
    for (size_t i = 0; i < backs.size(); i++)
        if (backs[i] == h.choice.back) selected = (int)i;
    const auto after = ui::guarded(this->alive, [this]() { this->refresh(); });
    ui::pick(aurore::getStr("playguard/linked/history/pick", name), labels, selected,
             ui::guarded(this->alive, [c, h, name, backs, selected, after](int index) {
                 if (index < 0 || index >= (int)backs.size() || index == selected) return;
                 const Back back = backs[index];
                 if (!group_activity::erases(back, h.progress.first, h.today)) return linked_flow::set_history(c, back, after);
                 klog::debug("linked", "history: the choice erases days kept");
                 ui::confirm_danger(aurore::getStr(back == Back::None ? "playguard/linked/history/erase_all"
                                                                      : "playguard/linked/history/erase_older",
                                                   name),
                                    "playguard/linked/history/erase_yes"_i18n, [c, back, after]() { linked_flow::set_history(c, back, after); });
             }));
}

// Every proposed match, said in full, then confirmed in one go.
void LinkedConsolesActivity::press_proposals()
{
    if (ui::refuse_read_only() || this->people.proposals.empty()) return;
    klog::debug("people", "tap: {} proposed match(es)", this->people.proposals.size());
    std::string body = "playguard/linked/people/propose_ask"_i18n;
    for (const people_logic::Proposal& p : this->people.proposals) {
        std::vector<std::string> parts;
        for (const people_logic::Account& a : p.accounts) parts.push_back(this->where(a));
        body += "\n" + aurore::getStr("playguard/linked/people/propose_line", p.name, settings_lines::summary(parts));
    }
    const auto after = ui::guarded(this->alive, [this]() { this->refresh(); });
    ui::confirm(body, "playguard/linked/people/propose_yes"_i18n, [list = this->people.proposals, after]() {
        linked_flow::change_people([list](SyncPeople& t, const people_logic::NewId& id) { return people_logic::apply(t, list, id); },
                                   "playguard/linked/people/done/matched"_i18n, after);
    });
}

void LinkedConsolesActivity::press_account(size_t slot)
{
    const Row r = row_at(this->people.view, slot);
    if ((!r.person && !r.account) || ui::refuse_read_only()) return;
    const auto after = ui::guarded(this->alive, [this]() { this->refresh(); });
    if (this->people.newer) return ui::info("playguard/linked/people/newer"_i18n);
    if (r.person) {
        klog::debug("people", "tap: a person in slot {}", slot);
        const people_logic::Person person = *r.person;
        std::string body = aurore::getStr("playguard/linked/people/separate_ask", person.name);
        for (const people_logic::Account& a : person.accounts)
            body += "\n" + aurore::getStr("playguard/linked/people/propose_line", account_name(a), this->where(a));
        ui::confirm(body, "playguard/linked/people/separate"_i18n, [person, after]() {
            linked_flow::change_people([person](SyncPeople& t, const people_logic::NewId& id) { return people_logic::separate(t, person, id); },
                                       aurore::getStr("playguard/linked/people/done/separated", person.name), after);
        });
        return;
    }
    klog::debug("people", "tap: an account alone in slot {}", slot);
    const people_logic::Account account = *r.account;
    const std::string           name = account_name(account);
    std::vector<ui::Choice>     choices;
    // A person without an account of that console yet, then the accounts alone of the other consoles.
    for (const people_logic::Person& p : this->people.view.persons) {
        if (std::ranges::any_of(p.accounts, [&](const people_logic::Account& a) { return a.console == account.console; })) continue;
        choices.emplace_back(aurore::getStr("playguard/linked/people/same_as", p.name),
                             [account, person = p.id, pname = p.name, name, after]() {
                                 linked_flow::change_people([account, person](SyncPeople& t, const people_logic::NewId&) {
                                     return people_logic::join(t, person, account);
                                 }, aurore::getStr("playguard/linked/people/done/joined", name, pname), after);
                             }, "check");
    }
    std::vector<people_logic::Account> others = this->people.view.unmatched;
    others.insert(others.end(), this->people.view.apart.begin(), this->people.view.apart.end());
    for (const people_logic::Account& o : others) {
        if (o.console == account.console) continue;
        choices.emplace_back(aurore::getStr("playguard/linked/people/same_as", account_name(o)),
                             [account, o, name, other = account_name(o), after]() {
                                 linked_flow::change_people([account, o](SyncPeople& t, const people_logic::NewId& id) {
                                     return people_logic::match(t, account, o, id);
                                 }, aurore::getStr("playguard/linked/people/done/joined", name, other), after);
                             }, "check", this->where(o));
    }
    if (!r.apart)
        choices.emplace_back("playguard/linked/people/keep_apart"_i18n, [account, name, after]() {
            linked_flow::change_people([account](SyncPeople& t, const people_logic::NewId& id) { return people_logic::keep_apart(t, account, id); },
                                       aurore::getStr("playguard/linked/people/done/apart", name), after);
        }, "stop");
    if (choices.empty()) return ui::info(aurore::getStr("playguard/linked/people/nothing", name));
    ui::pick_actions(settings_lines::summary({ name, this->where(account) }), choices, "playguard/linked/people/pick_about"_i18n);
}

Lines LinkedConsolesActivity::settings_lines_()
{
    const auto has_group = [this]() { return this->st.group.valid && this->st.group.id[0] != '\0' && !this->st.newer; };
    const auto greyed = []() { return app::read_only(); };
    Line cap = settings_lines::value("lk_cap", "shield", "playguard/linked/cap"_i18n, [this]() {
        return ui::fmt_played(sync_group_offline_cap(&this->st.group));
    }, [this](std::function<void()>) {
        klog::debug("linked", "tap: offline buffer");
        this->pick_minutes("playguard/linked/cap"_i18n, BUFFERS, sync_group_offline_cap(&this->st.group), false, [this](uint16_t v) {
            linked_flow::set_offline_cap(v, ui::guarded(this->alive, [this]() { this->refresh(); }));
        });
    });
    cap.applies = has_group;
    cap.greyed = greyed;
    cap.help = "playguard/help/linked_cap";
    Line reserved = settings_lines::value("lk_reserved", "lock", "playguard/linked/reserved"_i18n, [this]() {
        return this->st.group.reserved_min ? ui::fmt_played(this->st.group.reserved_min) : "playguard/common/off"_i18n;
    }, [this](std::function<void()>) {
        klog::debug("linked", "tap: reserved part");
        this->pick_minutes("playguard/linked/reserved"_i18n, RESERVES, this->st.group.reserved_min, true, [this](uint16_t v) {
            linked_flow::set_reserved(v, ui::guarded(this->alive, [this]() { this->refresh(); }));
        });
    });
    reserved.applies = has_group;
    reserved.greyed = greyed;
    reserved.help = "playguard/help/linked_reserved";
    // Two consoles changed the settings at once: the stricter ones hold until one is saved again.
    Line conflict = settings_lines::value("lk_conflict", "alert", "playguard/linked/conflict"_i18n,
                                          []() { return "playguard/linked/conflict_fix"_i18n; }, [this](std::function<void()>) {
        klog::debug("linked", "tap: save the group's settings again");
        ui::confirm("playguard/linked/conflict_ask"_i18n, "playguard/linked/conflict_fix"_i18n, ui::guarded(this->alive, [this]() {
            linked_flow::save_again(ui::guarded(this->alive, [this]() { this->refresh(); }));
        }));
    });
    // Newer play-time settings not taken yet also read as a conflict, and settle
    // by themselves: saving again is for the group's own settings.
    conflict.applies = [this, has_group]() {
        return has_group() && this->st.common.valid && this->st.common.conflict &&
               !linked_logic::newer_settings(this->st.time_rev, this->st.consoles);
    };
    conflict.todo = []() { return true; };
    conflict.greyed = greyed;
    // The settings of the console itself that the group keeps the same, as this
    // one holds them; the days' limits, the week and the pauses have their screens.
    const auto again = [this]() { return std::function<void()>(ui::guarded(this->alive, [this]() { this->refresh(); })); };
    Line bedtime = settings_lines::value("lk_bedtime", "moon", "playguard/play_timer/section_bedtime"_i18n, [this]() {
        return pt_flow::bedtime_text(this->pt);
    }, [this, again](std::function<void()>) {
        klog::debug("linked", "tap: bedtime");
        pt_flow::choose_bedtime(this->pt, again());
    });
    bedtime.applies = [this, has_group]() { return has_group() && this->pt.valid && this->pt.bedtime_valid; };
    bedtime.greyed = greyed;
    bedtime.help = "playguard/help/bedtime";
    Line time_up = settings_lines::value("lk_time_up", "timer", "playguard/play_timer/time_up_title"_i18n, [this]() {
        return pt_flow::time_up_text(this->pt);
    }, [this, again](std::function<void()>) {
        klog::debug("linked", "tap: when the time is up");
        pt_flow::choose_time_up(this->pt, again());
    });
    time_up.applies = [this, has_group]() { return has_group() && this->pt.valid && pt_configured(this->pt.block); };
    time_up.greyed = greyed;
    Line alarm = settings_lines::toggle("lk_alarm", "bell", "playguard/play_timer/alarm"_i18n,
                                        [this]() { return !(this->pt.alarm_disabled_valid && this->pt.alarm_disabled); },
                                        [again](bool on) {
        klog::debug("linked", "tap: the alarm {}", on ? "on" : "off");
        pt_flow::set_alarm(on, "", again());
    });
    alarm.applies = [this, has_group]() { return has_group() && this->pt.alarm_disabled_valid; };
    alarm.greyed = greyed;
    alarm.help = "playguard/help/alarm";
    return { bedtime, time_up, alarm, cap, reserved, conflict };
}

// "Off" (when `off`), the quick durations, the one set when it is none of them, another one.
void LinkedConsolesActivity::pick_minutes(const std::string& title, const std::vector<uint16_t>& quick, uint16_t now, bool off,
                                          std::function<void(uint16_t)> set)
{
    if (ui::refuse_read_only()) return;
    std::vector<std::string> options;
    std::vector<uint16_t>    values;
    if (off) {
        options.push_back("playguard/common/off"_i18n);
        values.push_back(0);
    }
    for (const uint16_t v : quick) {
        options.push_back(ui::fmt_played(v));
        values.push_back(v);
    }
    int selected = -1;
    for (size_t i = 0; i < values.size(); i++)
        if (values[i] == now) selected = (int)i;
    const int custom = (int)options.size();
    options.push_back("playguard/play_timer/perday/pick_minutes"_i18n);
    if (selected < 0) selected = custom;
    ui::pick(title, options, selected, ui::guarded(this->alive, [title, values, custom, now, set](int index) {
        if (index == custom) return ui::prompt_minutes(title, now ? now : (uint16_t)60, [set](uint16_t v) { set(v); });
        if (index >= 0 && index < (int)values.size() && values[index] != now) set(values[index]);
    }));
}

void LinkedConsolesActivity::press(size_t slot)
{
    if (slot >= this->st.consoles.size()) return;
    const Console     c = this->st.consoles[slot];
    const std::string name = linked_flow::name_of(c);
    klog::debug("linked", "tap: console in slot {} ({}{})", slot, (int)c.status, c.refused ? ", it refused before" : "");
    if (ui::refuse_read_only()) return;
    const auto after = ui::guarded(this->alive, [this]() { this->refresh(); });
    switch (c.status) {
        case Status::Seen: {
            // It has to be confirmed there too; a console of another group leaves it to accept.
            std::string body = aurore::getStr("playguard/linked/ask/body", name);
            if (!c.group.empty() && !c.same_group) body += "\n\n" + "playguard/linked/ask/grouped"_i18n;
            ui::confirm(body, "playguard/linked/ask/yes"_i18n, [c, after]() { linked_flow::ask(c, after); });
            break;
        }
        case Status::Request: {
            const std::string detail = aurore::getStr("playguard/linked/accept/settings", name);
            ui::pick_actions(name, {
                ui::Choice("playguard/linked/accept/yes"_i18n, [c, after]() { linked_flow::accept(c, after); }, "check", detail),
                ui::Choice("playguard/linked/accept/no"_i18n, [c, after]() { linked_flow::leave(c, after); }, "stop", "", "",
                           ui::Choice::Tone::DANGER),
            }, "playguard/linked/accept/about"_i18n);
            break;
        }
        case Status::Waiting:
            ui::confirm(aurore::getStr("playguard/linked/waiting/body", name), "playguard/linked/waiting/take_back"_i18n,
                        [c, after]() { linked_flow::leave(c, after); });
            break;
        case Status::Linked:
            ui::confirm_danger(aurore::getStr("playguard/linked/unlink/body", name), "playguard/linked/unlink/yes"_i18n,
                               [c, after]() { linked_flow::leave(c, after); });
            break;
        case Status::Left:
            ui::info(aurore::getStr("playguard/linked/left_info", name));
            break;
    }
}

void LinkedConsolesActivity::refresh()
{
    klog::verbose("linked", "LinkedConsolesActivity: refresh");
    this->read();
    const linked_flow::Status& s = this->st;
    if (s.consoles.size() > SLOTS) klog::warn("linked", "{} consoles, {} shown", s.consoles.size(), SLOTS);
    needs->refresh();
    consoles->refresh();
    accounts->refresh();
    past->refresh();
    settings->refresh();
    const bool some = !this->linked.empty();
    ui::set_visible_all({ { past_header.getView(), some }, { past_box.getView(), some }, { past_note.getView(), some } });

    const linked_flow::People& who = this->people;
    ui::set_visible(people_header.getView(), who.shown);
    ui::set_visible(people_box.getView(), who.shown);
    ui::set_visible(people_note.getView(), who.shown);
    if (who.shown) {
        std::string about = who.newer ? "playguard/linked/people/newer"_i18n : "playguard/linked/people/about"_i18n;
        for (const std::string& name : who.waiting) about += "\n" + aurore::getStr("playguard/linked/people/waiting", name);
        ui::set_text(people_note, about);
        const size_t rows = who.view.persons.size() + who.view.unmatched.size() + who.view.apart.size();
        if (rows > PEOPLE_SLOTS) klog::warn("people", "{} lines of accounts, {} shown", rows, PEOPLE_SLOTS);
    }

    // The top: what is missing, else the group's time today, else what the screen is for.
    using Kind = linked_logic::Today::Kind;
    std::string text;
    const char* color = "cadran/text2";
    if (s.newer) {
        text = "playguard/linked/err/newer"_i18n;
        color = "cadran/amber";
    } else if (!s.agent) {
        text = "playguard/linked/blocked_agent"_i18n;
        color = "cadran/amber";
    } else if (!s.link) {
        text = "playguard/linked/blocked_link"_i18n;
        color = "cadran/amber";
    } else if (s.today.kind != Kind::Off) {
        text = linked_flow::today_line(s);
        if (s.today.extra_min > 0)
            text += "\n" + aurore::getStr("playguard/linked/extra_today", ui::fmt_played((uint16_t)s.today.extra_min));
        if (s.today.kind == Kind::Known && s.today.left_min >= 0)
            text += "\n" + aurore::getStr("playguard/linked/left_here", ui::fmt_played((uint16_t)s.today.left_min));
        if (s.today.kind == Kind::Known && !s.today.applied) {
            text += "\n" + "playguard/linked/not_applied"_i18n;
            color = "cadran/amber";
        } else if (s.common.status == SyncCommon_Isolated) {
            text += "\n" + aurore::getStr("playguard/linked/isolated", ui::fmt_played((uint16_t)s.common.offline_cap_min));
            color = "cadran/amber";
        } else if (s.today.degraded) {
            text += "\n" + "playguard/linked/degraded"_i18n;
            color = "cadran/amber";
        }
    } else if (s.linked > 0) {
        text = s.common.valid ? "playguard/linked/no_limit_today"_i18n : "playguard/linked/not_told"_i18n;
    } else {
        text = "playguard/linked/about"_i18n;
    }
    // Settings changed on another console wait for PlayGuard to be left.
    if (const Console* from = s.newer ? nullptr : linked_logic::newer_settings(s.time_rev, s.consoles))
        text += "\n" + aurore::getStr("playguard/linked/settings_waiting", linked_flow::name_of(*from));
    // A link without TLS: why the consoles stopped, or that the agent protects nothing.
    const sync_flow::Status remote = sync_flow::status();
    for (const auto& [applies, key] : { std::pair { remote.guarded, "clear/sync_stopped" }, std::pair { remote.agent_old, "clear/agent_old" } }) {
        if (!applies) continue;
        text += "\n" + kit_text::str(key);
        color = "cadran/amber";
    }
    ui::set_text(status, text);
    status->setThemeColor("textColor", color);

    const bool list = !s.consoles.empty();
    ui::set_visible(consoles_box.getView(), list);
    ui::set_visible(empty.getView(), !list);
    if (!list)
        ui::set_text(empty, !s.agent || !s.link ? "playguard/linked/empty_blocked"_i18n
                            : s.online ? "playguard/linked/empty"_i18n : "playguard/linked/empty_offline"_i18n);
    const bool group = s.group.valid && s.group.id[0] != '\0' && !s.newer;
    ui::set_visible(settings_header.getView(), group);
    ui::set_visible(settings_box.getView(), group);
    ui::set_text(note, group && s.linked > 0 ? "playguard/linked/note_time"_i18n : "playguard/linked/note"_i18n);
    klog::debug("linked", "shown: {} console(s), {} linked, group {}, settings revision {}, common time {}", s.consoles.size(), s.linked,
                group ? "set" : "none", s.time_rev, sync_common_status_name(s.common.status));
}

namespace linked_screens
{

void shared_line(aurore::Activity& screen, bool shown)
{
    auto* cell = dynamic_cast<aurore::DetailCell*>(screen.getContentView()->getView("lk_shared"));
    if (!cell) return;
    const bool linked = shown && group_store::shared();
    ui::set_visible(cell, linked);
    if (!linked) return;
    klog::debug("linked", "settings screen: the group line is shown");
    cell->registerClickAction([](aurore::View*) {
        klog::debug("linked", "tap: the group line of a settings screen");
        aurore::Application::pushActivity(new LinkedConsolesActivity());
        return true;
    });
}

}   // namespace linked_screens

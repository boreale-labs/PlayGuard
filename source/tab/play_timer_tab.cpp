// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "ui/keys.hpp"
#include "tab/play_timer_tab.hpp"

#include <algorithm>
#include <chrono>

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>

#include "action/break_logic.hpp"
#include "action/breaks_flow.hpp"
#include "action/component_flow.hpp"
#include "action/components_setup.hpp"
#include "action/console_lock.hpp"
#include "action/outside_watch.hpp"
#include "action/play_data.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_logic.hpp"
#include "action/session_pause.hpp"
#include "action/settings_facts.hpp"
#include "action/week_budget_flow.hpp"
#include "activity/play_timer_breaks_activity.hpp"
#include "activity/play_timer_perday_activity.hpp"
#include "activity/play_timer_screens.hpp"
#include "activity/week_budget_activity.hpp"
#include "action/linked_flow.hpp"
#include "activity/linked_consoles_activity.hpp"
#include "app.hpp"
#include "tab/clock_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/appearance.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"
#include "util/profiles.hpp"

using namespace aurore::literals;

using settings_lines::Line;
using settings_lines::Lines;

namespace
{
// The week as the editor, on top of the lines: with a sidebar only. The other looks
// have the days on their own screen, one line down (and Horizon in its Rules).
bool week_on_top()
{
    return appearance::has_sidebar(aurore::Application::getProfileId());
}

// The network clock decides whether the limit counts right.
struct Clock
{
    bool known = false, ok = false;
};

Clock read_clock()
{
    Clock c;
    c.known = R_SUCCEEDED(time_network_accuracy(&c.ok));
    return c;
}

// The pauses set but stopped by the timer (it suspends the game at each one).
bool pauses_stopped(const PtState& pt)
{
    return pt.valid && pt_configured(pt.block) && breaks_flow::blocked_now(pt) == break_logic::Block::SuspendMode;
}
}   // namespace

Lines PlayTimerTab::lines()
{
    // What applies now is action/settings_rules' to say, from what refresh() read.
    using settings_rules::Agent;
    using settings_rules::Setting;
    const auto when  = [this](Setting s) { return [this, s]() { return settings_rules::applies(s, this->facts); }; };
    const auto fw_ok = when(Setting::DayLimits);
    // The agent holds the week and gives the pauses: without it, the line offers to install it, or
    // says that what is set is not applied.
    const auto of_agent = [this](bool set, const std::string& value) {
        switch (settings_rules::agent_state(set, this->facts)) {
            case Agent::Install: return "playguard/play_timer/needs_agent"_i18n;
            case Agent::Kept: return aurore::getStr("playguard/play_timer/not_applied", value);
            case Agent::Works: break;
        }
        return value;
    };
    // True when A was for the components' screen: nothing set, nothing to carry it out.
    const auto agent_first = [this](bool set) {
        if (settings_rules::agent_state(set, this->facts) != Agent::Install) return false;
        klog::info("tab", "play timer: the agent is not installed, components opened");
        components_setup::open_agent();
        return true;
    };
    // The days, and what fills them at once: the same limit every day, weekdays and weekend, the profiles.
    Line days = settings_lines::opens("pt_days", "calendar", "playguard/play_timer/perday/title"_i18n, [this]() {
        if (console_lock::active()) return "playguard/console_lock/state"_i18n;
        if (!this->pt.valid) return "cadran/common/unavailable"_i18n;
        if (week_on_top()) return std::string();
        // Changed on the landscape's Rules and not saved yet: its screen saves them.
        return this->week.changes() ? this->week.count_text() : week_words::summary(this->week.saved());
    }, []() {
        klog::debug("tab", "play timer: per-day limits opened (all games blocked: {})", console_lock::active());
        // Every day at 0 until Protection puts the limits back: it is changed there.
        if (console_lock::active()) ui::open_tab(ui::tab::protection, "sc_console_lock");
        else if (!ui::refuse_read_only()) aurore::Application::pushActivity(new PlayTimerPerDayActivity());
    });
    days.help    = "playguard/help/day_limits";
    days.applies = fw_ok;
    Line budget  = settings_lines::opens("pt_week_budget", "timer", "playguard/week_budget/title"_i18n, [this, of_agent]() {
        const uint16_t now = week_budget_flow::status(this->pt).budget_min;
        return of_agent(now > 0, now > 0 ? ui::fmt_played(now) : "playguard/common/off"_i18n);
    }, [agent_first]() {
        if (agent_first(week_budget_flow::active())) return;
        klog::debug("tab", "play timer: week budget screen opened");
        if (!ui::refuse_read_only()) aurore::Application::pushActivity(new WeekBudgetActivity());
    });
    budget.help    = "playguard/help/week_budget";
    // The week and the pauses are the agent's: none on a Switch 2 (no Atmosphère).
    budget.applies = when(Setting::WeekLimit);
    // The consoles linked to this one keep the same play-time settings and share
    // each day's limit: said above the settings, shown while one is linked.
    Line common = settings_lines::opens("pt_linked", "users", "playguard/linked/timer_title"_i18n,
                                        []() { return linked_flow::group_line(linked_flow::recent()); }, []() {
        klog::debug("tab", "play timer: linked consoles opened");
        aurore::Application::pushActivity(new LinkedConsolesActivity());
    });
    common.applies = []() { return linked_flow::recent().linked > 0; };
    common.todo    = []() {
        const linked_logic::Today& today = linked_flow::recent().today;
        return today.degraded || !today.applied;
    };
    common.help    = "playguard/help/linked_settings";
    const auto opens_screen = [](PlayTimerScreen::Kind kind) {
        return [kind]() { aurore::Application::pushActivity(new PlayTimerScreen(kind)); };
    };
    Line bed    = settings_lines::opens("pt_bedtime", "moon", "playguard/play_timer/section_bedtime"_i18n,
                                        [this]() { return PlayTimerScreen::bedtime_says(this->pt); }, opens_screen(PlayTimerScreen::Kind::BEDTIME));
    bed.help    = "playguard/help/bedtime";
    bed.applies = fw_ok;
    Line time_up    = settings_lines::value("pt_time_up", "bell", "playguard/play_timer/time_up"_i18n, [this]() { return pt_flow::time_up_text(this->pt); },
                                            [this](std::function<void()>) { pt_flow::choose_time_up(this->pt, this->refresher()); });
    time_up.help    = "playguard/help/time_up";
    time_up.applies = when(Setting::TimeUp);
    // The pauses are a setting of the agent's rules.json: the line shows what is set.
    Line breaks = settings_lines::opens("pt_breaks", "eye", "playguard/breaks/title"_i18n, [of_agent]() {
        const break_logic::Settings set = breaks_flow::load();
        return of_agent(set.enabled, set.enabled ? aurore::getStr("playguard/breaks/summary", ui::fmt_played(set.interval_min), ui::fmt_played(set.pause_min))
                                                 : "playguard/common/off"_i18n);
    }, [agent_first]() {
        if (!agent_first(breaks_flow::load().enabled)) aurore::Application::pushActivity(new PlayTimerBreaksActivity());
    });
    breaks.help = "playguard/help/breaks";
    breaks.applies = when(Setting::Pauses);
    Line extra    = settings_lines::opens("pt_extra", "plus", "playguard/play_timer/section_extra"_i18n, &PlayTimerScreen::extra_says, opens_screen(PlayTimerScreen::Kind::EXTRA));
    extra.help    = "playguard/help/extra_amounts";
    extra.applies = fw_ok;
    Line clock    = settings_lines::opens("pt_clock", "globe", "playguard/tabs/clock"_i18n, []() {
        const Clock now = read_clock();
        return !now.known ? "cadran/common/unavailable"_i18n : now.ok ? "playguard/dashboard/clock_ok"_i18n : "playguard/dashboard/clock_bad"_i18n;
    }, []() { ClockTab::open_screen(); });
    clock.help       = settings_facts::on_this_model(settings_rules::Setting::ClockWrite) ? "playguard/help/clock" : "playguard/help/clock_switch2";
    Line advanced    = settings_lines::opens("pt_advanced", "settings", "playguard/play_timer/section_advanced"_i18n, {}, opens_screen(PlayTimerScreen::Kind::ADVANCED));
    advanced.applies = fw_ok;
    return { days, budget, common, bed, time_up, breaks, extra, clock, advanced };
}

PlayTimerTab::PlayTimerTab()
    : TabBase("xml/tab/play_timer.xml"), list(this), rows(this->list.content(), this->lines())
{
    static_cast<aurore::Box*>(this->getView("pt_week_card"))->addView(aurore::View::createFromXMLResource("view/cadran_week_card.xml"));
    // The keys and the bars' key on two lines when the text is larger.
    cadran::kit::wrap(this->getView("cpt_keys_idle"));
    rows.set_on_change(this->refresher());
    this->list.apply(rows.icons());

    // The week: edited here, saved together (+ or Save), as in the per-day editor.
    week_editor->set_can_edit([this]() { return this->week.may_edit(); });
    week_editor->set_on_change([this](int day, uint16_t minutes) {
        this->week.set(day, minutes);
        this->rerender();
    });
    week_editor->set_on_pick([this](int day) { this->week.pick(day, [this]() { this->rerender(); }); });
    week_editor->set_on_copy([this](int day, bool weekend) {
        this->week.copy(day, weekend);
        this->rerender();
    });
    week_editor->set_on_focus([this](int day) { this->show_played_key(day); });
    week_editor->set_on_mode([this](bool editing) {
        klog::verbose("tab", "play timer: week editor {}", editing ? "editing" : "idle");
        keys_idle->setVisibility(editing ? aurore::Visibility::GONE : aurore::Visibility::VISIBLE);
        keys_edit->setVisibility(editing ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
    });
    // The footer has no room for a sixth hint while a day is edited (+ Save,
    // the bell, language and theme, B, A): Ⓧ still reads the console again
    // (it does every 5 s anyway), out of sight; on the week it opens the
    // day's picker, which the keys under the week say.
    this->registerAction("playguard/hints/refresh"_i18n, keys::REFRESH, [this](aurore::View*) {
        this->refresh();
        return true;
    }, true);
    save_button->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "play timer: Save pressed");
        this->week.save(this->refresher());
        return true;
    });
    discard_button->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "play timer: Discard pressed");
        this->week.discard([this]() { this->rerender(); });
        return true;
    });

    fw_note->setSingleLine(false);
    // What the notification bell says is to do here, on its line: the clock,
    // and the "time's up" alarm, a switch of Advanced.
    this->mark(rows.cell("pt_clock"), { "clock" });
    this->mark(rows.cell("pt_advanced"), { "alarm_off" });
    this->enable_auto_refresh(5000);
}

void PlayTimerTab::refresh()
{
    klog::verbose("tab", "play timer: refresh");
    perf::Timed timed("Play timer refresh");   // the diagnostic report's timings
    // The time of day, for every helper below (the state, the week chart,
    // the outside watch, the timer health), read once, as on Today.
    ui::SameTime same_time;

    pctl_play_timer_query(&this->pt);
    ui::note_unlocked(this->pt.temporary_unlocked_valid, this->pt.temporary_unlocked);
    // Paused for the parent here: the timer as it is for the child.
    session_pause::shown_as_locked(nullptr, &this->pt);
    state_header->show(this->pt);
    outside_watch::observe(this->pt);

    const bool fw_ok    = this->pt.fw_supported;
    if (klog::enabled(session_log::DEBUG))   // the week is only formatted when the line is written
        klog::debug("tab", "play timer: console read (valid {}, firmware ok {}, enabled {}, limits {}, bedtime {})", this->pt.valid, fw_ok,
                    this->pt.enabled, this->pt.valid ? week_words::minutes(this->pt.day_min) : std::string("n/a"), this->pt.bedtime_valid);
    ui::set_visible(fw_note.getView(), !fw_ok);
    this->week.read(this->pt);

    this->facts = {};
    settings_facts::timer(this->facts, this->pt);
    settings_facts::agent(this->facts);
    rows.refresh();
    // Read-only: the lines that write at once stay in sight, greyed (A says why).
    ui::show_writable(rows.cell("pt_time_up"), fw_ok && !app::read_only());
    // A line's state in its colour.
    const auto tone = [this](const char* line, const char* color) { this->rows.cell(line)->detail->setThemeColor("textColor", color); };
    const Clock clock = read_clock();
    tone("pt_clock", !clock.known ? "cadran/text3" : clock.ok ? "cadran/teal" : "cadran/amber");
    tone("pt_days", console_lock::active() ? "cadran/amber" : "cadran/text2");
    // Set, and nothing carries it out.
    const auto kept = [this](bool set) { return settings_rules::agent_state(set, this->facts) == settings_rules::Agent::Kept; };
    tone("pt_week_budget", kept(week_budget_flow::active()) ? "cadran/amber" : "cadran/text2");
    tone("pt_breaks", pauses_stopped(this->pt) || kept(this->facts.pauses_on) ? "cadran/amber" : "cadran/text2");

    this->list.sync();
    // Blocked, every day is at 0: nothing to edit until Protection unblocks the games.
    const bool top_shown = fw_ok && week_on_top() && !console_lock::active();
    ui::set_visible(top.getView(), top_shown);
    ui::set_visible(week_editor.getView(), top_shown);   // where a link looks for it
    if (!this->pt.fw_supported) cadran::set_pill("playguard/play_timer/fw_too_old_short"_i18n, "alert", cadran::Tone::WARN);
    else if (!this->pt.valid || !pt_configured(this->pt.block)) cadran::set_pill("playguard/cadran/pill/timer_none"_i18n, "timer");
    else if (this->pt.enabled_valid && this->pt.enabled) cadran::set_pill("playguard/cadran/pill/timer_on"_i18n, "timer");
    else cadran::set_pill("playguard/cadran/pill/timer_off"_i18n, "pause", cadran::Tone::WARN);
    this->rerender();
    if (this->play_listener < 0) this->play_listener = play_data::listen([this]() { this->show_played(); });
    this->show_played();
}

PlayTimerTab::~PlayTimerTab()
{
    play_data::unlisten(this->play_listener);
}

void PlayTimerTab::show_played()
{
    // Every account's play, the last seven days (today's included), on their
    // weekdays: what the week's limits held, as Activity counts it.
    const auto stats = play_data::latest("");
    uint32_t minutes[7] = {};
    const bool ok = stats && stats->windows_ok;
    if (ok)
        for (int k = 0; k < 7; k++) {
            uint64_t s = 0;
            for (uint32_t g = 0; g < stats->count; g++) s += stats->games[g].day_s[k];
            if (stats->day_wday[k] < 7) minutes[stats->day_wday[k]] = (uint32_t)(s / 60);
        }
    for (int d = 0; d < 7; d++) this->played_min[d] = minutes[d];
    this->played_ok = ok;
    klog::verbose("tab", "play timer: played minutes per weekday {} {} {} {} {} {} {} (ok {})", minutes[0], minutes[1], minutes[2], minutes[3],
                  minutes[4], minutes[5], minutes[6], ok);
    this->week_editor->show_played(minutes, ok);
    this->show_played_key(this->week_editor->focused_day());
    if (!play_data::fresh("", std::chrono::minutes(5)) && !play_data::busy("")) play_data::fetch(nullptr);
}

void PlayTimerTab::show_played_key(int day)
{
    // A day focused: its figures (played, against the limit shown); else
    // what the bars' fill is.
    // No day with a limit: nothing is filled, no key.
    bool limits = false;
    for (int d = 0; d < 7; d++) limits = limits || this->week.pending()[d] != PT_DAY_NOLIMIT;
    ui::set_visible(played_key.getView(), this->played_ok && (limits || day >= 0));
    // A day played past its limit: its bar in coral, said by the key.
    bool over = false;
    for (int d = 0; d < 7; d++)
        over = over || (this->week.pending()[d] != PT_DAY_NOLIMIT && this->week.pending()[d] > 0 && this->played_min[d] >= this->week.pending()[d]);
    ui::set_visible(over_key.getView(), this->played_ok && over && day < 0);
    if (!this->played_ok) return;
    std::string text = "playguard/cadran/week/played_key"_i18n;
    if (day >= 0 && day < 7) {
        const std::string played = ui::fmt_played((uint16_t)std::min<uint32_t>(this->played_min[day], 24 * 60));
        // A day after today: what was played on it last week, said so.
        const std::string name = CadranWeekView::last_week(day)
                                     ? aurore::getStr("playguard/cadran/week/last_week_day", ui::day_name(day))
                                     : ui::day_name(day);
        text = this->week.pending()[day] == PT_DAY_NOLIMIT
                   ? aurore::getStr("playguard/cadran/week/played_day_free", name, played)
                   : aurore::getStr("playguard/cadran/week/played_day", name, played, ui::fmt_played(this->week.pending()[day]));
    }
    ui::set_text(played_text, text);
}

void PlayTimerTab::rerender()
{
    const PtState& timer = this->pt;
    // The profile these limits are, beside the title.
    const std::string profile = timer.valid ? profiles::match(this->week.pending()) : "";
    cadran::kit::set_kicker(kicker, "playguard/play_timer/week_title"_i18n + (profile.empty() ? "" : " · " + profile));
    summary->setText(timer.valid ? week_words::summary(this->week.pending()) : "cadran/common/unavailable"_i18n);
    if (timer.valid) week_editor->show(this->week.pending(), this->week.saved());

    const int changed = this->week.changed();
    klog::verbose("tab", "play timer: rerender, {} unsaved day(s), profile '{}'", changed, profile);
    if (changed) {
        pending_text->setText(this->week.changes_text());
        pending_text->setThemeColor("textColor", "cadran/amber");
    } else {
        // A bonus planned raises its day for now: said, so that day's bar is
        // understood. Nothing waiting and no bonus: no line.
        const std::string bonus = pt_flow::bonus_text();
        pending_text->setText(bonus);
        pending_text->setThemeColor("textColor", "cadran/text3");
    }
    ui::set_visible(this->getView("pt_pending_row"), changed > 0 || !pt_flow::bonus_text().empty());
    this->show_played_key(this->week_editor->focused_day());   // a day over its limit may no longer be
    pending_dot->setVisibility(changed ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
    // The buttons go with the changes; the focus they had to the week.
    aurore::View* focus = aurore::Application::getCurrentFocus();
    if (!changed && (focus == save_button.getView() || focus == discard_button.getView()))
        aurore::Application::giveFocus(week_editor.getView());
    ui::set_visible(save_button.getView(), changed > 0);
    ui::set_visible(discard_button.getView(), changed > 0);
    // + saves from anywhere on the tab while there is something to save.
    if (changed && !this->save_action) {
        this->save_action = this->registerAction("", aurore::BUTTON_START, [this](aurore::View*) {
            this->week.save(this->refresher());
            return true;
        });
    } else if (!changed && this->save_action) {
        this->unregisterAction(this->save_action);
        this->save_action = 0;
    }
    if (changed) this->updateActionHint(aurore::BUTTON_START, aurore::getStr("playguard/play_timer/perday/save_hint", changed));
    aurore::Application::getGlobalHintsUpdateEvent()->fire();

    // Each day's under the week, when they differ.
    std::string beds[7];
    if (pt_logic::bedtime_layout_ok(timer, ui::today_weekday()) && timer.valid && !pt_logic::bedtime_uniform(timer, nullptr))
        for (int d = 0; d < 7; d++) beds[d] = timer.bed[d].on ? date::hh_mm(timer.bed[d].hour, timer.bed[d].minute) : "—";
    week_editor->show_bedtimes(beds);
}

aurore::View* PlayTimerTab::create()
{
    return new PlayTimerTab();
}

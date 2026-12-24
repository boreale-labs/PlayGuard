// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "activity/play_timer_screens.hpp"

#include <algorithm>
#include <iterator>
#include <vector>

#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/console_lock.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_logic.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using settings_lines::Lines;

namespace
{
using After = std::function<void()>;

// "+15 min / +30 min / +1 h"
std::string amounts_text(const int (&set)[3])
{
    std::string text;
    for (int m : set) text += (text.empty() ? "+" : " / +") + ui::fmt_limit((uint16_t)m);
    return text;
}

int extra_set_index(const std::vector<int>& amounts)
{
    for (size_t i = 0; i < std::size(config::EXTRA_SETS); i++)
        if (std::ranges::equal(amounts, config::EXTRA_SETS[i])) return (int)i;
    return 0;
}

bool layout_ok(const PtState& pt)
{
    return pt_logic::bedtime_layout_ok(pt, ui::today_weekday());
}

bool any_bedtime(const PtState& pt)
{
    return layout_ok(pt) ? std::ranges::any_of(pt.bed, [](const PtBedtime& b) { return b.on; }) : pt.bedtime_valid && pt.bedtime_enabled;
}

// When play is allowed again: the time the days with a bedtime share, else that it varies; what the
// console reports for today when the block is not read as expected.
std::string end_text(const PtState& pt)
{
    if (!layout_ok(pt))
        return pt.bedtime_reset_valid ? date::hh_mm(pt.bedtime_reset_hour, pt.bedtime_reset_minute) : "cadran/common/unavailable"_i18n;
    const PtBedtime* first = nullptr;
    for (const PtBedtime& b : pt.bed) {
        if (!b.on) continue;
        if (!first) first = &b;
        else if (b.end_hour != first->end_hour || b.end_minute != first->end_minute) return "playguard/play_timer/bedtime_varies"_i18n;
    }
    return first ? date::hh_mm(first->end_hour, first->end_minute) : "";
}

bool any_limit(const PtState& pt)
{
    return pt.valid && std::ranges::any_of(pt.day_min, [](uint16_t m) { return m != PT_DAY_NOLIMIT; });
}

const char* id_of(PlayTimerScreen::Kind kind)
{
    switch (kind) {
        case PlayTimerScreen::Kind::BEDTIME: return "bedtime";
        case PlayTimerScreen::Kind::EXTRA: return "extra";
        case PlayTimerScreen::Kind::ADVANCED: break;
    }
    return "advanced";
}
}   // namespace

std::string PlayTimerScreen::bedtime_says(const PtState& pt)
{
    if (!layout_ok(pt) && !pt.bedtime_valid) return "cadran/common/unavailable"_i18n;
    if (!any_bedtime(pt)) return "playguard/common/off"_i18n;
    if (!layout_ok(pt)) return date::hh_mm(pt.bedtime_hour, pt.bedtime_minute);
    PtBedtime same;
    if (!pt_logic::bedtime_uniform(pt, &same)) return pt_flow::bedtime_days_text(pt);
    return date::hh_mm(same.hour, same.minute) + " → " + date::hh_mm(same.end_hour, same.end_minute);
}

std::string PlayTimerScreen::extra_says()
{
    return amounts_text(config::EXTRA_SETS[extra_set_index(config::get().extra_amounts)]);
}

Lines PlayTimerScreen::bedtime_lines()
{
    Line start = settings_lines::value("bt_start", "moon", "playguard/play_timer/section_bedtime"_i18n, [this]() {
        PtBedtime same;
        if (!any_bedtime(this->pt)) return this->pt.bedtime_valid || layout_ok(this->pt) ? "playguard/common/off"_i18n : "cadran/common/unavailable"_i18n;
        if (!layout_ok(this->pt)) return date::hh_mm(this->pt.bedtime_hour, this->pt.bedtime_minute);
        return pt_logic::bedtime_uniform(this->pt, &same) ? date::hh_mm(same.hour, same.minute) : "playguard/play_timer/bedtime_varies"_i18n;
    }, [this](After) { pt_flow::choose_bedtime(this->pt, this->refresher()); });
    start.help = "playguard/help/bedtime";
    // The same picker's "By day", in sight: a child's Friday is not a Monday.
    Line days = settings_lines::value("bt_days", "calendar", "playguard/play_timer/bedtime_by_day"_i18n, [this]() {
        return any_bedtime(this->pt) && layout_ok(this->pt) && !pt_logic::bedtime_uniform(this->pt, nullptr) ? pt_flow::bedtime_days_text(this->pt) : std::string();
    }, [this](After) { pt_flow::choose_bedtime_days(this->pt, this->refresher()); });
    days.help = "playguard/help/bedtime";
    Line end = settings_lines::value("bt_end", "today", "playguard/play_timer/bedtime_reset"_i18n, [this]() { return end_text(this->pt); },
                                     [this](After) { pt_flow::choose_bedtime_end(this->pt, this->refresher()); });
    end.help    = "playguard/help/bedtime_end";
    end.applies = [this]() { return any_bedtime(this->pt); };
    return { start, days, end };
}

Lines PlayTimerScreen::extra_lines()
{
    Line amounts = settings_lines::value("ex_amounts", "plus", "playguard/tools/extra_amounts"_i18n, extra_says, [this](After) {
        if (ui::refuse_read_only()) return;
        std::vector<std::string> labels;
        for (const auto& set : config::EXTRA_SETS) labels.push_back(amounts_text(set));
        ui::pick("playguard/tools/extra_amounts"_i18n, labels, extra_set_index(config::get().extra_amounts), [again = this->refresher()](int i) {
            klog::info("tab", "play timer: extra amounts set {} -> {}", extra_set_index(config::get().extra_amounts), i);
            config::get().extra_amounts.assign(std::begin(config::EXTRA_SETS[i]), std::end(config::EXTRA_SETS[i]));
            ui::save_config();
            again();
        });
    });
    amounts.help = "playguard/help/extra_amounts";
    Line by_itself = settings_lines::toggle("ex_auto", "refresh", "playguard/tools/extra_auto"_i18n, []() { return config::get().extra_auto_restore; }, [](bool on) {
        klog::info("tab", "play timer: extra time auto restore {} -> {}", config::get().extra_auto_restore, on);
        config::get().extra_auto_restore = on;
        ui::save_config();
    });
    by_itself.help = "playguard/help/extra_auto";
    return { amounts, by_itself };
}

Lines PlayTimerScreen::advanced_lines()
{
    // Only PlayGuard's own setting: also changed in read-only mode.
    Line show = settings_lines::toggle("pa_show", "settings", "playguard/tools/advanced"_i18n, []() { return config::get().advanced; }, [](bool on) {
        klog::info("tab", "play timer: advanced actions {} -> {}", config::get().advanced, on);
        config::get().advanced = on;
        ui::save_config();
    });
    show.help = "playguard/help/advanced";
    const auto shown = []() { return config::get().advanced; };
    // The switch shows the console's value until the change is made (after a
    // confirmation, and the unlock when the timer counts down).
    Line alarm = settings_lines::toggle("pa_alarm", "bell", "playguard/play_timer/alarm"_i18n,
                                        [this]() { return !(this->pt.alarm_disabled_valid && this->pt.alarm_disabled); },
                                        [this](bool on) { pt_flow::set_alarm(on, "", this->refresher()); });
    alarm.help = "playguard/help/alarm";
    // Only warning when the time is up: the alarm is all that says so, no
    // switch to turn it off (it stays while off, to turn it on).
    alarm.applies = [this, shown]() {
        return shown() && (!pt_flow::alarm_must_stay(this->pt) || (this->pt.alarm_disabled_valid && this->pt.alarm_disabled));
    };
    Line pause = settings_lines::value("pa_pause", "pause", "playguard/play_timer/pause"_i18n, {}, [this](After) { pt_flow::set_countdown(false, this->refresher()); });
    pause.help       = "playguard/help/countdown";
    pause.applies    = shown;
    Line resume      = settings_lines::value("pa_resume", "timer", "playguard/play_timer/resume"_i18n, {}, [this](After) { pt_flow::set_countdown(true, this->refresher()); });
    resume.applies   = shown;
    // Every day at 0 for "Block all games": Security puts the limits back, this would forget them.
    Line remove      = settings_lines::value("pa_remove", "trash", "playguard/cadran/week/remove"_i18n, {}, [this](After) {
        if (!ui::refuse_read_only()) this->remove_limit();
    });
    remove.help    = "playguard/help/remove_limit";
    remove.applies = [this]() { return any_limit(this->pt) && !console_lock::active(); };
    return { show, alarm, pause, resume, remove };
}

void PlayTimerScreen::onContentAvailable()
{
    klog::info("tab", "play timer: screen '{}' opened", id_of(this->kind));
    pctl_play_timer_query(&this->pt);
    std::string title;
    Lines       lines;
    switch (this->kind) {
        case Kind::BEDTIME:
            title = "playguard/play_timer/section_bedtime"_i18n;
            lines = this->bedtime_lines();
            break;
        case Kind::EXTRA:
            title = "playguard/play_timer/section_extra"_i18n;
            lines = this->extra_lines();
            break;
        case Kind::ADVANCED:
            title = "playguard/play_timer/section_advanced"_i18n;
            lines = this->advanced_lines();
            break;
    }
    if (auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView())) frame->setTitle(title);
    this->rows = std::make_unique<settings_rows::Rows>(root.getView(), std::move(lines));
    for (const char* id : { "ex_auto", "pa_alarm" })
        if (auto* cell = dynamic_cast<aurore::BooleanCell*>(this->rows->cell(id))) ui::guard_switch(cell);
    // Removing the limit: last, apart, in coral (as Security's "Delete all").
    if (aurore::DetailCell* remove = this->rows->cell("pa_remove")) remove->setMarginTop(24);
    cadran::List list(root, root);
    list.apply(this->rows->icons());
    if (cadran::Card* danger = this->rows->cell("pa_remove") ? list.card_of("pa_remove") : nullptr) danger->setAccent("cadran/coral_line");
    this->refresh();
    if (aurore::View* first = root->getDefaultFocus()) aurore::Application::giveFocus(first);
}

void PlayTimerScreen::onResume()
{
    aurore::Activity::onResume();
    if (this->rows) this->refresh();
}

void PlayTimerScreen::refresh()
{
    pctl_play_timer_query(&this->pt);
    klog::verbose("tab", "play timer: screen '{}' refreshed (valid {}, firmware ok {})", id_of(this->kind), this->pt.valid, this->pt.fw_supported);
    this->rows->refresh();
    // Read-only: what writes stays in sight, greyed (A says why).
    const bool writable = this->pt.fw_supported && !app::read_only();
    for (const char* id : { "bt_start", "bt_days", "bt_end", "ex_amounts", "ex_auto", "pa_alarm", "pa_pause", "pa_resume" })
        if (aurore::DetailCell* cell = this->rows->cell(id)) ui::show_writable(cell, writable);
    if (aurore::DetailCell* cell = this->rows->cell("pa_remove")) ui::show_writable(cell, writable, "cadran/coral", "cadran/text2");
}

void PlayTimerScreen::remove_limit()
{
    klog::info("tab", "play timer: limit removal asked");
    pt_flow::confirm_write("playguard/play_timer/remove_body"_i18n, "playguard/play_timer/remove_confirm"_i18n,
                           [again = this->refresher()](bool did_unlock) {
                               const Result rc = pt_flow::clear_days("remove");
                               if (R_FAILED(rc)) klog::error("tab", "play timer: limit removal failed, rc 0x{:x}", (unsigned)rc);
                               else klog::info("tab", "play timer: limit removed (unlocked for it: {})", did_unlock);
                               pt_flow::finish_write(rc, did_unlock, "playguard/play_timer/removed"_i18n,
                                                     "playguard/play_timer/remove_err"_i18n, again);
                           }, nullptr, true);
}

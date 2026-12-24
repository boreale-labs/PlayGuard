// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "action/week_edit.hpp"

#include <algorithm>
#include <array>
#include <initializer_list>

#include <aurore/cadran/ui/cadran_modal.hpp>

#include "action/pt_flow.hpp"
#include "action/week_budget_flow.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/week_start.hpp"

using namespace aurore::literals;

namespace week_words
{

namespace
{
// "2 h", "1 h to 3 h", "no limit": the days `days` of `v`.
std::string range(const uint16_t* v, std::initializer_list<int> days)
{
    uint16_t lo = PT_DAY_NOLIMIT, hi = 0;
    bool none = false;
    for (int d : days) {
        if (v[d] == PT_DAY_NOLIMIT) {
            none = true;
            continue;
        }
        lo = std::min(lo, v[d]);
        hi = std::max(hi, v[d]);
    }
    if (lo == PT_DAY_NOLIMIT) return "playguard/cadran/week/no_limit"_i18n;
    if (lo == hi && !none) return ui::fmt_limit(lo);
    return aurore::getStr("playguard/play_timer/profile_range", ui::fmt_limit(lo),
                        none ? "playguard/cadran/week/no_limit"_i18n : ui::fmt_limit(hi));
}
}   // namespace

// The week in a sentence: the same every day, or weekdays and weekend.
std::string summary(const uint16_t v[7])
{
    bool same = true;
    for (int d = 1; d < 7; d++) same = same && v[d] == v[0];
    if (same) return v[0] == PT_DAY_NOLIMIT ? "playguard/play_timer/perday/pick_no_limit"_i18n
                                            : aurore::getStr("playguard/cadran/week/every_day", ui::fmt_limit(v[0]));
    return aurore::getStr("playguard/cadran/week/summary", range(v, { 1, 2, 3, 4, 5 }), range(v, { 6, 0 }));
}

std::string limit(uint16_t value)
{
    return value == PT_DAY_NOLIMIT ? "—" : ui::fmt_limit(value);
}

std::string minutes(const uint16_t v[7])
{
    std::string out;
    for (int d = 0; d < 7; d++) out += (d ? " " : "") + std::to_string(v[d] == PT_DAY_NOLIMIT ? -1 : (int)v[d]);
    return out;
}

}   // namespace week_words

WeekEdit& console_week()
{
    static WeekEdit week;
    return week;
}

void WeekEdit::read(const PtState& now)
{
    // The changes not saved yet stay over a new read, as in the per-day editor;
    // the other days follow the console's (a profile applied, a parent's order).
    const int kept = this->changed();
    this->pt       = now;
    if (!now.valid) {
        klog::verbose("tab", "week: the timer could not be read");
        return;
    }
    bool edited[7];
    for (int d = 0; d < 7; d++) edited[d] = this->days[d] != this->base[d];
    // While a weekly budget applies the console holds the week it lowered:
    // the editor shows and saves the week the parent set (rules.json's).
    const week_budget_flow::Status budget = week_budget_flow::status(this->pt);
    this->budget_on = budget.rules_on && budget.budget_min > 0;
    for (int d = 0; d < 7; d++)
        this->base[d] = this->budget_on ? (budget.nominal[d] >= 1440 ? PT_DAY_NOLIMIT : budget.nominal[d]) : this->pt.day_min[d];
    klog::verbose("tab", "week: read [{}] (budget {} min, rules on {}, unsaved changes kept {})", week_words::minutes(this->base),
                  (int)budget.budget_min, budget.rules_on, kept);
    for (int d = 0; d < 7; d++)
        if (!edited[d]) this->days[d] = this->base[d];
}

void WeekEdit::start(const uint16_t week[7])
{
    this->pt        = {};
    this->pt.valid  = true;
    this->budget_on = false;
    std::copy_n(week, 7, this->base);
    std::copy_n(week, 7, this->days);
}

int WeekEdit::changed() const
{
    int count = 0;
    for (int d = 0; d < 7; d++) count += this->pt.valid && this->days[d] != this->base[d];
    return count;
}

std::string WeekEdit::count_text() const
{
    const int count = this->changed();
    return !count      ? ""
           : count == 1 ? "playguard/play_timer/perday/unsaved_count_one"_i18n
                        : aurore::getStr("playguard/play_timer/perday/unsaved_count", count);
}

std::string WeekEdit::changes_text() const
{
    if (!this->changes()) return "";
    int first = 0;   // from the week's first day
    while (this->days[week_start::day_at(first, ui::week_first())] == this->base[week_start::day_at(first, ui::week_first())]) first++;
    const int day = week_start::day_at(first, ui::week_first());
    return this->count_text() + " · " +
           aurore::getStr("playguard/cadran/week/first_change", ui::day_short(day), week_words::limit(this->base[day]), week_words::limit(this->days[day]));
}

bool WeekEdit::may_edit() const
{
    if (ui::refuse_read_only()) {
        klog::info("tab", "week: edit refused (read-only)");
        return false;
    }
    if (this->pt.valid) return true;
    klog::warn("tab", "week: edit refused, the console's timer could not be read");
    ui::notify("playguard/play_timer/perday/unavailable"_i18n);
    return false;
}

void WeekEdit::set(int day, uint16_t value)
{
    klog::debug("tab", "week: day {} edited {} -> {} min (65535 = none)", day, (int)this->days[day], (int)value);
    this->days[day] = value;
}

void WeekEdit::copy(int day, bool weekend)
{
    klog::debug("tab", "week: day {} copied to the {} ({} min)", day, weekend ? "weekend" : "weekdays", (int)this->days[day]);
    for (int d = 0; d < 7; d++)
        if ((d == 0 || d == 6) == weekend) this->days[d] = this->days[day];
}

void WeekEdit::pick(int day, std::function<void()> then)
{
    klog::debug("tab", "week: limit picker opened for day {} (now {})", day, (int)this->days[day]);
    pt_flow::pick_limit(aurore::getStr("playguard/play_timer/perday/pick_title", ui::day_name(day)), this->days[day],
                        [this, day, then = std::move(then)](uint16_t value) {
                            this->set(day, value);
                            then();
                        });
}

void WeekEdit::save(std::function<void()> refresh)
{
    if (!this->pt.valid) {
        klog::warn("tab", "week: save impossible, the console's timer could not be read");
        ui::notify("playguard/play_timer/perday/unavailable"_i18n);
        return;
    }
    if (!this->changes()) {
        klog::debug("tab", "week: save with no change");
        ui::notify("playguard/play_timer/perday/no_changes"_i18n);
        return;
    }
    if (ui::refuse_read_only()) {
        klog::info("tab", "week: save refused (read-only)");
        return;
    }
    klog::info("tab", "week: save asked [{}] -> [{}] (budget {})", week_words::minutes(this->base), week_words::minutes(this->days), this->budget_on);
    // As the per-day editor: no question unless the timer is counting down
    // (then the one dialog explains the temporary unlock).
    std::array<uint16_t, 7> snapshot;
    std::ranges::copy(this->days, snapshot.begin());
    // A weekly budget applies: the week is the nominal one, the console
    // gets what the budget holds for it (action/week_budget_flow).
    if (this->budget_on) {
        week_budget_flow::save_week(this->pt, snapshot.data(), std::move(refresh));
        return;
    }
    uint8_t set = 0;   // the days changed, the only ones given
    for (int d = 0; d < 7; d++)
        if (this->days[d] != this->base[d]) set |= (uint8_t)(1u << d);
    pt_flow::confirm_write("", "playguard/play_timer/confirm_set"_i18n, [refresh = std::move(refresh), snapshot, set](bool did_unlock) {
        const Result rc = week_budget_flow::write_days(snapshot.data(), set, "per_day");
        if (R_FAILED(rc)) klog::error("tab", "week: write failed, rc 0x{:x} (unlocked for it: {})", (unsigned)rc, did_unlock);
        else klog::info("tab", "week: written [{}] (unlocked for it: {})", week_words::minutes(snapshot.data()), did_unlock);
        pt_flow::finish_write(rc, did_unlock, "playguard/play_timer/written_days"_i18n, "playguard/play_timer/write_err"_i18n, refresh);
    }, snapshot.data(), false, "playguard/cadran/week/save_title"_i18n);
}

void WeekEdit::discard(std::function<void()> then)
{
    if (!this->changes()) {
        klog::debug("tab", "week: discard with nothing to discard");
        ui::notify("playguard/play_timer/perday/nothing_to_discard"_i18n);
        return;
    }
    ui::confirm("playguard/play_timer/perday/discard_body"_i18n, "playguard/play_timer/perday/discard_confirm"_i18n, [this, then = std::move(then)]() {
        klog::info("tab", "week: unsaved changes discarded [{}] -> [{}]", week_words::minutes(this->days), week_words::minutes(this->base));
        std::ranges::copy(this->base, this->days);
        then();
    }, nullptr, true);
}

void WeekEdit::ask_before_leaving(std::function<void()> leave)
{
    if (!this->changes()) {
        leave();
        return;
    }
    klog::info("tab", "week: leaving with {} day(s) not saved, asked", this->changed());
    auto* dialog = ui::dialog(aurore::getStr("playguard/play_timer/perday/leave_body", this->changes_text()));
    dialog->addButton("playguard/play_timer/perday/leave_without"_i18n, [this, leave]() {
        klog::info("tab", "week: left without saving [{}]", week_words::minutes(this->days));
        std::ranges::copy(this->base, this->days);
        leave();
    });
    // Saved, the console says so: read again, nothing is left to save. Refused
    // or failed, the changes are still there, and so is the screen.
    dialog->addButton("playguard/play_timer/perday/section_save"_i18n, [this, leave]() {
        this->save([this, leave]() {
            PtState now;
            pctl_play_timer_query(&now);
            this->read(now);
            if (now.valid && !this->changes()) leave();
        });
    });
    cadran::style_dialog(dialog, cadran::Emphasis::PRIMARY);
    if (aurore::View* save = dialog->getView("aurore/dialog/button2")) dialog->setLastFocusedView(save);
    dialog->open();
}

// pt_flow: extra time today, no more play today, extra time planned for a
// later day, and putting the usual limit back afterwards (the records in
// config extra_* and bonus_*).
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "action/pt_flow.hpp"

#include <aurore.hpp>

#include <aurore/cadran/ui/cadran_modal.hpp>

#include "action/console_lock.hpp"
#include "action/history_flow.hpp"
#include "action/linked_logic.hpp"
#include "action/pin_lock.hpp"
#include "action/pt_flow_internal.hpp"
#include "action/pt_logic.hpp"
#include "action/sync_flow.hpp"
#include "action/week_budget_flow.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/group_store.hpp"
#include "util/klog.hpp"
#include "util/rules_store.hpp"

using namespace aurore::literals;

namespace pt_flow
{

// "No more play today" can wait this long, for a save.
static constexpr int STOP_SOON_MIN = 5;

// Extra time and "no more play" are for one day of the usual limits: with
// every day at 0 they would open a hole in the console lock.
static bool refuse_console_lock()
{
    if (!console_lock::active()) return false;
    ui::info("playguard/console_lock/blocks_change"_i18n);
    return true;
}

void clear_extra_record()
{
    auto& cfg = config::get();
    cfg.extra_weekday = -1;
    cfg.extra_date.clear();
    ui::save_config();
}

pt_logic::ExtraRecord extra_record()
{
    const auto& cfg = config::get();
    pt_logic::ExtraRecord rec;
    rec.weekday = cfg.extra_weekday;
    rec.date    = cfg.extra_date;
    rec.base    = (uint16_t)cfg.extra_base;
    rec.value   = (uint16_t)cfg.extra_value;
    return rec;
}

// What to put back later, saved *before* the write it describes: should the
// app stop between the two, the limit still comes back. False when it could
// not be saved, and then nothing must be written (it would never be put back).
// `date`: the day of `wd`, read with it (not at the confirmation, which may
// come after midnight).
static bool save_extra_record(int wd, const std::string& date, uint16_t base, uint16_t value)
{
    auto& c = config::get();
    c.extra_weekday = wd;
    c.extra_date    = date;
    c.extra_base    = base;
    c.extra_value   = value;
    return ui::save_config_now();
}

void set_extra_record(const pt_logic::ExtraRecord& prev)
{
    auto& c = config::get();
    c.extra_weekday = prev.weekday;
    c.extra_date    = prev.date;
    c.extra_base    = prev.base;
    c.extra_value   = prev.value;
    ui::save_config();
}

pt_logic::BonusRecord bonus_record()
{
    const auto& cfg = config::get();
    pt_logic::BonusRecord rec;
    rec.weekday = cfg.bonus_weekday;
    rec.date    = cfg.bonus_date;
    rec.base    = (uint16_t)cfg.bonus_base;
    rec.value   = (uint16_t)cfg.bonus_value;
    return rec;
}

void clear_bonus_record()
{
    auto& cfg = config::get();
    cfg.bonus_weekday = -1;
    cfg.bonus_date.clear();
    cfg.bonus_base = cfg.bonus_value = 0;
    ui::save_config();
}

// The extra time days_given dropped, for an undo while PlayGuard is open.
static pt_logic::ExtraRecord s_dropped;

void days_given(const uint16_t days[7], uint8_t set)
{
    const pt_logic::ExtraRecord extra = extra_record();
    if (pt_logic::same_as_given(extra.weekday, extra.value, days, set)) {
        s_dropped = extra;
        clear_extra_record();
    }
    const pt_logic::BonusRecord bonus = bonus_record();
    if (pt_logic::same_as_given(bonus.weekday, bonus.value, days, set)) clear_bonus_record();
}

void days_undone(const uint16_t days[7], uint8_t set)
{
    const pt_logic::ExtraRecord was = s_dropped;
    s_dropped = {};
    if (config::get().extra_weekday >= 0 || was.date != ui::today_date()) return;
    if (pt_logic::same_as_given(was.weekday, was.value, days, set)) set_extra_record(was);
}

// Saved before the write, as the extra-time record (and put back as it was
// when the write fails).
static bool save_bonus_record(const pt_logic::BonusRecord& rec)
{
    auto& c = config::get();
    c.bonus_weekday = rec.weekday;
    c.bonus_date    = rec.date;
    c.bonus_base    = rec.base;
    c.bonus_value   = rec.value;
    return ui::save_config_now();
}

static void plan_bonus(std::function<void()> refresh);
static void cancel_bonus(std::function<void()> refresh);

// Extra time on a linked console is the whole group's: group.json takes it,
// once (the others get it from this console's card, and what one of them plays
// of it is not the others' any more). PlayGuard being open, the agent writes no
// limit here, so today's is raised now, to what the agent would give this
// console; the agent corrects it from then on. `base`: today's limit in the
// week the parent set.
static void add_group_extra(int wd, const std::string& date, uint16_t base, uint16_t extra, std::function<void()> refresh)
{
    const linked_logic::Common common = linked_logic::parse_common(group_store::common_text());
    const group_store::Loaded seen = group_store::load();
    const uint16_t had = sync_group_extra(&seen.group, date.c_str());
    const int day = common.valid && common.quota_min > 0 ? common.quota_min : base;
    const std::string body = aurore::getStr("playguard/dashboard/extra_body_group", ui::fmt_limit(extra), ui::day_name_in_text(wd),
                                            ui::fmt_limit((uint16_t)(day + had)), ui::fmt_limit((uint16_t)std::min(day + had + extra, 1440)));
    klog::debug("group", "extra time: {} min asked for the group ({} given today already)", extra, had);
    confirm_write(body, "playguard/dashboard/extra_confirm"_i18n, [refresh, wd, date, base, extra, common](bool did_unlock) {
        const auto failed = [did_unlock, refresh](Result rc) {
            finish_write(rc, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
        };
        if (const Result gate = core_change_allowed(); R_FAILED(gate)) return failed(gate);
        PtState now;
        pctl_play_timer_query(&now);
        group_store::Loaded l = group_store::load();   // read again: the agent may have changed it
        if (!now.valid) return failed(NXM_RC_STATE_UNKNOWN);
        if (!sync_group_add_extra(&l.group, date.c_str(), extra)) {
            klog::warn("group", "extra time: not added to the group (no group, or the day is already at its most)");
            return failed(NXM_RC_STATE_UNKNOWN);
        }
        // This console's own extra time of today stays on top of the group's.
        const pt_logic::ExtraRecord rec = extra_record();
        const int own = pt_logic::recorded_today(rec, wd, date) && rec.value > rec.base ? rec.value - rec.base : 0;
        const int ceiling = linked_logic::extra_ceiling(common, sync_group_extra(&l.group, date.c_str()));
        const int wanted = ceiling >= 0 ? ceiling + own : now.day_min[wd] + extra;
        uint16_t days[7];
        for (int d = 0; d < 7; d++) days[d] = now.day_min[d];
        // Never lower than what the console holds: extra time takes nothing away.
        days[wd] = (uint16_t)std::max<int>(now.day_min[wd], std::min(wanted, 1439));
        const bool raise = days[wd] != now.day_min[wd];
        if (raise)
            if (const Result rc = write_days(days, "extra"); R_FAILED(rc)) return failed(rc);
        std::string error;
        if (!group_store::save(l, &error)) {
            klog::error("group", "extra time: group.json not saved: {}", error);
            if (raise) write_days(now.day_min, "restore_extra");
            return failed(NXM_RC_NOT_SAVED);
        }
        // A limit above the parent's week is recorded as the rules' own, or it
        // would stay there once the consoles are unlinked.
        if (raise && days[wd] > base && !rules_store::record_raised(rules_store::load(), wd, days[wd], &error))
            klog::warn("group", "extra time: the raised limit is not recorded for the agent: {}", error);
        klog::info("group", "extra time: {} min given to the group, today's limit here {} -> {}", extra, now.day_min[wd], days[wd]);
        history_flow::record_event("group", "", aurore::getStr("playguard/linked/done/extra", ui::fmt_limit(extra)));
        sync_flow::time_given(extra);   // answers a child's waiting request
        finish_write(0, did_unlock, aurore::getStr("playguard/linked/done/extra", ui::fmt_limit(extra)),
                     "playguard/play_timer/write_err"_i18n, refresh);
    });
}

// `extra` minutes more today (weekday `wd`, on `date`), after the
// confirmation (the picker below, or an amount's chip on Today).
static void add_extra(int wd, const std::string& date, uint16_t base, uint16_t extra, std::function<void()> refresh)
{
    const pt_logic::ExtraRecord rec = extra_record();
    const bool again = pt_logic::recorded_today(rec, wd, date);
    // Linked: the group's, unless this console was stopped for today, which is
    // its own to lift (the agent decides the same for an order).
    const bool stopped = again && rec.value < rec.base;
    const bool linked = group_store::shared();
    if (linked) {
        const group_store::Loaded l = group_store::load();
        if (sync_group_takes_bonus(&l.group, base, false, stopped)) return add_group_extra(wd, date, base, extra, std::move(refresh));
        klog::debug("group", "extra time: stays on this console (limit {} min, stopped today {})", base, stopped);
    }
    // What gets put back later is the limit before any extra time today.
    const pt_logic::ExtraPlan plan = pt_logic::plan_extra(base, extra, again, rec.base);
    const uint16_t value = plan.value, original = plan.original;
    // Put back by itself the next day, whatever the preference (pt_logic::restore_way).
    const std::string body = aurore::getStr("playguard/dashboard/extra_body_auto", ui::fmt_limit(extra),
                                          ui::day_name_in_text(wd), ui::fmt_limit(base), ui::fmt_limit(value),
                                          ui::fmt_limit(original));
    const std::string why = !linked ? std::string()
                          : stopped ? "playguard/linked/own_stopped"_i18n
                                    : "playguard/linked/this_console_only"_i18n;
    confirm_write(why.empty() ? body : body + "\n\n" + why, "playguard/dashboard/extra_confirm"_i18n,
                  [refresh, wd, date, base, extra, value, original](bool did_unlock) {
        PtState now;
        pctl_play_timer_query(&now);
        if (!now.valid || week_budget_flow::before_pause(now).day_min[wd] != base) {   // changed meanwhile: write nothing
            finish_write(NXM_RC_STATE_UNKNOWN, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
            return;
        }
        uint16_t days[7];
        for (int i = 0; i < 7; i++) days[i] = now.day_min[i];
        const pt_logic::ExtraRecord prev = extra_record();
        // An earlier day's extra time still in force goes back with this write:
        // the record is about to be replaced by today's.
        uint16_t write_value = value, write_original = original;
        const pt_logic::StaleExtra stale = pt_logic::stale_extra(prev, date, now);
        if (stale.fold) {
            aurore::Logger::info("play timer: extra time of {} put back with today's ({} min on weekday {})", prev.date, (int)stale.base, stale.weekday);
            days[stale.weekday] = stale.base;
            if (stale.weekday == wd) {   // the same weekday, a week or more later: counts from the limit put back
                const pt_logic::ExtraPlan fresh = pt_logic::plan_extra(stale.base, extra, false, 0);
                write_value = fresh.value;
                write_original = fresh.original;
            }
        }
        days[wd] = write_value;
        if (!save_extra_record(wd, date, write_original, write_value)) {
            finish_write(NXM_RC_NOT_SAVED, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
            return;
        }
        Result rc = write_days(days, "extra");
        if (R_FAILED(rc)) set_extra_record(prev);
        else sync_flow::time_given(extra);   // answers a child's waiting request
        finish_write(rc, did_unlock, aurore::getStr("playguard/dashboard/extra_done", ui::fmt_limit(value)),
                     "playguard/play_timer/write_err"_i18n, refresh);
    });
}

void add_extra_time(const PtState& pt, std::function<void()> refresh)
{
    if (refuse_console_lock()) return;
    ui::SameTime same;   // the weekday and the date, of one moment
    const int wd = ui::today_weekday();
    const std::string date = ui::today_date();
    if (!pt.valid || pt.day_min[wd] == PT_DAY_NOLIMIT) return;
    // Play timer › Extra time amounts.
    const std::vector<int> amounts = config::get().extra_amounts;
    std::vector<std::string> labels;
    for (int e : amounts) labels.push_back("+" + ui::fmt_limit((uint16_t)e));
    // Then another day: a bonus planned for it, or the one planned already
    // (which can be cancelled).
    const pt_logic::BonusRecord bonus = bonus_record();
    const bool planned = bonus.weekday >= 0;
    labels.push_back(planned ? aurore::getStr("playguard/dashboard/bonus_planned_row", ui::day_name(bonus.weekday),
                                            "+" + ui::fmt_limit((uint16_t)(bonus.value - bonus.base)))
                             : "playguard/dashboard/bonus_row"_i18n);
    const uint16_t base = week_budget_flow::before_pause(pt).day_min[wd];
    if (base == PT_DAY_NOLIMIT) {   // only a pause holds the day
        ui::info(aurore::getStr("playguard/dashboard/bonus_no_limit", ui::day_name(wd)));
        return;
    }
    // A list of actions, not of values: no row is checked.
    ui::pick("playguard/dashboard/extra_title"_i18n, labels, 0, [refresh, wd, date, base, amounts, planned](int index) {
        if ((size_t)index == amounts.size()) {
            if (planned) cancel_bonus(refresh);
            else plan_bonus(refresh);
            return;
        }
        add_extra(wd, date, base, (uint16_t)amounts[index], refresh);
    }, false);
}

// Extra time on a later day: the day (tomorrow and the five after, each with
// its limit), the amount, the confirmation; that day's limit is raised now
// and put back once the day is over.
static void plan_bonus(std::function<void()> refresh)
{
    PtState pt;
    pctl_play_timer_query(&pt);
    pt = week_budget_flow::as_set(pt);   // that day as the parent set it, not as a rule holds it
    ui::SameTime same;   // the date and the weekday, of one moment
    const std::vector<pt_logic::PlanDay> days = pt_logic::bonus_days(ui::today_date(), ui::today_weekday());
    if (!pt.valid || days.empty()) {
        ui::refuse(NXM_RC_STATE_UNKNOWN);
        return;
    }
    std::vector<std::string> labels, details;
    for (const pt_logic::PlanDay& d : days) {
        labels.push_back(ui::day_name(d.weekday));
        details.push_back(ui::fmt_limit(pt.day_min[d.weekday]));
    }
    ui::pick("playguard/dashboard/bonus_day_title"_i18n, labels, 0, [days, pt, refresh](int index) {
        const pt_logic::PlanDay day = days[(size_t)index];
        if (!pt_logic::can_plan_bonus(pt, day.weekday, app::read_only())) {
            ui::info(aurore::getStr("playguard/dashboard/bonus_no_limit", ui::day_name(day.weekday)));
            return;
        }
        const std::vector<int> amounts = config::get().extra_amounts;
        std::vector<std::string> amount_labels;
        for (int e : amounts) amount_labels.push_back("+" + ui::fmt_limit((uint16_t)e));
        const uint16_t base = pt.day_min[day.weekday];
        ui::pick(aurore::getStr("playguard/dashboard/bonus_amount_title", ui::day_name(day.weekday)), amount_labels, 0,
                 [day, base, amounts, refresh](int i) {
            const uint16_t value = pt_logic::plan_extra(base, (uint16_t)amounts[(size_t)i], false, base).value;
            std::string body = aurore::getStr("playguard/dashboard/bonus_body", ui::day_name(day.weekday),
                                            ui::fmt_limit(base), ui::fmt_limit(value), ui::fmt_limit(base));
            // The weekly limit still caps the week.
            PtState live;
            pctl_play_timer_query(&live);
            if (const std::string note = week_budget_flow::note(live); !note.empty()) body += "\n\n" + note;
            // That day's limit is one of the group's settings.
            if (group_store::shared()) body += "\n\n" + "playguard/linked/applies_to_all"_i18n;
            confirm_write(body, "playguard/dashboard/extra_confirm"_i18n, [day, base, value, refresh](bool did_unlock) {
                PtState now;
                pctl_play_timer_query(&now);
                now = week_budget_flow::as_set(now);
                if (!now.valid || now.day_min[day.weekday] != base) {   // changed meanwhile: write nothing
                    finish_write(NXM_RC_STATE_UNKNOWN, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
                    return;
                }
                uint16_t new_days[7];
                for (int d = 0; d < 7; d++) new_days[d] = now.day_min[d];
                new_days[day.weekday] = value;
                const pt_logic::BonusRecord prev = bonus_record();
                pt_logic::BonusRecord rec;
                rec.weekday = day.weekday;
                rec.date    = day.date;
                rec.base    = base;
                rec.value   = value;
                if (!save_bonus_record(rec)) {
                    finish_write(NXM_RC_NOT_SAVED, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
                    return;
                }
                // In the week the rules hold the console to as well: the agent
                // lowers any limit above it.
                const Result rc = week_budget_flow::write_for_now(new_days, (uint8_t)(1u << day.weekday), "bonus");
                if (R_FAILED(rc)) save_bonus_record(prev);
                finish_write(rc, did_unlock,
                             aurore::getStr("playguard/dashboard/bonus_done", ui::day_name(day.weekday),
                                          "+" + ui::fmt_limit((uint16_t)(value - base))),
                             "playguard/play_timer/write_err"_i18n, refresh);
            });
        }, false);
    }, false, details);
}

// The bonus planned, cancelled before its day: the limit put back now (a
// tightening, asked as any change).
static void cancel_bonus(std::function<void()> refresh)
{
    const pt_logic::BonusRecord rec = bonus_record();
    if (rec.weekday < 0) return;
    std::string body = aurore::getStr("playguard/dashboard/bonus_cancel_body", ui::day_name(rec.weekday),
                                      "+" + ui::fmt_limit((uint16_t)(rec.value - rec.base)), ui::fmt_limit(rec.base));
    if (group_store::shared()) body += "\n\n" + "playguard/linked/applies_to_all"_i18n;
    confirm_write(body, "playguard/dashboard/bonus_cancel"_i18n, [rec, refresh](bool did_unlock) {
        PtState now;
        pctl_play_timer_query(&now);
        now = week_budget_flow::as_set(now);
        if (!now.valid) {
            finish_write(NXM_RC_STATE_UNKNOWN, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
            return;
        }
        if (now.day_min[rec.weekday] != rec.value) {   // changed since: nothing to put back
            clear_bonus_record();
            finish_write(0, did_unlock, "playguard/dashboard/bonus_cancelled"_i18n, "", refresh);
            return;
        }
        uint16_t days[7];
        for (int d = 0; d < 7; d++) days[d] = now.day_min[d];
        days[rec.weekday] = rec.base;
        const Result rc = week_budget_flow::write_for_now(days, (uint8_t)(1u << rec.weekday), "restore_bonus");
        if (R_SUCCEEDED(rc)) clear_bonus_record();
        finish_write(rc, did_unlock, "playguard/dashboard/bonus_cancelled"_i18n, "playguard/play_timer/write_err"_i18n, refresh);
    });
}

void add_extra_minutes(const PtState& pt, uint16_t minutes, std::function<void()> refresh)
{
    if (refuse_console_lock()) return;
    ui::SameTime same;   // the weekday and the date, of one moment
    const int wd = ui::today_weekday();
    if (!pt.valid || pt.day_min[wd] == PT_DAY_NOLIMIT) return;
    const uint16_t base = week_budget_flow::before_pause(pt).day_min[wd];
    if (base == PT_DAY_NOLIMIT) {   // only a pause holds the day
        ui::info(aurore::getStr("playguard/dashboard/bonus_no_limit", ui::day_name(wd)));
        return;
    }
    add_extra(wd, ui::today_date(), base, minutes, refresh);
}

// Today's limit (weekday `wd`, on `date`) to `value`: 0 (no more play now) or
// a few minutes more than played (pt_logic::stop_soon_limit). Put back the
// next day like extra time.
static void stop_at(const PtState& pt, int wd, const std::string& date, uint16_t value, std::function<void()> refresh)
{
    const uint16_t base = week_budget_flow::before_pause(pt).day_min[wd];
    const pt_logic::ExtraRecord rec = extra_record();
    const bool again = pt_logic::recorded_today(rec, wd, date);
    const pt_logic::ExtraPlan plan = pt_logic::plan_stop(base, again, rec.base);
    const uint16_t original = plan.original;
    uint16_t new_days[7];
    for (int i = 0; i < 7; i++) new_days[i] = pt.day_min[i];
    new_days[wd] = value;
    const bool auto_restore = config::get().extra_auto_restore;
    std::string body = value == 0
        ? aurore::getStr(auto_restore ? "playguard/dashboard/stop_body_auto" : "playguard/dashboard/stop_body",
                       ui::day_name_in_text(wd), ui::fmt_limit(original))
        : aurore::getStr(auto_restore ? "playguard/dashboard/stop_soon_body_auto" : "playguard/dashboard/stop_soon_body",
                       ui::day_name_in_text(wd), ui::fmt_limit(value), ui::fmt_limit(original));
    // Said once: confirm_write adds it to its own warning when the time
    // played is known.
    // A warning only at the limit: nothing is stopped, the console warns.
    if (pt.alarm_only) body += "\n\n" + "playguard/dashboard/stop_alarm_only"_i18n;
    else if (value == 0 && pt_logic::suspend_warning_min(pt, wd, new_days) < 0)
        body += " " + "playguard/play_timer/unsaved"_i18n;
    // For this console alone: the group shares settings, not a stop.
    if (group_store::shared()) body += "\n\n" + "playguard/linked/this_console_only"_i18n;
    confirm_write(body, "playguard/dashboard/stop_confirm"_i18n, [refresh, wd, date, base, original, value](bool did_unlock) {
        PtState now;
        pctl_play_timer_query(&now);
        if (!now.valid || week_budget_flow::before_pause(now).day_min[wd] != base) {   // changed meanwhile: write nothing
            finish_write(NXM_RC_STATE_UNKNOWN, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
            return;
        }
        uint16_t days[7];
        for (int i = 0; i < 7; i++) days[i] = now.day_min[i];
        const pt_logic::ExtraRecord prev = extra_record();
        // As for extra time: an earlier day's limit still raised goes back with this write.
        uint16_t write_original = original;
        const pt_logic::StaleExtra stale = pt_logic::stale_extra(prev, date, now);
        if (stale.fold) {
            aurore::Logger::info("play timer: extra time of {} put back with today's stop ({} min on weekday {})", prev.date, (int)stale.base, stale.weekday);
            days[stale.weekday] = stale.base;
            if (stale.weekday == wd) write_original = stale.base;
        }
        days[wd] = value;
        if (!save_extra_record(wd, date, write_original, value)) {
            finish_write(NXM_RC_NOT_SAVED, did_unlock, "", "playguard/play_timer/write_err"_i18n, refresh);
            return;
        }
        Result rc = write_days(days, "stop");
        if (R_FAILED(rc)) set_extra_record(prev);
        finish_write(rc, did_unlock, value == 0 ? "playguard/dashboard/stop_done"_i18n : "playguard/dashboard/stop_soon_done"_i18n,
                     "playguard/play_timer/write_err"_i18n, refresh);
    }, new_days, true);
}

void stop_today(const PtState& pt, std::function<void()> refresh)
{
    if (refuse_console_lock()) return;
    if (!pt.valid) return;
    ui::SameTime same;   // the weekday and the date, of one moment
    const int wd = ui::today_weekday();
    const std::string date = ui::today_date();
    // Suspending can lose unsaved progress: when the time played is known,
    // "in 5 minutes" leaves time to save.
    const int soon = pt_logic::stop_soon_limit(pt, wd, STOP_SOON_MIN);
    if (soon < 0) {
        stop_at(pt, wd, date, 0, refresh);
        return;
    }
    const PtState copy = pt;
    ui::pick("playguard/dashboard/stop_title"_i18n,
             { "playguard/dashboard/stop_now"_i18n, "playguard/dashboard/stop_soon"_i18n }, 0,
             [copy, wd, date, soon, refresh](int index) { stop_at(copy, wd, date, index == 0 ? 0 : (uint16_t)soon, refresh); },
             false);
}

}   // namespace pt_flow

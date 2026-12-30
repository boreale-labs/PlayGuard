// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/week_budget_flow.hpp"

#include <aurore.hpp>

#include <algorithm>
#include <array>

#include "action/play_data.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_flow_internal.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/date.hpp"
#include "util/group_store.hpp"
#include "util/klog.hpp"
#include "util/config.hpp"
#include "util/rules_store.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;

namespace week_budget_flow
{

namespace
{
using week_budget_logic::NOLIMIT;

uint16_t wire(uint16_t console_minutes)
{
    return console_minutes == PT_DAY_NOLIMIT ? NOLIMIT : std::min<uint16_t>(console_minutes, NOLIMIT);
}

uint16_t to_console(uint16_t wire_minutes)
{
    return wire_minutes >= NOLIMIT ? PT_DAY_NOLIMIT : wire_minutes;
}

// The days played, from the play data last read: the last seven dates of
// every account, as the activity journal counts them.
bool played_days(std::vector<week_budget_logic::DaySpent>* out)
{
    const auto stats = play_data::latest("");
    if (!stats || !stats->windows_ok) return false;
    const std::string today = ui::today_date();
    for (int k = 0; k < 7; k++) {
        uint64_t s = 0;
        for (uint32_t g = 0; g < stats->count; g++) s += stats->games[g].day_s[k];
        out->push_back({ date::add_days(today, -k), (uint32_t)std::min<uint64_t>(s, UINT32_MAX) });
        aurore::Logger::verbose("week budget: {} played {} s over {} game(s)", out->back().date, s, stats->count);
    }
    return true;
}

// The day the budget's week begins on: the one rules.json names while a budget
// is set, which the agent follows; the calendar's for a new one.
int first_day(const rules_file::Rules& r)
{
    return r.valid && r.week_budget_min > 0 && r.week_first_day >= 0 ? r.week_first_day : ui::week_first();
}

week_budget_logic::Plan plan_for(const PtState& pt, uint16_t budget, const uint16_t nominal[7], int first, bool* played_ok)
{
    week_budget_logic::Input in;
    in.budget_min = budget;
    std::copy(nominal, nominal + 7, in.nominal);
    in.first_day = first;
    in.today = ui::today_date();
    *played_ok = played_days(&in.journal);
    if (!*played_ok) aurore::Logger::debug("week budget: no usable play data, the plan counts nothing played");
    // Today's play counts in the week too: the plan takes it from the ledger.
    in.ledger = in.journal;
    uint16_t current[7];
    for (int d = 0; d < 7; d++) current[d] = wire(pt.day_min[d]);
    in.current = current;
    const week_budget_logic::Plan plan = week_budget_logic::plan(in);
    aurore::Logger::debug("week budget: plan for {} min, week starts on day {}, played data {}, {}", budget, in.first_day,
                          *played_ok ? "read" : "missing", plan.active ? "active" : "not active");
    return plan;
}

// What the console should hold for the budget `budget` over `nominal`: the
// plan's week (from the day `first`), or the nominal one without a budget.
std::array<uint16_t, 7> week_to_hold(const PtState& pt, uint16_t budget, const uint16_t nominal[7], int first)
{
    bool ok = false;
    const week_budget_logic::Plan p = plan_for(pt, budget, nominal, first, &ok);
    std::array<uint16_t, 7> out{};
    for (int d = 0; d < 7; d++) out[d] = to_console(budget > 0 && p.active ? p.effective[d] : nominal[d]);
    aurore::Logger::verbose("week budget: the console should hold {} {} {} {} {} {} {} min", out[0], out[1], out[2], out[3],
                            out[4], out[5], out[6]);
    return out;
}

bool differs(const PtState& pt, const std::array<uint16_t, 7>& days)
{
    for (int d = 0; d < 7; d++)
        if (wire(days[d]) != wire(pt.day_min[d])) return true;
    return false;
}

// The console now holds `week` on the days of `set` for the rules `r`: the ones
// below the parent's are the rules', for the agent to raise again later.
void record_held(const rules_file::Rules& r, const std::array<uint16_t, 7>& week, uint8_t set)
{
    std::string error;
    if (!rules_store::record_held(r, week.data(), set, &error))
        klog::warn("limits", "the days the rules lowered were not recorded: {}", error);
}

// The days a write of held() settles: all of them under a budget (its plan
// covers the week), else the ones given.
uint8_t settled(const rules_file::Rules& r, uint8_t set)
{
    return r.week_budget_min > 0 ? week_budget_logic::EVERY_DAY : set;
}

// `week`, about to be written over `pt`, with what was decided for today alone
// still in it (pt_logic::keep_today). Not under the console lock, whose zeros
// say nothing of today.
pt_logic::ExtraRecord keep_today(uint16_t now, std::array<uint16_t, 7>& week, uint8_t given)
{
    if (config::get().console_lock) return {};
    return pt_logic::keep_today(pt_flow::extra_record(), ui::today_date(), ui::today_weekday(), now, week.data(), given);
}

uint16_t console_today(const PtState& pt)
{
    const int wd = ui::today_weekday();
    return pt.valid && wd >= 0 && wd <= 6 ? before_pause(pt).day_min[wd] : PT_DAY_NOLIMIT;
}

// That week is written: the record follows it, and a day with no more play is
// not one the rules lowered, or the agent would raise it again.
void kept_today(const pt_logic::ExtraRecord& rec, uint8_t& set)
{
    if (rec.weekday < 0) return;
    pt_flow::set_extra_record(rec);
    if (!pt_logic::restore_tightens(rec)) set &= (uint8_t)~(1u << rec.weekday);
}

// rules.json, then the limits when they differ, through the write gate. `given`:
// the days whose limit the parent changes with it.
void apply(const PtState& pt, const rules_file::Rules& rules, const std::array<uint16_t, 7>& days, uint8_t given,
           const std::string& confirm_label, std::function<void()> done)
{
    std::array<uint16_t, 7> shown = days;
    const pt_logic::ExtraRecord today = keep_today(console_today(pt), shown, given);
    pt_flow::confirm_write("", confirm_label, [pt, rules, shown, today, given, done](bool did_unlock) {
        std::string error;
        const auto finish = [did_unlock, done](Result rc) {
            pt_flow::finish_write(rc, did_unlock, "playguard/week_budget/saved"_i18n, "playguard/play_timer/write_err"_i18n,
                                  done ? done : []() {});
        };
        // The PIN before the file: the agent carries out what it says, whether
        // the console's days are written here or not.
        if (const Result gate = core_change_allowed(); R_FAILED(gate)) {
            aurore::Logger::info("week budget: refused before rules.json (0x{:08X})", (unsigned)gate);
            return finish(gate);
        }
        rules_file::Rules was = rules_store::load();
        if (!was.valid) {   // no file yet: the one to go back to has every rule off
            was = rules;
            was.active = false;
            was.week_budget_min = 0;
        }
        aurore::Logger::debug("week budget: saving rules.json ({} min a week), limits {}", rules.week_budget_min,
                              differs(pt, shown) ? "to write" : "unchanged");
        if (!rules_store::save(rules, &error)) {
            aurore::Logger::error("week budget: rules.json not saved: {}", error);
            ui::error("playguard/week_budget/save_err"_i18n, error);
            if (done) done();
            return;
        }
        Result rc = 0;
        if (differs(pt, shown)) rc = pt_flow::write_days(shown.data(), "week_budget");
        if (differs(pt, shown)) aurore::Logger::info("week budget: limits written, result 0x{:08X}", (unsigned)rc);
        // The console kept its limits: so do the rules.
        if (R_FAILED(rc) && !rules_store::save(was, &error)) aurore::Logger::error("week budget: rules.json not put back: {}", error);
        // The console lock's zeros are not the rules' own.
        if (R_SUCCEEDED(rc) && !config::get().console_lock) {
            uint8_t set = week_budget_logic::EVERY_DAY;
            kept_today(today, set);
            record_held(rules, shown, set);
        }
        if (R_SUCCEEDED(rc)) {
            uint16_t week[7];
            for (int d = 0; d < 7; d++) week[d] = to_console(rules.nominal[d]);
            pt_flow::days_given(week, given);
        }
        finish(rc);
    }, shown.data(), false, "");
}
}   // namespace

Status status(const PtState& pt)
{
    Status s;
    const rules_file::Rules r = rules_store::load();
    s.rules_on = r.valid && r.active;
    s.budget_min = s.rules_on ? r.week_budget_min : 0;
    for (int d = 0; d < 7; d++) s.nominal[d] = s.rules_on ? r.nominal[d] : wire(pt.day_min[d]);
    s.first_day = first_day(r);
    s.plan = plan_for(pt, s.budget_min, s.nominal, s.first_day, &s.played_ok);
    return s;
}

bool active()
{
    const rules_file::Rules r = rules_store::load();
    return r.valid && r.active && r.week_budget_min > 0;
}

PtState as_set(const PtState& pt)
{
    PtState out = pt;
    const rules_file::Rules r = rules_store::load();
    if (!pt.valid || !r.valid || !r.active) return out;
    // Without a budget only a pause lowers a day, and only the days it lowered
    // are not the parent's.
    const uint8_t low = r.week_budget_min > 0 ? week_budget_logic::EVERY_DAY : rules_store::lowered(pt.day_min);
    for (int d = 0; d < 7; d++)
        if (low & (1u << d)) out.day_min[d] = to_console(r.nominal[d]);
    return out;
}

PtState before_pause(const PtState& pt)
{
    const rules_file::Rules r = rules_store::load();
    const uint8_t low = pt.valid && r.valid && r.active ? rules_store::lowered(pt.day_min) : 0;
    PtState out = pt;
    if (!low) return out;
    if (r.week_budget_min == 0) {
        out = as_set(pt);
    } else {
        const std::array<uint16_t, 7> week = week_to_hold(pt, r.week_budget_min, r.nominal, first_day(r));
        for (int d = 0; d < 7; d++)
            if (low & (1u << d)) out.day_min[d] = std::max(pt.day_min[d], week[d]);
    }
    // The extra time already given today is the day's as well: the pause took it too.
    const int wd = ui::today_weekday();
    const config::Config& c = config::get();
    if (wd >= 0 && (low & (1u << wd)) && c.extra_weekday == wd && c.extra_date == ui::today_date())
        out.day_min[wd] = std::max(out.day_min[wd], (uint16_t)c.extra_value);
    return out;
}

bool parent_today(int weekday, uint16_t console, uint16_t& limit)
{
    if (weekday < 0 || weekday > 6) return false;
    PtState pt;
    pctl_play_timer_query(&pt);
    if (!pt.valid) return false;
    pt.day_min[weekday] = console;
    const uint16_t day = before_pause(pt).day_min[weekday];
    if (day <= console) return false;
    limit = day;
    return true;
}

std::array<uint16_t, 7> parent_week(const PtState& pt)
{
    std::array<uint16_t, 7> out{};
    const SyncRecords rec = sync_files::records_from(config::get());
    sync_exec_parent_week(&pt, &rec, out.data());
    for (auto& d : out) d = wire(d);
    // Rules just turned off, their days not put back yet: the file still has them.
    const rules_file::Rules r = rules_store::load();
    const uint8_t low = r.valid ? rules_store::lowered(out.data()) : 0;
    for (int d = 0; d < 7; d++)
        if (low & (1u << d)) out[d] = r.nominal[d];
    return out;
}

std::array<uint16_t, 7> lasting_week(const PtState& pt)
{
    // Under a budget rules.json's week, which has no extra time of the day.
    std::array<uint16_t, 7> out{};
    if (active()) std::ranges::copy(as_set(pt).day_min, out.begin());
    else {
        out = parent_week(pt);
        for (auto& d : out) d = to_console(d);
    }
    pt_logic::without_bonus(out.data(), pt_flow::bonus_record());
    return out;
}

std::array<uint16_t, 7> held(const PtState& pt, const uint16_t days[7], uint8_t set)
{
    std::array<uint16_t, 7> out{};
    std::copy(days, days + 7, out.begin());
    rules_file::Rules r = rules_store::load();
    if (!r.valid || !r.active) return out;
    if (r.week_budget_min == 0) {
        // The days not given stay as the console has them, a pause's included.
        for (int d = 0; d < 7 && pt.valid; d++)
            if (!(set & (1u << d))) out[d] = pt.day_min[d];
        return out;
    }
    week_budget_logic::take_days(r.nominal, days, set);
    return week_to_hold(pt, r.week_budget_min, r.nominal, first_day(r));
}

// `undone`: today's limit an undo puts back, its extra time included (`days` is
// without it), 0 none.
static Result put_days(const uint16_t days[7], uint8_t set, const std::string& source, const std::string& detail, uint16_t undone = 0)
{
    const rules_file::Rules was = rules_store::load();
    if (!was.valid || !was.active) return pt_flow::write_days(days, source, detail);
    // The PIN before the file, as in apply(): PlayGuard may be closed while it is asked.
    if (const Result gate = core_change_allowed(); R_FAILED(gate)) return gate;
    PtState pt;
    pctl_play_timer_query(&pt);
    std::array<uint16_t, 7> week = held(pt, days, set);
    // Without a budget the days not given are the console's already.
    pt_logic::ExtraRecord today;
    if (undone) today = keep_today(undone, week, 0);
    else if (was.week_budget_min > 0) today = keep_today(console_today(pt), week, set);
    rules_file::Rules r = was;
    week_budget_logic::take_days(r.nominal, days, set);
    std::string error;
    if (!rules_store::save(r, &error)) {
        klog::error("limits", "days not written by {}: rules.json not saved ({})", source, error);
        return NXM_RC_NOT_SAVED;
    }
    klog::info("limits", "rules.json takes the days given by {} (set 0x{:x}, budget {} min)", source, (unsigned)set, r.week_budget_min);
    const Result rc = pt_flow::write_days(week.data(), source, detail);
    if (R_SUCCEEDED(rc)) {
        uint8_t held_days = settled(r, set);
        kept_today(today, held_days);
        record_held(r, week, held_days);
    }
    // The console kept its limits: so does the week the parent set.
    if (R_FAILED(rc) && !rules_store::save(was, &error)) klog::error("limits", "rules.json not put back: {}", error);
    return rc;
}

Result write_days(const uint16_t days[7], uint8_t set, const std::string& source, const std::string& detail)
{
    const Result rc = put_days(days, set, source, detail);
    if (R_SUCCEEDED(rc)) pt_flow::days_given(days, set);
    return rc;
}

Result write_for_now(const uint16_t days[7], uint8_t set, const std::string& source)
{
    return put_days(days, set, source, "");
}

Result undo_days(const uint16_t days[7], uint8_t set)
{
    pt_flow::days_undone(days, set);
    uint16_t own[7];
    std::copy(days, days + 7, own);
    const pt_logic::ExtraRecord rec = pt_flow::extra_record();
    const bool extra = pt_logic::recorded_today(rec, ui::today_weekday(), ui::today_date()) && pt_logic::restore_tightens(rec) &&
                       pt_logic::same_as_given(rec.weekday, rec.value, days, set);
    const rules_file::Rules r = rules_store::load();
    if (!extra || !r.valid || !r.active) return put_days(days, set, "undo", "");
    own[rec.weekday] = rec.base;
    return put_days(own, set, "undo", "", rec.value);
}

Result clear_days(const std::string& source)
{
    uint16_t none[7];
    std::fill(none, none + 7, PT_DAY_NOLIMIT);
    if (active()) return write_days(none, week_budget_logic::EVERY_DAY, source);
    const Result rc = pt_flow::clear_days(source);
    rules_file::Rules r = rules_store::load();
    if (R_FAILED(rc) || !r.valid || !r.active) return rc;
    week_budget_logic::take_days(r.nominal, none, week_budget_logic::EVERY_DAY);
    std::string error;
    if (rules_store::save(r, &error)) {
        std::array<uint16_t, 7> week;
        week.fill(PT_DAY_NOLIMIT);
        record_held(r, week, week_budget_logic::EVERY_DAY);
        return rc;
    }
    klog::error("limits", "limits removed, but rules.json was not saved: {}", error);
    return NXM_RC_NOT_SAVED;
}

bool take_order_days(OrderDays& o, uint16_t days[7], uint8_t set)
{
    o = {};
    o.was = rules_store::load();
    o.set = set;
    std::copy(days, days + 7, o.given.begin());
    if (!o.was.valid || !o.was.active) return true;   // no rule holds the console: as given
    // The PIN of an order confirmed on the console, before the file. Refused, so
    // is the write that follows, which says why.
    if (R_FAILED(core_change_allowed())) return true;
    PtState pt;
    pctl_play_timer_query(&pt);
    const std::array<uint16_t, 7> week = held(pt, days, set);
    o.now = o.was;
    week_budget_logic::take_days(o.now.nominal, days, set);
    std::string error;
    if (!rules_store::save(o.now, &error)) {
        klog::error("limits", "order's days refused: rules.json not saved ({})", error);
        return false;
    }
    o.taken = true;
    for (int d = 0; d < 7; d++)
        if ((set & (1u << d)) && wire(week[d]) < wire(days[d])) days[d] = week[d];
    std::copy(days, days + 7, o.held.begin());
    klog::info("limits", "rules.json takes the days of an order (set 0x{:x}, budget {} min)", (unsigned)set, o.now.week_budget_min);
    return true;
}

void order_days_done(const OrderDays& o, bool written)
{
    if (written) pt_flow::days_given(o.given.data(), o.set);
    if (!o.taken) return;
    if (written) {
        record_held(o.now, o.held, o.set);
        return;
    }
    // The console kept its limits: so does the week the parent set.
    std::string error;
    if (!rules_store::save(o.was, &error)) klog::error("limits", "rules.json not put back: {}", error);
}

std::string note(const PtState& pt)
{
    const Status s = status(pt);
    if (s.budget_min == 0 || !s.plan.active || !s.played_ok) return "";
    return "playguard/week_budget/title"_i18n + " · " +
           (s.plan.exhausted ? aurore::getStr("playguard/week_budget/none_left", ui::day_name(s.first_day))
                             : aurore::getStr("playguard/week_budget/left", ui::fmt_minutes(s.plan.left_min)));
}

void set_budget(const PtState& pt, uint16_t minutes, std::function<void()> done)
{
    if (!pt.valid) {
        aurore::Logger::warning("week budget: not set, the console's limits cannot be read");
        ui::notify("playguard/play_timer/perday/unavailable"_i18n);
        return;
    }
    rules_file::Rules r = rules_store::load();
    if (r.newer) {
        aurore::Logger::warning("week budget: rules.json was written by a newer version, left alone");
        ui::error("playguard/week_budget/save_err"_i18n, "rules.json was written by a newer version");
        return;
    }
    // The week the parent set: rules.json's while it is on, else the
    // console's (without the console lock's zeros or today's extra time).
    const bool had = r.valid && r.active;
    aurore::Logger::info("week budget: set to {} min a week ({})", minutes, had ? "rules.json already on" : "rules.json created");
    if (!had) {
        r.valid = true;
        std::ranges::copy(parent_week(pt), r.nominal);
    }
    r.week_first_day = first_day(r);   // a budget already set keeps its week
    r.week_budget_min = minutes;
    // Another rule (the pauses, the consoles linked to this one) keeps the file on when the budget goes.
    r.active = minutes > 0 || (r.breaks_interval_min > 0 && r.breaks_pause_min > 0) || group_store::holds_rules();
    auto days = week_to_hold(pt, minutes, r.nominal, r.week_first_day);
    // Block all games stays on: the agent holds the week once it is lifted.
    if (config::get().console_lock) std::copy(pt.day_min, pt.day_min + 7, days.begin());
    apply(pt, r, days, 0, minutes > 0 ? "playguard/week_budget/apply"_i18n : "playguard/week_budget/remove"_i18n, done);
}

void save_week(const PtState& pt, const uint16_t nominal[7], std::function<void()> done)
{
    rules_file::Rules r = rules_store::load();
    if (!r.valid || r.newer) {
        aurore::Logger::warning("week budget: week not saved, rules.json is {}", r.newer ? "newer" : "not valid");
        ui::error("playguard/week_budget/save_err"_i18n, "rules.json is not usable");
        return;
    }
    uint8_t given = 0;
    for (int d = 0; d < 7; d++) {
        if (r.nominal[d] != wire(nominal[d])) given |= (uint8_t)(1u << d);
        r.nominal[d] = wire(nominal[d]);
    }
    aurore::Logger::info("week budget: nominal week saved ({} min budget)", r.week_budget_min);
    r.week_first_day = first_day(r);
    const auto days = week_to_hold(pt, r.week_budget_min, r.nominal, first_day(r));
    apply(pt, r, days, given, "playguard/week_budget/apply_week"_i18n, done);
}

bool move_week(int day)
{
    rules_file::Rules r = rules_store::load();
    if (!r.valid || r.newer || !r.active || r.week_budget_min == 0 || r.week_first_day == day) return true;
    if (const Result gate = core_change_allowed(); R_FAILED(gate)) {
        klog::info("limits", "the budget's week not moved to day {}: refused (0x{:08X})", day, (unsigned)gate);
        ui::refuse(gate);
        return false;
    }
    klog::info("limits", "the budget's week begins on day {} instead of {}", day, r.week_first_day);
    r.week_first_day = day;
    std::string error;
    if (rules_store::save(r, &error)) return true;
    klog::error("limits", "the budget's week not moved: {}", error);
    ui::error("playguard/week_budget/save_err"_i18n, error);
    return false;
}

SyncOutcome take_order(const SyncIntent& in, bool remote_timer_writes)
{
    SyncOutcome out;
    sync_outcome_init(&out);
    aurore::Logger::debug("week budget: order for {} min a week from the agent", in.minutes);
    if (!remote_timer_writes) {
        aurore::Logger::info("week budget: order refused, remote timer writes are off");
        out.reason = SyncReason_TimerWritesDisabled;
        return out;
    }
    if (app::read_only()) {
        aurore::Logger::info("week budget: order refused, the app is read-only");
        out.reason = SyncReason_ReadOnly;
        return out;
    }
    PtState pt;
    pctl_play_timer_query(&pt);
    uint16_t week[7] = {};
    const bool week_ok = pt.fw_supported && pt.valid;
    if (week_ok)
        std::ranges::copy(parent_week(pt), week);
    // Read again here: the agent may have rewritten the file since.
    const auto res = week_budget_logic::order(rules_store::load(), in.minutes, week, week_ok, ui::week_first());
    out.source = "remote_week_budget";
    aurore::Logger::debug("week budget: order checked, status {}", (int)res.status);
    switch (res.status) {
        case week_budget_logic::OrderStatus::OutOfRange:
            aurore::Logger::warning("week budget: order out of range ({} min)", in.minutes);
            out.reason = SyncReason_OutOfRange;
            return out;
        case week_budget_logic::OrderStatus::NoWeek:
        case week_budget_logic::OrderStatus::Newer:
            aurore::Logger::warning("week budget: order refused, no usable rules.json");
            out.reason = SyncReason_NoRules;
            return out;
        case week_budget_logic::OrderStatus::Same: aurore::Logger::debug("week budget: order already in place"); break;
        case week_budget_logic::OrderStatus::Changed: {
            if (out.rc = core_change_allowed(); R_FAILED(out.rc)) {
                aurore::Logger::info("week budget: order refused at the console (0x{:08X})", (unsigned)out.rc);
                out.reason = SyncReason_NotConfirmed;
                return out;
            }
            std::string error;
            if (!rules_store::save(res.rules, &error)) {
                aurore::Logger::warning("week budget: rules.json not written: {}", error);
                out.reason = SyncReason_Busy;
                return out;
            }
            out.changed = true;
            aurore::Logger::info("week budget: rules.json updated by the agent's order ({} min)", in.minutes);
            break;
        }
    }
    out.applied = true;
    out.reason = SyncReason_None;
    return out;
}

}   // namespace week_budget_flow

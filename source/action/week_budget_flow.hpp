// week_budget_flow — the weekly play budget as the screens use it: what
// rules.json and the console hold (the week the parent set, the week the
// budget holds), what was played this week, and the writes that follow a
// change of budget or of the week. The rule itself is
// action/week_budget_logic; the agent applies it every minute (boreale-link,
// sync_week), this only writes what cannot wait for it: the limits when the
// parent changes the budget or the week, so that a ceiling is never missing
// for a minute.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <string>

#include "action/week_budget_logic.hpp"
#include "sync/sync_apply.h"
#include "sync/sync_exec.h"
#include "util/pctl_ops_c.hpp"
#include "util/rules_file.hpp"

namespace week_budget_flow
{

struct Status
{
    uint16_t budget_min = 0;            // 0: no budget (or rules.json is off)
    bool rules_on = false;              // rules.json holds an active week the parent set
    uint16_t nominal[7] = {};           // the week the parent set, Sunday first, 1440 = none
    bool played_ok = false;             // the week's play was read
    int first_day = 1;                  // the budget's week begins on this weekday (0 Sunday)
    week_budget_logic::Plan plan;       // what the budget holds now (plan.active false without a budget)
};

// The state for the console's `pt` and the play data last read. The nominal
// week is rules.json's while it is on, else the console's.
Status status(const PtState& pt);

// True while a budget applies: the week editor then shows and saves the
// nominal week, not the one the budget lowered.
bool active();

// Sets the budget (0 switches it off): rules.json first, then the limits the
// rule asks for now (the nominal week back when it is off), through the
// write gate (PIN and unlock as any limit change). `done` runs after.
void set_budget(const PtState& pt, uint16_t minutes, std::function<void()> done);

// `pt` with the week the parent set as its limits: rules.json's while a budget
// applies (the console then holds a lowered one), else the console's, with the
// day a pause holds down back at its own limit. What a picker starts from.
PtState as_set(const PtState& pt);

// `pt` without what a pause takes off a day until it is over, a budget's ceiling
// kept: what extra time adds to, and what comes back the next day.
PtState before_pause(const PtState& pt);

// An order that gives extra time (sync_exec's parent_today): while a pause
// holds today (`weekday`) down at `console`, the limit to count from.
bool parent_today(int weekday, uint16_t console, uint16_t& limit);

// The week rules.json starts from when a rule is turned on (minutes, 1440 =
// none): the console's, without what stands in for it for now (the console
// lock's zeros, today's extra time, a day the rules lowered and have not put back).
std::array<uint16_t, 7> parent_week(const PtState& pt);

// The week to keep and put back one day (a backup, a scheduled profile), in the
// console's minutes: parent_week, without the extra time planned for a day either.
std::array<uint16_t, 7> lasting_week(const PtState& pt);

// The parent gives the weekdays of `set` (bit 0 = Sunday, week_budget_logic::EVERY_DAY)
// the limits `days`, whose other days are the week as it was shown.
//   held(): what the console is then to hold, for the question asked first (the
//     same days, or lower ones while a budget applies).
//   write_days(): writes it, in pt_flow::confirm_write's answer. While rules.json's
//     rules are on (a budget, or the pauses) it takes the days too: the agent
//     lowers any limit above that week again within a minute. Without them it is
//     pt_flow::write_days.
std::array<uint16_t, 7> held(const PtState& pt, const uint16_t days[7], uint8_t set);
//     Extra time recorded for one of these days ends with it when it is the
//     limit given (pt_logic::same_as_given).
//   write_for_now(): the same for limits given for one day only (extra time
//     planned, or put back), whose records the caller keeps.
//   undo_days(): the same for the limits an undo puts back: the extra time of
//     today they may hold is for today again, not for the week.
//   What was decided for today alone (extra time, no more play) stays when a
//   budget or another day's limit changes the week (pt_logic::keep_today).
Result write_days(const uint16_t days[7], uint8_t set, const std::string& source, const std::string& detail = "");
Result write_for_now(const uint16_t days[7], uint8_t set, const std::string& source);
Result undo_days(const uint16_t days[7], uint8_t set);
// The limits removed (pt_flow::clear_days), from that week too; a budget keeps
// the ceiling it puts on the days.
Result clear_days(const std::string& source);
// The same for the limits an order from Home Assistant gives while PlayGuard is
// open, around sync_exec's write (SyncExecCtx::take_days and days_done):
//   take_order_days(): rules.json takes the days of `set` and `days` is lowered
//     to what the rules leave; false when it could not be saved (order refused);
//   order_days_done(): after the write; the old week back when it failed.
struct OrderDays
{
    rules_file::Rules was, now;
    std::array<uint16_t, 7> held{};
    std::array<uint16_t, 7> given{};   // the days as the order gives them
    uint8_t set = 0;
    bool taken = false;   // rules.json took them
};
bool take_order_days(OrderDays& o, uint16_t days[7], uint8_t set);
void order_days_done(const OrderDays& o, bool written);
// What the budget leaves this week, to say under a question whose days it
// lowers; "" without one.
std::string note(const PtState& pt);

// The week editor saved `nominal` (Sunday first, minutes, PT_DAY_NOLIMIT for
// none) while a budget applies: rules.json takes it as the nominal week and
// the console the limits the budget holds for it.
void save_week(const PtState& pt, const uint16_t nominal[7], std::function<void()> done);

// The calendar's week is about to begin on `day` (Preferences): a budget's
// follows it. That gives back what was played since its old first day, so the
// PIN is asked first; false when the week stays as it is (it said why).
bool move_week(int day);

// An order from Home Assistant (`week_budget`) taken while PlayGuard is open,
// as the agent takes it when it is not (boreale-link, exec_week_budget):
// rules.json's `week_budget_min` and nothing else. No console write here: the
// agent lowers the limits at its next reading (every minute), as it does for
// the pauses, so no unlock and no history. The answer is the order's outcome.
SyncOutcome take_order(const SyncIntent& in, bool remote_timer_writes);

}   // namespace week_budget_flow

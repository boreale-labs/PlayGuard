// notice_rules — what PlayGuard says of its entries in the notification bell
// (boreale-kit's action/notices has the bell, action/notice_logic its rules):
// one table with their order, the tab where each is dealt with, the
// preference that shows it, its group (the parental controls, or the console
// PlayGuard runs on) and whether the parent may ignore it; then when each
// reminder is due, over what action/notice_sources read, passed in.
// Plain C++ so the host tests can run it (tests/notice_rules).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "action/notice_logic.hpp"
#include "util/pctl_ops_c.hpp"

namespace notice_rules
{

// The preferences of Preferences › Notifications a rule names (Rule::kind).
inline constexpr const char* KIND_SYSTEM    = "system";      // the system's news
inline constexpr const char* KIND_SUMMARY   = "summary";     // the play summaries
inline constexpr const char* KIND_REMINDERS = "reminders";

// The tabs are named as in the catalogs ("protection", "console"): the sidebar
// shows the entries to do there on a badge, and the other Boréale homebrews
// open PlayGuard at it (--open=<tab>).
notice_logic::Rules table();

// "2026-10-08" from a backup's name ("20261008_142530.json"); "" otherwise.
std::string backup_date(const std::string& name);
// `day` ("YYYY-MM-DD") is `days` days before `today` or more (false when it
// is not a date).
bool days_ago(const std::string& day, int days, const std::string& today);

// The reminder to back up: no backup yet, or the newest (`backups` newest
// first, by name) 30 days old or more.
bool backup_due(const std::vector<std::string>& backups, const std::string& today);
// The console lock on for a week or more, since `since` ("" unknown).
bool console_lock_long(bool on, const std::string& since, const std::string& today);
// The SD card nearly full (under 500 MiB free), when its free space is known.
bool sd_space_low(bool known, uint64_t free_bytes);
// The week's summary, once every 7 days until read (`seen`: when it last
// was, "" never), and only for a week with some play time.
bool week_due(bool known, uint64_t total_s, const std::string& seen, const std::string& today);
// Which week's summary it is, for the bell (its `print`): the same for 7 days
// after it is due, whatever its figures become meanwhile, so one marked as
// read there comes back a week later and not the next day.
std::string week_print(const std::string& seen, const std::string& today);
// The days of the last 7 the time played passed that day's limit, while the
// console only warns at the limit (alarm only); 0 otherwise.
int over_limit_days(const PtState& pt, const PlayStats& stats);

// A reading kept for `period_ms` (the SD card's free space, which
// Today would otherwise ask for every 5 s): due again once that long has
// gone by since it was taken, or once forgotten (something was written).
// Times in milliseconds of a steady clock.
class Every
{
  public:
    explicit Every(int64_t period_ms) : period(period_ms) {}
    bool due(int64_t now_ms) const { return !taken_once || now_ms - at < 0 || now_ms - at >= period; }
    void taken(int64_t now_ms)
    {
        at = now_ms;
        taken_once = true;
    }
    void forget() { taken_once = false; }

  private:
    int64_t period;
    int64_t at = 0;
    bool    taken_once = false;
};

}   // namespace notice_rules

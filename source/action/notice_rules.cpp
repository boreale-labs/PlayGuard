// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/notice_rules.hpp"

#include "util/date.hpp"

namespace notice_rules
{

notice_logic::Rules table()
{
    using notice_logic::Group;
    // The parental controls' first: what leaves them open or not counting,
    // then what changed them, then reminders and news. Then the console's:
    // what stops games or PlayGuard, then releases and notes. A network clock
    // off is dealt with on a screen of the Play timer tab; Today says the
    // changes seen outside and the limits to put back.
    return notice_logic::Rules({
        { .id = "pin_missing", .tab = "protection" },
        { .id = "unlocked" },   // on no tab: the header's pill says it already
        { .id = "alarm_off", .tab = "play_timer", .ignorable = true },
        { .id = "not_counting", .tab = "play_timer" },
        { .id = "outside", .tab = "dashboard" },
        { .id = "clock", .tab = "play_timer" },
        { .id = "extra_restore", .tab = "dashboard" },
        { .id = "pin_weak", .tab = "protection", .ignorable = true },
        { .id = "pin_lock_off", .tab = "protection", .ignorable = true },
        { .id = "new_account", .tab = "activity" },
        { .id = "pairing", .tab = "protection" },
        { .id = "over_limit", .tab = "play_timer", .kind = KIND_SUMMARY },
        { .id = "week", .tab = "activity", .kind = KIND_SUMMARY },
        { .id = "clock_off", .tab = "play_timer" },
        { .id = "console_lock_long", .tab = "protection", .kind = KIND_REMINDERS },
        { .id = "backup", .tab = "backups", .kind = KIND_REMINDERS },
        { .id = "server_backup", .tab = "connections", .ignorable = true },
        { .id = "maintenance.", .tab = "connections" },
        { .id = "companion.", .tab = "connections", .ignorable = true },
        { .id = "companion_moved.", .tab = "connections", .ignorable = true },
        { .id = "messages.", .tab = "connections" },
        { .id = "messages_again.", .tab = "connections" },
        { .id = "update", .tab = "about" },
        { .id = "installed", .tab = "about" },
        { .id = "crash", .tab = "about" },
        { .id = "upload", .tab = "about" },

        { .id = "hbmenu_route", .tab = "protection", .group = Group::Console },
        { .id = "games", .tab = "console", .group = Group::Console },
        { .id = "patches", .tab = "console", .group = Group::Console },
        { .id = "sd_space", .tab = "console", .group = Group::Console, .ignorable = true },
        { .id = "sd_", .tab = "console", .group = Group::Console },
        { .id = "data_", .tab = "console", .group = Group::Console },
        { .id = "went_back", .tab = "console", .group = Group::Console },
        { .id = "hbmenu_lifted", .tab = "protection", .group = Group::Console },
        { .id = "hbmenu_removed", .tab = "protection", .group = Group::Console },
        { .id = "forwarder_gone", .tab = "protection", .group = Group::Console },
        { .id = "gate_refusals", .tab = "protection", .group = Group::Console },
        { .id = "gate_paused", .tab = "protection", .group = Group::Console },
        { .id = "gate_remake", .tab = "protection", .group = Group::Console },
        { .id = "forwarder_loader", .tab = "protection", .group = Group::Console },
        { .id = "gate_climb", .tab = "protection", .group = Group::Console },
        { .id = "compat", .tab = "console", .group = Group::Console },
        { .id = "sys_firmware", .tab = "console", .kind = KIND_SYSTEM, .group = Group::Console },
        { .id = "sys_atmosphere", .tab = "console", .kind = KIND_SYSTEM, .group = Group::Console },
        { .id = "sys_hekate", .tab = "console", .kind = KIND_SYSTEM, .group = Group::Console },
        { .id = "ha_integration", .tab = "connections", .group = Group::Console },
        { .id = "agent_gone", .tab = "connections", .group = Group::Console },
        { .id = "component_", .tab = "connections", .group = Group::Console },
        { .id = "serial", .tab = "console", .group = Group::Console },
        { .id = "other_system", .tab = "console", .kind = KIND_REMINDERS, .group = Group::Console },
    });
}

std::string backup_date(const std::string& name)
{
    if (name.size() < 8) return "";
    for (int i = 0; i < 8; i++)
        if (name[i] < '0' || name[i] > '9') return "";
    return name.substr(0, 4) + "-" + name.substr(4, 2) + "-" + name.substr(6, 2);
}

bool days_ago(const std::string& day, int days, const std::string& today)
{
    const std::string then = date::add_days(day, days);
    return !then.empty() && then <= today;
}

bool backup_due(const std::vector<std::string>& backups, const std::string& today)
{
    if (backups.empty()) return true;
    const std::string last = backup_date(backups.front());
    return !last.empty() && days_ago(last, 30, today);
}

bool console_lock_long(bool on, const std::string& since, const std::string& today)
{
    return on && !since.empty() && days_ago(since, 7, today);
}

bool sd_space_low(bool known, uint64_t free_bytes)
{
    return known && free_bytes < (500ULL << 20);
}

bool week_due(bool known, uint64_t total_s, const std::string& seen, const std::string& today)
{
    return known && total_s > 0 && (seen.empty() || days_ago(seen, 7, today));
}

std::string week_print(const std::string& seen, const std::string& today)
{
    int64_t day = 0;
    int     gone = 0;
    if (!seen.empty() && date::days_between(seen, today, &gone)) return seen + "+" + std::to_string(gone / 7);
    return date::day_number(today, &day) ? "week " + std::to_string(day / 7) : "";   // never read yet
}

int over_limit_days(const PtState& pt, const PlayStats& stats)
{
    int over = 0;
    if (!pt.valid || !pt.alarm_only) return 0;
    for (int k = 0; k < 7; k++) {
        const uint16_t limit = pt.day_min[stats.day_wday[k] % 7];
        if (limit == PT_DAY_NOLIMIT) continue;
        uint64_t played = 0;
        for (uint32_t g = 0; g < stats.count; g++) played += stats.games[g].day_s[k];
        if (played > (uint64_t)limit * 60) over++;
    }
    return over;
}

}   // namespace notice_rules

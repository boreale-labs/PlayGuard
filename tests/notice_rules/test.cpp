// Host tests for source/action/notice_rules.cpp: the tab, group and kind of
// each entry of the notification bell, their order, which the parent may
// ignore; when the backup, console lock, SD card and week reminders are due,
// and the days over the limit. (The bell itself is boreale-kit's and tested
// there.)
#include "check.h"
#include <cstring>

#include "action/notice_logic.hpp"
#include "action/notice_rules.hpp"

using namespace notice_rules;
using notice_logic::Group;
using notice_logic::Level;

static void test_groups()
{
    // The console's entries: the firmware, the games, the SD card, PlayGuard's
    // files (the prefixes too); anything else is about the parental controls.
    const notice_logic::Rules rules = table();
    for (const char* id : { "games", "patches", "sd_space", "sd_config", "data_history", "compat", "sys_firmware", "serial",
                            "other_system", "went_back", "forwarder_loader", "gate_refusals", "component_agent", "agent_gone" })
        CHECK(rules.group_of(id) == Group::Console);
    for (const char* id : { "pin_missing", "unlocked", "clock", "pin_weak", "week", "upload", "update", "crash", "new" })
        CHECK(rules.group_of(id) == Group::Main);
}

static void test_tabs()
{
    // Each entry where it is fixed: the console's on the Console tab, the
    // network clock and the alarm on the Play timer, the PIN's, the
    // forwarders' and the homebrew menu's on Security, the Home Assistant
    // integration's and the components' on Boréale.
    // Unlocked on none: the header's pill and the bell say it already.
    const notice_logic::Rules rules = table();
    for (const char* id : { "games", "sd_space", "sd_history", "data_history", "sys_hekate" }) CHECK(rules.tab_of(id) == "console");
    for (const char* id : { "pin_missing", "pin_weak", "pin_lock_off", "hbmenu_route", "forwarder_gone", "gate_remake", "gate_paused",
                            "forwarder_loader", "console_lock_long" })
        CHECK(rules.tab_of(id) == "protection");
    for (const char* id : { "ha_integration", "agent_gone", "component_rescue", "maintenance.a1", "messages.a1" }) CHECK(rules.tab_of(id) == "connections");
    CHECK(rules.tab_of("unlocked") == "" && rules.tab_of("new") == "");
    for (const char* id : { "alarm_off", "not_counting", "clock", "clock_off", "over_limit" })
        CHECK(rules.tab_of(id) == "play_timer");
    CHECK(rules.tab_of("outside") == "dashboard" && rules.tab_of("extra_restore") == "dashboard");
    CHECK(rules.tab_of("week") == "activity" && rules.tab_of("backup") == "backups" && rules.tab_of("update") == "about");
}

static void test_kinds_and_ignored()
{
    const notice_logic::Rules rules = table();
    for (const char* id : { "sys_firmware", "sys_atmosphere", "sys_hekate" }) CHECK(rules.kind_of(id) == KIND_SYSTEM);
    for (const char* id : { "week", "over_limit" }) CHECK(rules.kind_of(id) == KIND_SUMMARY);
    for (const char* id : { "backup", "other_system", "console_lock_long" }) CHECK(rules.kind_of(id) == KIND_REMINDERS);
    // Everything else always shows.
    for (const char* id : { "pin_missing", "unlocked", "sd_space", "crash", "system", "weekly" }) CHECK(rules.kind_of(id).empty());

    // What leaves the console open or broken never is ignored.
    for (const char* id : { "pin_weak", "pin_lock_off", "alarm_off", "sd_space" }) CHECK(rules.ignorable(id));
    for (const char* id : { "pin_missing", "unlocked", "outside", "not_counting", "clock", "extra_restore", "data_history",
                            "sd_config", "sd_history", "games", "patches", "week", "pin", "pin_weak_" })
        CHECK(!rules.ignorable(id));
}

static void test_order()
{
    // The table's, whatever sets them first: the parental controls' to do,
    // their information, then the console's in the same way.
    std::vector<std::string> read, acked;
    notice_logic::Saved      saved{ read, acked, true, []() { return std::string("2026-10-17"); } };
    notice_logic::Store      store(table());
    for (const char* id : { "sys_firmware", "week", "new_account" }) store.set(saved, id, Level::Info, id, "");
    for (const char* id : { "sd_config", "sd_space", "games", "pin_weak", "clock", "outside" }) store.set(saved, id, Level::Action, id, "");
    std::string order;
    for (const auto& item : store.visible()) order += item.id + " ";
    CHECK(order == "outside clock pin_weak new_account week games sd_space sd_config sys_firmware ");
    CHECK(store.tab_count("console") == 3 && store.tab_count("protection") == 1 && store.tab_count("activity") == 0);
}

static void test_week_print()
{
    // The same summary for 7 days after it is due, another one after that.
    CHECK(week_print("2026-10-10", "2026-10-17") == week_print("2026-10-10", "2026-10-23"));
    CHECK(week_print("2026-10-10", "2026-10-24") != week_print("2026-10-10", "2026-10-23"));
    CHECK(week_print("2026-10-10", "2026-10-17") != week_print("2026-10-17", "2026-10-24"));
    // Never read: a week of the calendar.
    CHECK(!week_print("", "2026-10-17").empty() && week_print("", "2026-10-17") != week_print("", "2026-10-24"));
    CHECK(week_print("", "junk").empty());
}

static void test_dates()
{
    CHECK(backup_date("20261008_142530.json") == "2026-10-08");
    CHECK(backup_date("20261008") == "2026-10-08");
    CHECK(backup_date("2026100") == "" && backup_date("2026-10-08.json") == "" && backup_date("") == "");

    CHECK(days_ago("2026-10-01", 7, "2026-10-08") && days_ago("2026-10-01", 7, "2026-10-09"));
    CHECK(!days_ago("2026-10-01", 7, "2026-10-07"));
    CHECK(days_ago("2026-09-30", 30, "2026-10-30") && !days_ago("2026-09-30", 30, "2026-10-29"));
    CHECK(!days_ago("", 7, "2026-10-08") && !days_ago("junk", 7, "2026-10-08"));

    // No backup at all: due. The newest 30 days old: due; younger, or a
    // name that is no date: not.
    const std::string today = "2026-10-17";
    CHECK(backup_due({}, today));
    CHECK(backup_due({ "20260917_120000.json", "20260101_000000.json" }, today));
    CHECK(!backup_due({ "20260918_120000.json", "20260101_000000.json" }, today));
    CHECK(!backup_due({ "manual.json" }, today));

    CHECK(console_lock_long(true, "2026-10-10", today) && !console_lock_long(true, "2026-10-11", today));
    CHECK(!console_lock_long(false, "2026-01-01", today) && !console_lock_long(true, "", today));

    // The week: some play time, never read or read 7 days ago or more.
    CHECK(week_due(true, 60, "", today) && week_due(true, 60, "2026-10-10", today));
    CHECK(!week_due(true, 60, "2026-10-11", today));
    CHECK(!week_due(true, 0, "", today) && !week_due(false, 60, "", today));
}

static void test_sd_space()
{
    CHECK(sd_space_low(true, 0) && sd_space_low(true, (500ULL << 20) - 1));
    CHECK(!sd_space_low(true, 500ULL << 20) && !sd_space_low(false, 0));
}

static void test_over_limit()
{
    static PlayStats stats;
    std::memset(&stats, 0, sizeof(stats));
    PtState pt;
    std::memset(&pt, 0, sizeof(pt));
    pt.valid = true;
    pt.alarm_only = true;
    for (int d = 0; d < 7; d++) pt.day_min[d] = 60;
    pt.day_min[0] = PT_DAY_NOLIMIT;   // Sunday: no limit
    // Today is a Sunday: day k is (7 - k) % 7.
    for (int k = 0; k < 7; k++) stats.day_wday[k] = (uint8_t)((7 - k) % 7);
    stats.count = 2;
    // Two games, played 40 min each on day 1 (Saturday): 80 min over 60.
    stats.games[0].day_s[1] = 40 * 60;
    stats.games[1].day_s[1] = 40 * 60;
    // Exactly the limit on day 2: not over.
    stats.games[0].day_s[2] = 60 * 60;
    // Way over on Sunday (day 0): no limit that day.
    stats.games[0].day_s[0] = 10 * 3600;
    CHECK(over_limit_days(pt, stats) == 1);
    stats.games[1].day_s[3] = 60 * 60 + 1;
    CHECK(over_limit_days(pt, stats) == 2);
    // The console suspends the game at the limit, or the limits are unread: none.
    pt.alarm_only = false;
    CHECK(over_limit_days(pt, stats) == 0);
    pt.alarm_only = true;
    pt.valid = false;
    CHECK(over_limit_days(pt, stats) == 0);
}

static void test_every()
{
    Every e(60000);
    CHECK(e.due(0));                 // never taken: due at once
    e.taken(1000);
    CHECK(!e.due(1000));
    CHECK(!e.due(6000));             // Today's next refresh: kept
    CHECK(!e.due(60999));
    CHECK(e.due(61000));             // a minute later: due
    e.taken(61000);
    CHECK(!e.due(65000));
    e.forget();                      // a backup written: due at once
    CHECK(e.due(65000));
    e.taken(65000);
    CHECK(e.due(64000));             // a clock that went back: not trusted, due
}

int main()
{
    test_groups();
    test_tabs();
    test_kinds_and_ignored();
    test_order();
    test_week_print();
    test_dates();
    test_sd_space();
    test_over_limit();
    test_every();
    return CHECK_DONE("notice_rules tests passed");
}

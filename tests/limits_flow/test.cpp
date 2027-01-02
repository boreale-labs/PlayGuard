// Host tests for the play-time limits from one action to the next
// (source/action/week_budget_flow.cpp, pt_flow_extra.cpp, pt_flow_restore.cpp),
// with the agent's rules (boreale-link, sync_rules) run on the same files
// between them: what is given for one day only (extra time, a planned bonus, a
// pause, the console lock) never becomes the week the parent set, and never
// takes back a limit the parent gives meanwhile. The console, the screens and
// the date are the suite's (stub/).
#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"

#include <algorithm>
#include <array>
#include <cstring>

#include "action/breaks_flow.hpp"
#include "action/console_lock.hpp"
#include "action/history_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_flow_internal.hpp"
#include "action/week_budget_flow.hpp"
#include "app.hpp"
#include "sync/sync_rules.h"
#include "ui/play_ui.hpp"
#include "util/group_store.hpp"
#include "util/paths.hpp"
#include "util/rules_store.hpp"
#include "util/sync_files.hpp"

using Week = std::array<uint16_t, 7>;

namespace ui
{
std::string date;
int weekday = 0;
std::deque<int> answers;
std::vector<std::string> said;
}   // namespace ui

// ---- the console and the app around the flows ----

static PtState s_console;
static config::Config s_config;
static bool s_pin = true;   // the PIN, when a change asks for it

config::Config& config::get() { return s_config; }
static bool s_switch2 = false;
bool app::read_only() { return false; }
bool app::switch2() { return s_switch2; }
bool console_lock::active() { return s_config.console_lock; }
pin_lock::Tightening::Tightening() {}
pin_lock::Tightening::~Tightening() {}
// The child's time request (action/sync_flow): what was given on the console.
static std::vector<uint16_t> s_time_given;
namespace sync_flow
{
void time_given(uint16_t minutes) { s_time_given.push_back(minutes); }
}
std::shared_ptr<const PlayStats> play_data::latest(const Key&) { return nullptr; }
static std::vector<std::string> s_history;   // the kinds of what was recorded
void history_flow::record_event(const char* kind, const std::string&, const std::string&, const std::string&) { s_history.emplace_back(kind); }
extern "C" Result core_change_allowed(void) { return s_pin ? 0 : NXM_RC_NOT_CONFIRMED; }
extern "C" void pctl_play_timer_query(PtState* out) { *out = s_console; }

// boreale-link's own (sync_exec.c, whose suite is tests/sync_exec): the rest of
// that file needs the whole parental-control service.
extern "C" void sync_exec_parent_week(const PtState* pt, const SyncRecords* r, uint16_t out[7])
{
    std::memcpy(out, r->console_lock && r->console_lock_prev_ok ? r->console_lock_prev : pt->day_min, 7 * sizeof(out[0]));
    const int wd = r->extra_weekday;
    if (wd >= 0 && wd < 7 && out[wd] == r->extra_value) out[wd] = r->extra_base;
}
extern "C" void sync_outcome_init(SyncOutcome* out) { *out = {}; }

SyncRecords sync_files::records_from(const config::Config& c)
{
    SyncRecords r{};
    r.extra_weekday = (int8_t)c.extra_weekday;
    r.extra_base = (uint16_t)c.extra_base;
    r.extra_value = (uint16_t)c.extra_value;
    r.console_lock = c.console_lock;
    r.console_lock_prev_ok = c.console_lock_prev.size() == 7;
    for (size_t d = 0; r.console_lock_prev_ok && d < 7; d++) r.console_lock_prev[d] = (uint16_t)c.console_lock_prev[d];
    return r;
}

namespace pt_flow
{
void confirm_write(const std::string&, const std::string&, std::function<void(bool)> write, const uint16_t*, bool, const std::string&)
{
    write(false);
}
void finish_write(Result rc, bool, const std::string&, const std::string&, std::function<void()>) { CHECK(rc == core_change_allowed()); }
Result write_days(const uint16_t days[7], const std::string&, const std::string&)
{
    if (const Result rc = core_change_allowed()) return rc;
    std::copy(days, days + 7, s_console.day_min);
    return 0;
}
Result clear_days(const std::string&)
{
    if (const Result rc = core_change_allowed()) return rc;
    std::fill(s_console.day_min, s_console.day_min + 7, PT_DAY_NOLIMIT);
    return 0;
}
Result own_unlock(const PtState&, bool* unlocked)
{
    *unlocked = false;
    return 0;
}
Result own_relock(bool) { return 0; }
}   // namespace pt_flow

// ---- the agent, once ----

static SyncBreaksState s_breaks;

// `spent_min` played today, `at_min` on the clock.
static void agent(uint32_t spent_min = 0, uint64_t at_min = 1)
{
    SyncRules rules;
    const std::string text = fs::read(rules_store::file());
    sync_rules_parse(&rules, text.data(), text.size());
    SyncRulesState state;
    const std::string kept = fs::exists(rules_store::state_file()) ? fs::read(rules_store::state_file()) : "";
    sync_rules_state_parse(&state, kept.data(), kept.size());
    SyncRulesInput in{};
    in.weekday = ui::weekday;
    in.date = ui::date.c_str();
    in.spent_ok = true;
    in.spent_s = spent_min * 60;
    in.console = s_console.day_min;
    in.breaks_ok = true;
    in.at_s = 1700000000 + at_min * 60;
    if (s_config.extra_weekday == ui::weekday && s_config.extra_date == ui::date && s_config.extra_value > s_config.extra_base)
        in.extra_min = (uint16_t)(s_config.extra_value - s_config.extra_base);
    uint16_t effective[7];
    sync_rules_effective(&rules, &in, &s_breaks, effective);
    SyncRulesPlan plan;
    sync_rules_plan(&rules, &state, s_console.day_min, true, effective, &plan);
    if (!plan.write) return;
    for (int d = 0; d < 7; d++)
        if (plan.mask & (1u << d)) s_console.day_min[d] = plan.days[d];
    sync_rules_wrote(&state, &rules, &plan);
    char out[256];
    const size_t n = sync_rules_state_write(&state, out, sizeof(out));
    REQUIRE(n > 0);
    fs::write(rules_store::state_file(), std::string(out, n));
}

// ---- one scenario's start: a Monday, an hour every day ----

struct Home
{
    TempDir dir;
    explicit Home(const char* name) : dir(name, TempDir::Enter)
    {
        s_config = {};
        s_pin = true;
        s_console = {};
        s_console.fw_supported = s_console.valid = true;
        s_console.enabled_valid = s_console.restricted_valid = s_console.temporary_unlocked_valid = s_console.remaining_valid = true;
        std::fill(s_console.day_min, s_console.day_min + 7, (uint16_t)60);
        sync_breaks_reset(&s_breaks);
        ui::answers.clear();
        day("2026-12-21", 1);
    }
    static void day(const char* date, int weekday)
    {
        ui::date = date;
        ui::weekday = weekday;
    }
};

static void rules(uint16_t budget, uint16_t interval)
{
    rules_file::Rules r;
    r.valid = true;
    std::copy(s_console.day_min, s_console.day_min + 7, r.nominal);
    r.week_budget_min = budget;
    r.week_first_day = 1;
    r.breaks_interval_min = interval;
    r.breaks_pause_min = interval ? 5 : 0;
    CHECK(rules_store::save(r));
}

static Week all(uint16_t m)
{
    Week w;
    w.fill(m);
    return w;
}

static Week console() { return std::to_array(s_console.day_min); }

// 15 minutes more on Wednesday, from Monday: "another day", then that day, then the amount.
static void plan_wednesday()
{
    ui::answers = { (int)s_config.extra_amounts.size(), 1, 0 };
    pt_flow::add_extra_time(s_console, nullptr);
    CHECK(ui::answers.empty());
}

static void test_planned_bonus_under_rules()
{
    for (const bool budget : { true, false }) {
        Home home("limits_bonus");
        rules(budget ? 5000 : 0, budget ? 0 : 30);
        plan_wednesday();
        CHECK(s_config.bonus_weekday == 3 && s_config.bonus_base == 60 && s_config.bonus_value == 75);
        CHECK(s_console.day_min[3] == 75);
        // The agent, a minute later: the bonus holds.
        agent();
        CHECK(s_console.day_min[3] == 75);
        // Its day over, the usual limit is back, in the rules' week too.
        Home::day("2026-12-24", 4);
        pt_flow::offer_extra_time_restore(nullptr);
        agent();
        CHECK(s_config.bonus_weekday == -1 && s_console.day_min[3] == 60 && rules_store::load().nominal[3] == 60);
        CHECK(!budget || console() == all(60));
    }
}

static void test_bonus_cancelled()
{
    Home home("limits_bonus_cancel");
    rules(5000, 0);
    plan_wednesday();
    agent();
    ui::answers = { (int)s_config.extra_amounts.size() };   // the same row, now the bonus planned
    pt_flow::add_extra_time(s_console, nullptr);
    CHECK(s_config.bonus_weekday == -1 && rules_store::load().nominal[3] == 60 && console() == all(60));
}

static void test_limit_given_ends_the_extra_time()
{
    // Tonight 15 minutes more; then every day at 75: tomorrow too.
    Home home("limits_given");
    s_time_given.clear();
    pt_flow::add_extra_minutes(s_console, 15, nullptr);
    CHECK(s_console.day_min[1] == 75 && s_config.extra_weekday == 1);
    CHECK(s_time_given == std::vector<uint16_t>{ 15 });   // a child's waiting request is answered
    CHECK(week_budget_flow::write_days(all(75).data(), week_budget_logic::EVERY_DAY, "uniform") == 0);
    Home::day("2026-12-22", 2);
    pt_flow::offer_extra_time_restore(nullptr);
    CHECK(console() == all(75) && s_config.extra_weekday == -1);

    // The same for a bonus.
    Home::day("2026-12-21", 1);
    CHECK(week_budget_flow::write_days(all(60).data(), week_budget_logic::EVERY_DAY, "uniform") == 0);
    plan_wednesday();
    CHECK(week_budget_flow::write_days(all(75).data(), week_budget_logic::EVERY_DAY, "profile") == 0);
    Home::day("2026-12-24", 4);
    pt_flow::offer_extra_time_restore(nullptr);
    CHECK(console() == all(75));

    // Another limit, then the change undone: the extra time still goes back.
    Home::day("2026-12-21", 1);
    CHECK(week_budget_flow::write_days(all(60).data(), week_budget_logic::EVERY_DAY, "uniform") == 0);
    pt_flow::add_extra_minutes(s_console, 15, nullptr);
    const Week tonight = console();
    CHECK(week_budget_flow::write_days(all(30).data(), week_budget_logic::EVERY_DAY, "profile") == 0);
    CHECK(week_budget_flow::undo_days(tonight.data(), week_budget_logic::EVERY_DAY) == 0);
    Home::day("2026-12-22", 2);
    pt_flow::offer_extra_time_restore(nullptr);
    CHECK(console()[1] == 60);
}

// What was decided for today alone outlives a change of the week.
static void test_today_outlives_the_week()
{
    for (const uint16_t budget : { 0, 5000 }) {
        // No more play today, then a weekly limit set, changed, removed; another day's limit.
        Home home("limits_stop");
        if (budget) rules(budget, 0);
        pt_flow::stop_today(s_console, nullptr);
        REQUIRE(s_console.day_min[1] == 0 && s_config.extra_weekday == 1);
        week_budget_flow::set_budget(s_console, 4000, nullptr);
        CHECK(s_console.day_min[1] == 0);
        agent();
        CHECK(s_console.day_min[1] == 0);
        Week week = all(60);
        week[5] = 90;
        CHECK(week_budget_flow::write_days(week.data(), 1u << 5, "per_day") == 0);
        CHECK(s_console.day_min[1] == 0 && s_console.day_min[5] == 90);
        week[4] = 45;
        week_budget_flow::save_week(s_console, week.data(), nullptr);
        CHECK(s_console.day_min[1] == 0 && s_console.day_min[4] == 45);
        agent();
        CHECK(s_console.day_min[1] == 0);
        week_budget_flow::set_budget(s_console, 0, nullptr);
        CHECK(s_console.day_min[1] == 0);
        // Today's own limit is another matter: the parent gives it.
        Week given = console();
        given[1] = 30;
        CHECK(week_budget_flow::write_days(given.data(), 1u << 1, "per_day") == 0 && s_console.day_min[1] == 30);
        given[1] = 0;
        s_console.day_min[1] = 0;
        Home::day("2026-12-22", 2);
        pt_flow::offer_extra_time_restore(nullptr);
        agent();
        CHECK(s_console.day_min[1] == 60);
    }
    // Extra time stays as well when the weekly limit goes.
    Home home("limits_extra_week");
    rules(5000, 0);
    pt_flow::add_extra_minutes(s_console, 15, nullptr);
    REQUIRE(s_console.day_min[1] == 75);
    week_budget_flow::set_budget(s_console, 0, nullptr);
    CHECK(s_console.day_min[1] == 75);
    Home::day("2026-12-22", 2);
    pt_flow::offer_extra_time_restore(nullptr);
    CHECK(console() == all(60));
}

// A limit that was today's with the extra time, then undone: the extra time is for today again.
static void test_undo_gives_the_extra_time_back()
{
    for (const uint16_t budget : { 0, 5000 })
        for (const uint16_t minutes : { 75, 30 }) {
            Home home("limits_undo");
            if (budget) rules(budget, 0);
            pt_flow::add_extra_minutes(s_console, 15, nullptr);
            const Week tonight = console();
            CHECK(week_budget_flow::write_days(all(minutes).data(), week_budget_logic::EVERY_DAY, "uniform") == 0);
            CHECK(week_budget_flow::undo_days(tonight.data(), week_budget_logic::EVERY_DAY) == 0);
            CHECK(console() == tonight);
            Home::day("2026-12-22", 2);
            pt_flow::offer_extra_time_restore(nullptr);
            agent();
            CHECK(console() == all(60));
            if (budget) CHECK(rules_store::load().nominal[1] == 60);
        }
}

static void test_pause_is_not_the_limit()
{
    Home home("limits_pause");
    rules(0, 30);
    agent(10, 10);
    REQUIRE(s_console.day_min[1] < 60);
    // The week as the parent set it, for the editor, the profiles, a backup.
    CHECK(std::to_array(week_budget_flow::as_set(s_console).day_min) == all(60));
    CHECK(week_budget_flow::lasting_week(s_console) == all(60));
    // Another day changed: the pause keeps today's.
    const uint16_t today = s_console.day_min[1];
    Week week = all(60);
    week[5] = 90;
    CHECK(week_budget_flow::write_days(week.data(), 1u << 5, "per_day") == 0);
    CHECK(s_console.day_min[1] == today && s_console.day_min[5] == 90);
    // Extra time counts from the day's limit, and the block still ends.
    pt_flow::add_extra_minutes(s_console, 15, nullptr);
    CHECK(s_config.extra_base == 60 && s_config.extra_value == 75);
    agent(11, 11);
    CHECK(s_console.day_min[1] == today);
    // The pause taken, the rest of the day is there with the extra time.
    agent(today, 60);
    for (uint32_t at = 61; at < 70; at++) agent(today, at);
    agent(today + 1, 71);
    CHECK(s_console.day_min[1] > 60);
}

static void test_more_time_during_a_pause()
{
    Home home("limits_pause_twice");
    rules(0, 30);
    pt_flow::add_extra_minutes(s_console, 15, nullptr);
    REQUIRE(s_console.day_min[1] == 75);
    uint16_t limit = 0;
    CHECK(!week_budget_flow::parent_today(1, s_console.day_min[1], limit));   // nothing holds the day
    agent(10, 10);
    const uint16_t held = s_console.day_min[1];
    REQUIRE(held < 60);
    // An order from Home Assistant counts from the parent's limit with the
    // extra time of the day, not from the end of the block of play.
    CHECK(week_budget_flow::parent_today(1, held, limit) && limit == 75);
    CHECK(!week_budget_flow::parent_today(-1, held, limit));
    // So does a second one here: the first is not lost.
    pt_flow::add_extra_minutes(s_console, 15, nullptr);
    CHECK(s_config.extra_base == 60 && s_config.extra_value == 90);
}

static void test_week_kept()
{
    Home home("limits_kept");
    // The console lock: the week it stands in for.
    s_config.console_lock = true;
    s_config.console_lock_prev = std::vector<int>(7, 60);
    std::fill(s_console.day_min, s_console.day_min + 7, (uint16_t)0);
    CHECK(week_budget_flow::lasting_week(s_console) == all(60));
    // Extra time today, and a bonus on Wednesday.
    s_config = {};
    std::fill(s_console.day_min, s_console.day_min + 7, (uint16_t)60);
    pt_flow::add_extra_minutes(s_console, 30, nullptr);
    plan_wednesday();
    CHECK(s_console.day_min[1] == 90 && s_console.day_min[3] == 75);
    CHECK(week_budget_flow::lasting_week(s_console) == all(60));
    // Under a weekly limit as well; no limit stays no limit.
    rules_file::Rules r;
    r.valid = true;
    std::copy(s_console.day_min, s_console.day_min + 7, r.nominal);
    r.nominal[1] = 60;
    r.nominal[6] = 1440;
    r.week_budget_min = 100;
    CHECK(rules_store::save(r));
    Week week = all(60);
    week[6] = PT_DAY_NOLIMIT;
    CHECK(week_budget_flow::lasting_week(s_console) == week);
}

// Without the PIN, rules.json stays as the parent left it: the agent would
// carry out what it says within the minute.
static void test_rules_need_the_pin()
{
    const auto unchanged = [](uint16_t budget, uint16_t interval) {
        const rules_file::Rules r = rules_store::load();
        CHECK(r.active == (budget || interval) && r.week_budget_min == budget && r.breaks_interval_min == interval);
        CHECK(std::ranges::all_of(r.nominal, [](uint16_t m) { return m == 60; }));
        if (!budget) return;   // a pause lowers the day on its own
        const Week was = console();
        agent(90, 50);
        CHECK(console() == was);
    };
    const Week none = all(PT_DAY_NOLIMIT);
    {
        // The weekly limit removed, or raised where the console's days stay the same.
        Home home("limits_pin_budget");
        rules(100, 0);
        agent(90);
        CHECK(console() != all(60));
        s_pin = false;
        week_budget_flow::set_budget(s_console, 0, nullptr);
        unchanged(100, 0);
        week_budget_flow::set_budget(s_console, 110, nullptr);
        unchanged(100, 0);
        week_budget_flow::save_week(s_console, none.data(), nullptr);
        unchanged(100, 0);
        // An order confirmed on the console.
        SyncIntent in{};
        in.kind = SyncIntent_WeekBudget;
        in.minutes = 0;
        const SyncOutcome out = week_budget_flow::take_order(in, true);
        CHECK(!out.applied && out.reason == SyncReason_NotConfirmed);
        unchanged(100, 0);
        s_pin = true;
        week_budget_flow::set_budget(s_console, 0, nullptr);
        CHECK(console() == all(60));
    }
    {
        // The pauses turned off.
        Home home("limits_pin_breaks");
        rules(0, 30);
        s_pin = false;
        CHECK(breaks_flow::set({}, s_console) != breaks_flow::Result::Written);
        unchanged(0, 30);
        SyncIntent in{};
        in.kind = SyncIntent_BreakInterval;
        in.minutes = 0;
        const SyncOutcome out = breaks_flow::take_order(in, true);
        CHECK(!out.applied && out.reason == SyncReason_NotConfirmed);
        unchanged(0, 30);
        s_pin = true;
        CHECK(breaks_flow::set({}, s_console) == breaks_flow::Result::Written);
        CHECK(!breaks_flow::load().enabled);
    }
}

static uint16_t given(const char* date)
{
    const group_store::Loaded l = group_store::load();
    return sync_group_extra(&l.group, date);
}

// In a group, extra time goes to the group, counted once, and this console's
// limit of the day follows what is shared, less what the others used of it.
static void test_group_extra()
{
    Home home("limits_group_extra");
    rules(0, 0);
    group_store::Loaded l = group_store::load();
    sync_group_clear(&l.group);
    l.group.valid = true;
    std::snprintf(l.group.id, sizeof(l.group.id), "7f3a9c21");
    std::snprintf(l.group.members[0].id, sizeof(l.group.members[0].id), "c1d2e3f4");
    l.group.members[0].state = SyncMember_Linked;
    l.group.n_members = 1;
    CHECK(group_store::save(l));
    CHECK(group_store::shared());
    fs::write(group_store::common_file(), R"({"schema":1,"status":"ok","quota_min":60,"others_min":20})");
    s_console.day_min[1] = 40;   // the agent's: 60 shared, 20 used elsewhere
    s_history.clear();
    pt_flow::add_extra_minutes(s_console, 30, nullptr);
    CHECK(given("2026-12-21") == 30);
    CHECK(s_console.day_min[1] == 70);   // 60 + 30 - 20
    CHECK(s_config.extra_weekday == -1);   // not this console's own extra time
    CHECK(s_history == std::vector<std::string>{ "group" });
    // Above the parent's week: the rules' own, so it goes back another day.
    agent();
    Home::day("2026-12-28", 1);
    agent();
    CHECK(s_console.day_min[1] == 60 && rules_store::load().nominal[1] == 60);

    // A refused PIN gives nothing.
    s_pin = false;
    pt_flow::add_extra_minutes(s_console, 15, nullptr);
    CHECK(given("2026-12-28") == 0);

    // Stopped for today here: lifting it is this console's own business, the
    // group gets nothing.
    s_pin = true;
    pt_flow::stop_today(s_console, nullptr);
    CHECK(s_console.day_min[1] == 0);
    pt_flow::add_extra_minutes(s_console, 30, nullptr);
    CHECK(given("2026-12-28") == 0);
    CHECK(s_console.day_min[1] == 30);
    CHECK(s_config.extra_weekday == 1);
}

int main()
{
    test_rules_need_the_pin();
    paths::set_nand("emummc");
    test_planned_bonus_under_rules();
    test_bonus_cancelled();
    test_limit_given_ends_the_extra_time();
    test_today_outlives_the_week();
    test_undo_gives_the_extra_time_back();
    test_pause_is_not_the_limit();
    test_more_time_during_a_pause();
    test_week_kept();
    test_group_extra();
    return CHECK_DONE("limits_flow: all tests passed");
}

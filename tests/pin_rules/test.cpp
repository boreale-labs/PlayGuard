// Every action that changes the rules asks for the parent's PIN, and asks it
// first: nothing is saved nor written while the PIN screen is up (PlayGuard may
// be closed there, from the HOME menu), nor once it was left without the PIN.
//
// Two halves, and a rule is in one of them:
//   test_actions()  runs each action of source/action/ with the PIN refused,
//                   then entered, over the suite's console, with the real check
//                   (pin_lock.cpp, core/write_guard.c). The three looks, touch and
//                   the controller all end in these;
//   test_writers()  reads source/ for what writes a rule: a writer that is not in
//                   the list fails the suite, and one a screen holds has its PIN
//                   check just above it.
#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <filesystem>
#include <map>
#include <regex>
#include <sstream>
#include <sys/wait.h>
#include <unistd.h>

#include "action/time_up_screen.hpp"
#include "action/breaks_flow.hpp"
#include "action/console_lock.hpp"
#include "action/history_flow.hpp"
#include "action/pairing_state.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/profile_flow.hpp"
#include "action/pt_flow.hpp"
#include "action/schedule_flow.hpp"
#include "action/session_pause.hpp"
#include "action/sync_flow.hpp"
#include "action/week_budget_flow.hpp"
#include "action/week_edit.hpp"
#include "app.hpp"
#include "core/platform.h"
#include "core/write_guard.h"
#include "ui/play_ui.hpp"
#include "util/paths.hpp"
#include "util/profiles.hpp"
#include "util/rules_store.hpp"
#include "util/sync_files.hpp"

// ---- the console, the settings and the PIN screen ----

static PtState s_console;
static config::Config s_config;
static std::string s_saved;       // the settings on the SD card, the ones that hold a rule
static bool s_pin = false;        // the PIN screen: entered, or left with B
static int s_asked = 0;           // how many times it opened
static std::string s_start;       // state() before the action
static bool s_early = false;      // something was saved before the PIN

std::deque<int> ui::answers;
uint16_t ui::typed = 600;

// Left out: relock_pending and schedule_prev, records that change no limit.
static std::string rules_of(const config::Config& c)
{
    std::ostringstream o;
    o << c.pin_lock << c.pin_ask_again << c.pin_pauses << '|' << c.console_lock << c.console_lock_since << c.console_lock_prev.size() << '|'
      << c.extra_weekday << ' ' << c.extra_date << c.extra_base << ' ' << c.extra_value << '|' << c.bonus_weekday << ' ' << c.bonus_date
      << c.bonus_base << ' ' << c.bonus_value << '|' << c.schedule_file << c.schedule_from << c.schedule_to << c.schedule_applied;
    return o.str();
}

// All that holds a rule: the console's own, the settings and rules.json.
static std::string state()
{
    std::ostringstream o;
    for (const uint16_t d : s_console.day_min) o << d << ' ';
    for (const PtBedtime& b : s_console.bed) o << b.on << (int)b.hour << ':' << (int)b.minute << '-' << (int)b.end_hour << ' ';
    o << s_console.alarm_only << s_console.alarm_disabled << s_console.enabled << s_console.temporary_unlocked << '\n' << s_saved << '\n';
    if (fs::exists(rules_store::file())) o << fs::read(rules_store::file());
    return o.str();
}

bool ui::save_config_now()
{
    s_saved = rules_of(s_config);
    return true;
}
config::Config& config::get() { return s_config; }
bool app::read_only() { return false; }
bool app::switch2() { return false; }
std::shared_ptr<const PlayStats> play_data::latest(const Key&) { return nullptr; }
bool pairing_state::syncs(const PctlStatus&) { return false; }
void sync_flow::changed() {}
// The "time's up" screen (action/time_up_screen): no rule of its own to check.
void time_up_screen::before_write() {}
void time_up_screen::limits_written() {}
void time_up_screen::after_write(std::function<void()>) {}
void time_up_screen::settle(std::function<void()>) {}
void time_up_screen::forget() {}
void session_pause::pin_entered() {}
void session_pause::setting_changed() {}
namespace sync_flow
{
void time_given(uint16_t) {}
}
void history_flow::offer_undo(std::function<void()>) {}
std::vector<int> history_flow::days_values(const uint16_t days[7]) { return { days, days + 7 }; }
void history_flow::record_values(const char*, std::vector<int>, std::vector<int>, const std::string&, const std::string&, const std::string&) {}
void history_flow::record_event(const char*, const std::string&, const std::string&, const std::string&) {}
void history_flow::record_failure(const char*, Result, std::vector<int>, std::vector<int>, const std::string&, const std::string&) {}
SyncRecords sync_files::records_from(const config::Config&)
{
    SyncRecords r{};
    r.extra_weekday = -1;
    return r;
}

extern "C" {
bool platform_game_open(bool*) { return false; }
void platform_exit_to_home(void) {}
void sync_exec_parent_week(const PtState* pt, const SyncRecords*, uint16_t out[7]) { std::memcpy(out, pt->day_min, sizeof(pt->day_min)); }
void sync_exec_resume_timer(void) {}
void sync_outcome_init(SyncOutcome* out) { *out = {}; }
void pctl_play_timer_query(PtState* out) { *out = s_console; }
void pctl_status_fetch(PctlStatus* out)
{
    *out = {};
    out->pin_length_ok = out->temp_unlocked_ok = true;
    out->pin_length = 4;
    out->temp_unlocked = s_console.temporary_unlocked;
}
void pctl_pin_screen_watch(pctl_pin_screen_fn) {}
Result pctl_ask_pin(void)
{
    s_asked++;
    if (state() != s_start) s_early = true;
    return s_pin ? 0 : NXM_RC_CANCELLED;
}

// The console's own writes: the PIN each of them asks for in boreale-link
// (pctl_ops.c, whose suite is tests/pctl_session).
#define GUARD() if (const Result gate = core_change_allowed()) return gate
Result pctl_play_timer_set_days(const uint16_t days[7]) { GUARD(); std::copy(days, days + 7, s_console.day_min); return 0; }
Result pctl_play_timer_set_bedtime(const PtBedtime bed[7], int) { GUARD(); std::copy(bed, bed + 7, s_console.bed); return 0; }
Result pctl_play_timer_set_alarm_only(bool on) { GUARD(); s_console.alarm_only = on; return 0; }
Result pctl_play_timer_set_alarm_disabled(bool on) { GUARD(); s_console.alarm_disabled = on; return 0; }
Result pctl_play_timer_start(void) { GUARD(); s_console.enabled = true; return 0; }
Result pctl_play_timer_stop(void) { GUARD(); s_console.enabled = false; return 0; }
Result pctl_unlock_restriction_temporarily(void) { GUARD(); s_console.temporary_unlocked = true; return 0; }
Result pctl_relock(void) { s_console.temporary_unlocked = false; return 0; }
}

// ---- the actions ----

struct Action
{
    const char* name;
    void (*setup)();       // on top of an hour every day
    void (*run)();
};

static void rules(uint16_t budget, uint16_t interval)
{
    rules_file::Rules r;
    r.valid = r.active = true;
    std::fill(r.nominal, r.nominal + 7, (uint16_t)60);
    r.week_budget_min = budget;
    r.week_first_day = 1;
    r.breaks_interval_min = interval;
    r.breaks_pause_min = interval ? 5 : 0;
    CHECK(rules_store::save(r));
}
static void budget() { rules(300, 0); }
static void pauses() { rules(0, 30); }

static profiles::Profile holidays()
{
    profiles::Profile p;
    p.name = "Holidays";
    p.file = "holidays";
    p.days.fill(600);
    return p;
}
static void scheduled(bool applied)
{
    s_config.schedule_file = "holidays";
    s_config.schedule_name = "Holidays";
    s_config.schedule_from = "2026-12-20";
    s_config.schedule_to = "2026-12-27";
    s_config.schedule_applied = applied;
    s_config.schedule_prev = std::vector<int>(7, 600);
}
static void bonus()
{
    s_config.bonus_weekday = 3;
    s_config.bonus_date = "2026-12-23";
    s_config.bonus_base = 60;
    s_config.bonus_value = 75;
    s_console.day_min[3] = 75;
}
static void all_day(uint16_t m) { std::fill(s_console.day_min, s_console.day_min + 7, m); }

static void edit_week()
{
    WeekEdit& week = console_week();
    week.read(s_console);
    week.set(5, 600);
    week.save(nullptr);
}
static void order_days()
{
    // An order from Home Assistant confirmed on the console: sync_exec.c takes
    // the days, writes them, and says whether they were written.
    week_budget_flow::OrderDays o;
    uint16_t days[7];
    std::fill(days, days + 7, (uint16_t)600);
    if (!week_budget_flow::take_order_days(o, days, 0x7F)) return;
    week_budget_flow::order_days_done(o, R_SUCCEEDED(pctl_play_timer_set_days(days)));
}
static void order_budget()
{
    SyncIntent in{};
    in.kind = SyncIntent_WeekBudget;
    week_budget_flow::take_order(in, true);
}

static const Action ACTIONS[] = {
    { "the same limit every day", nullptr, [] { pt_flow::choose_uniform_limit(s_console, nullptr); } },
    { "the same limit under a weekly limit", budget, [] { pt_flow::choose_uniform_limit(s_console, nullptr); } },
    { "today's limit", nullptr, [] { pt_flow::choose_today_limit(s_console, nullptr); } },
    { "today's limit under the pauses", pauses, [] { pt_flow::choose_today_limit(s_console, nullptr); } },
    { "the week, day by day", nullptr, edit_week },
    { "the week under a weekly limit", budget, edit_week },
    { "the week under the pauses", pauses, edit_week },
    { "the limits removed", nullptr, [] { pt_flow::confirm_write("", "", [](bool) { week_budget_flow::clear_days("remove"); }); } },
    { "the limits removed under the pauses", pauses, [] { pt_flow::confirm_write("", "", [](bool) { week_budget_flow::clear_days("remove"); }); } },
    { "extra time today", nullptr, [] { pt_flow::add_extra_minutes(s_console, 30, nullptr); } },
    { "extra time another day", nullptr, [] { ui::answers = { (int)s_config.extra_amounts.size(), 1, 0 }; pt_flow::add_extra_time(s_console, nullptr); } },
    { "extra time another day under the pauses", pauses, [] { ui::answers = { (int)s_config.extra_amounts.size(), 1, 0 }; pt_flow::add_extra_time(s_console, nullptr); } },
    { "the extra time planned, cancelled", bonus, [] { pt_flow::add_extra_time(s_console, nullptr); } },
    { "no more play today", nullptr, [] { pt_flow::stop_today(s_console, nullptr); } },
    { "the bedtime", nullptr, [] { pt_flow::choose_bedtime(s_console, nullptr); } },
    { "the bedtime by day", nullptr, [] { pt_flow::choose_bedtime_days(s_console, nullptr); } },
    { "what happens when the time is up", [] { std::ranges::fill(s_console.block, (uint16_t)0x0101); }, [] { pt_flow::choose_time_up(s_console, nullptr); } },
    { "the alarm", nullptr, [] { pt_flow::set_alarm(false, "", nullptr); } },
    { "the countdown paused", [] { s_console.enabled = true; }, [] { pt_flow::set_countdown(false, nullptr); } },
    { "the countdown resumed", [] { s_console.enabled = false; }, [] { pt_flow::set_countdown(true, nullptr); } },
    { "the temporary unlock", nullptr, [] { pt_flow::unlock_temporarily(); } },
    { "the weekly limit removed", budget, [] { week_budget_flow::set_budget(s_console, 0, nullptr); } },
    { "the weekly limit set", nullptr, [] { week_budget_flow::set_budget(s_console, 600, nullptr); } },
    { "the first day of the weekly limit's week", budget, [] { week_budget_flow::move_week(3); } },
    { "the pauses turned off", pauses, [] { breaks_flow::set({}, s_console); } },
    { "all games blocked", nullptr, [] { console_lock::set(true, s_console, nullptr); } },
    { "all games allowed again", [] { s_config.console_lock = true; s_config.console_lock_prev = std::vector<int>(7, 60); all_day(0); },
      [] { console_lock::set(false, s_console, nullptr); } },
    { "a profile", nullptr, [] { profile_flow::apply(holidays(), nullptr); } },
    { "a profile under a weekly limit", budget, [] { profile_flow::apply(holidays(), nullptr); } },
    { "a profile scheduled", [] { CHECK(profiles::save(holidays())); }, [] { ui::answers = { 0, 0, 0 }; schedule_flow::choose(nullptr); } },
    { "the scheduled profile removed", [] { scheduled(false); }, [] { schedule_flow::choose(nullptr); } },
    { "the scheduled profile's limits kept", [] { scheduled(true); }, [] { schedule_flow::choose(nullptr); } },
    { "the limits from before the scheduled profile", [] { scheduled(true); }, [] { ui::answers = { 0 }; schedule_flow::choose(nullptr); } },
    { "the PIN no longer asked", nullptr, [] { ui::answers = { 0 }; pin_lock::choose(nullptr); } },
    { "the PIN asked again, off", [] { s_config.pin_ask_again = true; }, [] { pin_lock::set_ask_again(false, nullptr); } },
    { "parental controls paused by the PIN", [] { s_config.pin_pauses = false; }, [] { pin_lock::set_pauses(true, nullptr); } },
    { "an order's days, confirmed here", budget, order_days },
    { "an order's days under the pauses", pauses, order_days },
    { "an order's weekly limit, confirmed here", budget, order_budget },
};

// One action, in a process of its own (the PIN holds until PlayGuard closes, and
// a refusal for 3 seconds). `locked`: the restriction is in force, so the timer
// is unlocked for the write; else it is written as it is.
static void run_action(const Action& a, bool locked, bool pin)
{
    TempDir dir("pin_rules", TempDir::Enter);
    paths::set_nand("emummc");
    s_config = {};
    s_console.fw_supported = s_console.valid = s_console.enabled_valid = s_console.restricted_valid = true;
    s_console.temporary_unlocked_valid = s_console.remaining_valid = s_console.alarm_disabled_valid = s_console.bedtime_valid = true;
    s_console.enabled = s_console.restricted = locked;
    all_day(60);
    if (a.setup) a.setup();
    ui::save_config_now();
    pin_lock::install();
    s_pin = pin;
    s_start = state();
    a.run();
    const bool changed = state() != s_start;
    const bool ok = CHECK(s_asked > 0) & CHECK(!s_early) & CHECK(changed == pin);
    if (!ok)
        fprintf(stderr, "  ^ %s (%s, %s)\n", a.name, locked ? "counting down" : "not counting down", pin ? "PIN entered" : "PIN refused");
}

static void test_actions()
{
    for (const Action& a : ACTIONS) {
        for (const bool locked : { true, false }) {
            for (const bool pin : { false, true }) {
                fflush(nullptr);
                const pid_t child = fork();
                REQUIRE(child >= 0);
                if (child == 0) {
                    *check_failures_() = 0;
                    run_action(a, locked, pin);
                    fflush(nullptr);
                    _exit(*check_failures_() ? 1 : 0);
                }
                int status = 0;
                REQUIRE(waitpid(child, &status, 0) == child);
                if (!CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 0)) fprintf(stderr, "  ^ %s\n", a.name);
            }
        }
    }
}

// ---- the writers ----

// What writes a rule, and where it may: how many times in each file, and what
// answers for it.
//   Action   an action above, run with the PIN refused
//   Above    the PIN is asked in the lines before it (checked here)
//   Itself   it asks for nothing: the reason is next to it
enum class By { Action, Above, Itself };
struct Writer
{
    const char* pattern;
    std::map<std::string, std::pair<int, By>> files;
};

static const Writer WRITERS[] = {
    { R"(rules_store::save\()", { { "action/week_budget_flow.cpp", { 9, By::Action } }, { "action/linked_flow.cpp", { 2, By::Above } } } },
    { R"(atomic_write\(rules_path\(\))", { { "action/breaks_flow.cpp", { 1, By::Action } } } },
    { R"(profiles::(save|remove)\()", { { "activity/profiles_activity.cpp", { 2, By::Above } } } },
    { R"((config::get\(\)|cfg|c)\.(pin_lock|pin_ask_again|pin_pauses) += )", { { "action/pin_lock.cpp", { 3, By::Action } } } },
    { R"((config::get\(\)|cfg|c)\.(start_child|week_start) += )", { { "tab/preferences_tab.cpp", { 2, By::Above } } } },
    { R"((config::get\(\)|cfg|c)\.auto_relock += )", { { "activity/protection_screens.cpp", { 1, By::Above } } } },
    { R"((config::get\(\)|cfg|c)\.extra_auto_restore += )", { { "activity/play_timer_screens.cpp", { 1, By::Above } } } },
    { R"((config::get\(\)|cfg|c)\.console_lock += )",
      { { "action/console_lock.cpp", { 4, By::Action } }, { "util/sync_files.cpp", { 1, By::Itself } } } },   // the agent's records, read back
    { R"((config::get\(\)|cfg|c)\.schedule_file( += |\.clear))", { { "action/schedule_flow.cpp", { 2, By::Action } } } },
    { R"(\bpctl_play_timer_(set\w*|clear|start|stop)\()",
      { { "action/pt_flow.cpp", { 2, By::Action } }, { "action/pt_flow_alarm.cpp", { 4, By::Action } }, { "action/pt_flow_bedtime.cpp", { 1, By::Action } } } },
};

static bool asks_above(const std::vector<std::string>& lines, size_t at)
{
    static const std::regex ASKS(R"(pin_lock::(allow_change|confirm)\(|core_change_allowed\(|week_budget_flow::move_week\()");
    for (size_t i = at; i > 0 && at - i < 20; i--)
        if (std::regex_search(lines[i - 1], ASKS)) return true;
    return false;
}

static void test_writers(const std::filesystem::path& source)
{
    std::map<std::string, std::vector<std::string>> files;
    for (const auto& e : std::filesystem::recursive_directory_iterator(source)) {
        const std::string name = std::filesystem::relative(e.path(), source).generic_string();
        if (e.path().extension() != ".cpp" || name.starts_with("sim/") || name == "util/config.cpp") continue;
        std::istringstream in(fs::read(e.path().string()));
        for (std::string line; std::getline(in, line);) files[name].push_back(line);
    }
    CHECK(files.size() > 100);
    for (const Writer& w : WRITERS) {
        const std::regex writes(w.pattern);
        std::map<std::string, int> found;
        for (const auto& [name, lines] : files) {
            for (size_t i = 0; i < lines.size(); i++) {
                const size_t code = lines[i].find("//");
                const std::string line = lines[i].substr(0, code);
                const int n = (int)std::distance(std::sregex_iterator(line.begin(), line.end(), writes), std::sregex_iterator());
                if (!n) continue;
                found[name] += n;
                const auto known = w.files.find(name);
                if (!CHECK(known != w.files.end() && (known->second.second != By::Above || asks_above(lines, i))))
                    fprintf(stderr, "  ^ %s:%zu writes a rule: ask for the PIN before it, then list it here\n", name.c_str(), i + 1);
            }
        }
        for (const auto& [name, expected] : w.files)
            if (!CHECK(found[name] == expected.first))
                fprintf(stderr, "  ^ %s: %d of %s, %d listed\n", name.c_str(), found[name], w.pattern, expected.first);
    }
}

int main()
{
    test_writers(std::filesystem::absolute("source"));
    test_actions();
    return CHECK_DONE("pin_rules: every rule asks for the PIN first");
}

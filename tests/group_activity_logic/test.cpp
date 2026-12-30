// Host tests for source/action/group_activity_logic.cpp: a linked console's
// files read (rows of its history and of the broker, names, today, index) with
// the schema rule, the figures by console, person and game without counting
// anything twice, what is not known of an absent console, and group_history.json
// written over itself.
#include "check.h"

#include <string>
#include <vector>

#include "action/group_activity_logic.hpp"
#include "util/date.hpp"

using namespace group_activity;

static const std::string A_UID = "1a2b3c4d000000000000000000000001";
static const std::string B_UID = "1a2b3c4d000000000000000000000002";
static const std::string KART = "0100a1b2c3d40000", ISLAND = "0100a1b2c3d41000";

static int64_t day(const char* ymd)
{
    int64_t d = 0;
    date::day_number(ymd, &d);
    return d;
}

static std::string row(const std::string& date, const std::string& id, uint32_t s, const std::string& uid = "", const std::string& more = "")
{
    return "{\"date\":\"" + date + "\",\"title_id\":\"" + id + "\",\"seconds\":" + std::to_string(s) +
           (uid.empty() ? "" : ",\"uid\":\"" + uid + "\",\"account\":\"Alex\"") + more + "},";
}

static Console peer()
{
    Console c;
    c.id = "1a2b3c4d";
    c.name = "Den";
    add_names(c, R"({"schema":1,"games":{"0100A1B2C3D40000":"Star Meadow"},"accounts":{"1A2B3C4D000000000000000000000001":"Alex"}})");
    return c;
}

static void test_keys()
{
    CHECK(game_key("0100A1B2C3D40000", "x") == KART);
    CHECK(game_key("", "Old Game") == "n:Old Game");
    CHECK(game_key("05100000000a0000", "A homebrew") == HOMEBREW);   // a forwarder's id
}

static void test_peer_files()
{
    Console c = peer();
    CHECK(c.accounts.size() == 1 && c.accounts[A_UID] == "Alex");
    CHECK(c.names[KART] == "Star Meadow");
    // A year file: its head, rows of the history, a day of the broker, what
    // is not a row, an imported row, a total of a later version.
    add_peer_line(c, R"({"schema":1,"source":"console:1a2b3c4d","rows":[)");
    add_peer_line(c, row("2026-12-01", KART, 600, A_UID));
    add_peer_line(c, row("2026-12-01", KART, 300, B_UID));
    add_peer_line(c, row("2026-12-01", ISLAND, 120));
    add_peer_line(c, row("2026-12-02", KART, 900, "", R"(,"via":"broker")"));
    add_peer_line(c, R"({"date":"2026-12-02","uid":"1a2b3c4d000000000000000000000001","seconds":700,"total":"account","via":"broker"},)");
    add_peer_line(c, R"({"date":"2026-12-02","seconds":100,"total":"homebrew","via":"broker"},)");
    add_peer_line(c, row("2026-12-02", KART, 50, "", R"(,"source":"import:x:2026-12-02")"));
    add_peer_line(c, R"({"date":"2026-12-02","seconds":99999,"total":"later"},)");
    add_peer_line(c, "]}");
    CHECK(c.days.size() == 2);
    CHECK(c.days[day("2026-12-01")].seconds() == 1020);
    CHECK(c.days[day("2026-12-01")].accounts()[A_UID] == 600);
    CHECK(c.days[day("2026-12-02")].seconds() == 1000);
    CHECK(c.days[day("2026-12-02")].accounts()[A_UID] == 700);

    // Today's document replaces today's date alone; an older one only fills a date not held.
    const std::string today = R"({"schema":1,"local_date":"2026-12-03","total_s":500,"homebrew_s":100,
      "per_app":[{"app_id":"0100A1B2C3D40000","s":400}],"per_account":[{"uid":"1A2B3C4D000000000000000000000001","s":400}]})";
    add_today(c, today, day("2026-12-03"));
    add_today(c, today, day("2026-12-03"));   // read twice: not added twice
    CHECK(c.days[day("2026-12-03")].seconds() == 500 && c.last_news == day("2026-12-03"));
    add_today(c, R"({"schema":1,"local_date":"2026-12-01","per_app":[{"app_id":"0100A1B2C3D40000","s":5}]})", day("2026-12-03"));
    CHECK(c.days[day("2026-12-01")].seconds() == 1020);
    const size_t before = c.days.size();
    add_today(c, R"({"schema":2,"local_date":"2026-12-04"})", day("2026-12-04"));
    add_today(c, "{nope", day("2026-12-04"));
    CHECK(c.days.size() == before);
}

static std::vector<Console> two()
{
    Console self;
    self.id = "0a0a0a0a";
    self.self = true;
    self.accounts["00000000000000010000000000000001"] = "Alex";
    set_self(self, day("2026-12-30"), KART, "", 3600);
    set_self(self, day("2026-12-30"), KART, "00000000000000010000000000000001", 3000);
    set_self(self, day("2026-12-20"), ISLAND, "", 600);
    set_self(self, day("2026-12-30"), KART, "", 3600);   // set, never added
    Console c = peer();
    add_peer_line(c, row("2026-12-30", KART, 1200, A_UID));
    add_peer_line(c, row("2026-12-28", ISLAND, 300, A_UID));
    c.covered = { { day("2026-12-25"), day("2026-12-30") } };
    c.last_news = day("2026-12-30");
    return { self, c };
}

static void test_aggregate()
{
    const int64_t today = day("2026-12-30");
    const std::vector<Console> all = two();
    const Result r = aggregate(all, "", {}, period_start(1, today), today);
    CHECK(r.total.today == 4800 && r.total.week == 5100 && r.total.period == 5100);
    CHECK(r.consoles.size() == 2 && r.consoles[0].sum.period == 3600 && r.consoles[1].sum.period == 1500);
    CHECK(r.week[6][0] == 3600 && r.week[6][1] == 1200 && r.week[4][1] == 300);
    // One line a game, whatever the consoles.
    CHECK(r.games.size() == 2 && r.games[0].key == KART && r.games[0].sum.period == 4800 && r.games[0].name == "Star Meadow");
    CHECK(r.games[0].by_console[0] == 3600 && r.games[0].by_console[1] == 1200);
    CHECK(!r.games_partial);
    // The other console is only known since the 25th of a longer period.
    const Result month = aggregate(all, "", {}, period_start(3, today), today);
    CHECK(month.total.period == 5700);
    CHECK(month.consoles[1].since == day("2026-12-25") && !month.consoles[1].holes);
    CHECK(month.consoles[0].since == 0);
    // One console.
    const Result den = aggregate(all, "1a2b3c4d", {}, 0, today);
    CHECK(den.consoles.size() == 1 && den.total.period == 1500);
    // One person: an account on each console.
    Who alex;
    alex.accounts = { { "0a0a0a0a", "00000000000000010000000000000001" }, { "1a2b3c4d", A_UID } };
    const Result p = aggregate(all, "", alex, 0, today);
    CHECK(p.total.period == 4500 && p.total.today == 4200);
    CHECK(p.games.size() == 2 && p.games[0].sum.period == 4200 && !p.games_partial);
}

static void test_partial_and_holes()
{
    const int64_t today = day("2026-12-30");
    Console c = peer();
    add_peer_line(c, R"({"date":"2026-12-29","uid":"1a2b3c4d000000000000000000000001","seconds":700,"total":"account","via":"broker"})");
    c.covered = { { day("2026-12-01"), day("2026-12-05") }, { day("2026-12-10"), day("2026-12-29") } };
    Who alex;
    alex.accounts = { { "1a2b3c4d", A_UID } };
    const Result r = aggregate({ c }, "", alex, 0, today);
    CHECK(r.total.period == 700 && r.games.empty() && r.games_partial);
    CHECK(r.consoles[0].holes);
    Console never = peer();
    const Result n = aggregate({ never }, "", {}, today - 6, today);
    CHECK(n.consoles[0].since == today && n.consoles[0].holes);
}

static void test_choices()
{
    const int64_t today = day("2026-12-30");
    CHECK(choice_of("", "1a2b3c4d", today).back == Back::Recent);
    auto text = with_choice("", "1a2b3c4d", Back::Days30, today);
    CHECK(text.has_value());
    CHECK(choice_of(*text, "1a2b3c4d", today).back == Back::Days30 && choice_of(*text, "1a2b3c4d", today).from == "2026-12-01");
    // The date stays as days pass, and reads as the same choice.
    CHECK(choice_of(*text, "1a2b3c4d", today + 40).back == Back::Days30);
    // The agent's reader takes it.
    SyncGaChoices parsed;
    sync_ga_choices_parse(&parsed, text->data(), text->size());
    char from[11];
    CHECK(parsed.valid && sync_ga_choice(&parsed, "1a2b3c4d", from) == SyncGaMode_From && std::string(from) == "2026-12-01");
    // Unknown keys and other consoles are kept.
    const std::string kept = R"({"schema":1,"later":true,"consoles":[{"id":"2b2b2b2b","mode":"all","note":"x"}]})";
    text = with_choice(kept, "1a2b3c4d", Back::None, today);
    CHECK(text->find("\"later\":true") != std::string::npos && text->find("\"note\":\"x\"") != std::string::npos);
    CHECK(choice_of(*text, "2b2b2b2b", today).back == Back::All && choice_of(*text, "1a2b3c4d", today).back == Back::None);
    text = with_choice(*text, "1a2b3c4d", Back::Recent, today);
    CHECK(choice_of(*text, "1a2b3c4d", today).back == Back::Recent && choice_of(*text, "2b2b2b2b", today).back == Back::All);
    // A newer file is never written over, and reads as no choice.
    const std::string newer = R"({"schema":2,"consoles":[{"id":"1a2b3c4d","mode":"all"}]})";
    CHECK(!with_choice(newer, "1a2b3c4d", Back::None, today).has_value());
    CHECK(choice_of(newer, "1a2b3c4d", today).back == Back::Recent);
    CHECK(!without_others(newer, {}).has_value() && !without_others("", {}).has_value());
    CHECK(!without_others(kept, { "2b2b2b2b" }).has_value());
    CHECK(without_others(kept, {})->find("2b2b2b2b") == std::string::npos);
    // What a choice erases.
    CHECK(!erases(Back::None, 0, today));
    CHECK(erases(Back::None, today, today));
    CHECK(erases(Back::Days30, today - 40, today) && !erases(Back::Days30, today - 29, today));
    CHECK(!erases(Back::All, today - 400, today) && !erases(Back::Recent, today - 400, today));
}

static void test_progress()
{
    CHECK(progress("").state == Progress::State::Idle && progress("").days == 0);
    const Progress p = progress(R"({"schema":1,"covered":[["2026-12-01","2026-12-10"]],"bytes":2048,"request":{"seq":3,"state":"receiving","got":4,"of":30}})");
    CHECK(p.state == Progress::State::Receiving && p.got == 4 && p.of == 30 && p.days == 10 && p.bytes == 2048 && p.first == day("2026-12-01"));
    CHECK(progress(R"({"schema":9,"bytes":5})").bytes == 0);
}

int main()
{
    test_keys();
    test_peer_files();
    test_aggregate();
    test_partial_and_holes();
    test_choices();
    test_progress();
    return CHECK_DONE("group_activity_logic");
}

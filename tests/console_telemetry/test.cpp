// Host tests for source/util/console_telemetry.cpp: what PlayGuard tells a
// Lantern server of the console. The minutes by week, only of whole days the
// archive covers; games alone; never today, a homebrew, an account's name, a
// game's name nor what an import gave; and the words of the system.
#include "check.h"

#include <algorithm>
#include <string>
#include <vector>

#include "util/console_telemetry.hpp"
#include "util/date.hpp"

using activity_log::Row;
using console_telemetry::play_of;

namespace
{
const std::string GAME = "0100AAAABBBBC000", OTHER = "0100CCCCDDDD0000", HOMEBREW = "050537E2542E2000", APPLET = "0100000000001000";

int64_t number(const char* date)
{
    int64_t n = 0;
    CHECK(date::day_number(date, &n));
    return n;
}

Row row(const char* date, const std::string& id, uint32_t seconds, const std::string& account = "", const std::string& source = activity_log::CONSOLE)
{
    Row r;
    r.date     = date;
    r.title_id = id;
    r.name     = "Star Meadow";
    r.account  = account;
    r.seconds  = seconds;
    r.source   = source;
    return r;
}

// As the kit completes it before it leaves.
bool sound(lantern::Telemetry d)
{
    d.consent     = "abcdefgh12345678";
    d.uses        = { "view" };
    d.app.name    = "PlayGuard";
    d.app.version = "1.5.0";
    return lantern::telemetry_problem(d).empty();
}

std::optional<lantern::TelemetryPlay> play(const std::vector<Row>& rows, const char* from, const char* through)
{
    auto out = play_of(rows, { number(from), number(through) });
    if (out) {
        lantern::Telemetry document;
        document.play = out;
        CHECK(sound(document));
    }
    return out;
}

uint64_t minutes(const lantern::TelemetryPlay& p, const std::string& id, const char* week)
{
    for (const auto& t : p.titles)
        if (std::string(t.title_id) == id)
            for (const auto& [w, m] : t.weeks)
                if (std::string(w) == week) return m;
    return 0;
}

bool partial(const lantern::TelemetryPlay& p, const char* week)
{
    return std::ranges::any_of(p.partial, [&](const auto& w) { return std::string(w) == week; });
}

// 2026-12-22 is a Tuesday, of the week 2026-W52.
void test_weeks()
{
    const auto p = play({ row("2026-12-13", GAME, 600),            // a Sunday: W50
                          row("2026-12-14", GAME, 3600), row("2026-12-20", GAME, 90),   // W51: 61.5 min
                          row("2026-12-21", GAME, 59),             // under a minute: not said
                          row("2026-12-21", OTHER, 7200) },
                        "2026-12-01", "2026-12-21");
    CHECK(p && std::string(p->first_week) == "2026-W49" && std::string(p->last_week) == "2026-W52");
    CHECK(minutes(*p, GAME, "2026-W50") == 10 && minutes(*p, GAME, "2026-W51") == 61);
    CHECK(minutes(*p, GAME, "2026-W52") == 0 && minutes(*p, OTHER, "2026-W52") == 120);
    // Tuesday the 1st: the Monday is not known. The week under way is not over.
    CHECK(p->partial.size() == 2 && partial(*p, "2026-W49") && partial(*p, "2026-W52"));

    // Whole weeks, across the year, and none before the first known day.
    const auto w = play({ row("2026-12-31", GAME, 600), row("2027-01-02", GAME, 600), row("2026-12-20", GAME, 600) }, "2026-12-21", "2027-01-03");
    CHECK(w && w->partial.empty() && std::string(w->first_week) == "2026-W52" && std::string(w->last_week) == "2026-W53");
    CHECK(minutes(*w, GAME, "2026-W53") == 20 && w->titles.size() == 1 && w->titles[0].weeks.size() == 1);

    // Twelve weeks at most.
    const auto year = play({ row("2026-01-05", GAME, 600), row("2026-09-28", GAME, 600), row("2026-10-05", GAME, 600) }, "2020-01-01", "2026-12-20");
    CHECK(year && std::string(year->first_week) == "2026-W40" && year->partial.empty());
    CHECK(year->titles.size() == 1 && year->titles[0].weeks.size() == 2);

    // Nothing known is not nothing played.
    CHECK(!play({ row("2026-12-20", GAME, 600) }, "2026-12-22", "2026-12-21"));
    const auto idle = play({}, "2026-12-14", "2026-12-20");
    CHECK(idle && idle->titles.empty() && idle->partial.empty());
}

void test_what_counts()
{
    const auto p = play({ row("2026-12-14", GAME, 3600), row("2026-12-14", GAME, 1800, "Ana"),   // every account's row is the figure
                          row("2026-12-15", GAME, 600, "Ana"), row("2026-12-15", GAME, 600, "Leo"),   // none: the accounts' added up
                          row("2026-12-15", HOMEBREW, 600), row("2026-12-15", APPLET, 600), row("2026-12-15", "", 600),
                          row("2026-12-15", "0400000000010000", 600), row("2026-12-15", "0100AAAABBBBC800", 600) },
                        "2026-12-14", "2026-12-20");
    CHECK(p && p->titles.size() == 1 && minutes(*p, GAME, "2026-W51") == 80 && p->partial.empty());

    // Another console's days: not told, and their week is not whole.
    const auto i = play({ row("2026-12-08", GAME, 600), row("2026-12-09", GAME, 600, "", "import:a.csv:2026-12-10"),
                          row("2026-12-01", GAME, 600, "", "import:a.csv:2026-12-10") }, "2026-12-07", "2026-12-20");
    CHECK(i && minutes(*i, GAME, "2026-W50") == 10 && i->partial.size() == 1 && partial(*i, "2026-W50"));

    // A week's minutes at most, whatever the rows say.
    std::vector<Row> much;
    for (const char* d : { "2026-12-14", "2026-12-15", "2026-12-16", "2026-12-17", "2026-12-18", "2026-12-19", "2026-12-20" })
        much.push_back(row(d, GAME, 90000));
    CHECK(minutes(*play(much, "2026-12-14", "2026-12-20"), GAME, "2026-W51") == lantern::telemetry_week_max);
}

void test_system()
{
    console_telemetry::System c;
        CHECK(system_of(c).model.empty() && !system_of(c).custom && !system_of(c).modules);
    const auto model = [](uint32_t m, bool s2 = false) { return std::string(console_telemetry::system_of({ m, s2, "", "", "", "" }).model); };
    CHECK(model(1) == "switch" && model(3) == "switch" && model(4) == "switch-lite" && model(6) == "switch-oled");
    CHECK(model(2).empty() && model(5).empty() && model(42).empty() && model(42, true) == "switch-2");

    c = { 6, false, "23.6.0", "1.12.0", "Boreale Link", "0.9.0" };
    lantern::Telemetry d;
    d.system = system_of(c);
    CHECK(sound(d));
    CHECK(std::string(d.system->version) == "23.6.0" && std::string(d.system->custom->name) == "atmosphere" && std::string(d.system->custom->version) == "1.12.0");
    CHECK(d.system->modules->size() == 1 && std::string(d.system->modules->front().name) == "Boreale Link");
}
}   // namespace

int main()
{
    test_weeks();
    test_what_counts();
    test_system();
    return CHECK_DONE("console_telemetry tests passed");
}

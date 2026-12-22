// Host tests for util/homebrew_view.hpp: the forwarders of one homebrew shown
// as one line, and the homebrews given to an account in its figures.
#include "check.h"
#include <cstring>
#include <memory>

#include "util/homebrew_view.hpp"

using namespace homebrew_view;

static constexpr uint64_t KART = 0x0100000000010000ULL, OLD = 0x0505000000001000ULL, NEW = 0x0505000000002000ULL,
                          NAMELESS = 0x0505000000003000ULL;

static void put(PlayStats& s, uint64_t id, const char* name, uint32_t today, uint32_t week, uint64_t total, uint64_t first, uint64_t last)
{
    GameStat& g = s.games[s.count++];
    g.app_id = id;
    std::strcpy(g.name, name);
    g.totals_ok = true;
    g.today_s = g.day_s[0] = today;
    g.day_s[1] = week - today;
    g.week_s = g.month_s = week;
    g.total_s = total;
    g.launches = 2;
    g.first_played = first;
    g.last_played = last;
}

static Groups groups_of(const PlayStats& s)
{
    return group(s, [](const GameStat& g) { return (g.app_id >> 56) == 5; }, [](const GameStat& g) { return std::string(g.name); });
}

static const GameStat* find(const PlayStats& s, uint64_t id)
{
    for (uint32_t i = 0; i < s.count; i++)
        if (s.games[i].app_id == id) return &s.games[i];
    return nullptr;
}

static std::unique_ptr<PlayStats> everyone()
{
    auto all = std::make_unique<PlayStats>();
    put(*all, KART, "Kart", 600, 3000, 90000, 100, 900);
    put(*all, OLD, "  Sample   Box", 0, 100, 5000, 50, 300);
    put(*all, NEW, "sample box", 200, 400, 1000, 400, 950);
    put(*all, NAMELESS, "", 0, 60, 70, 500, 600);
    return all;
}

static void test_names()
{
    CHECK(same_name("  Sample \t Box ") == "sample box");
    CHECK(same_name("").empty() && same_name("  ").empty());
}

static void test_groups()
{
    const auto all = everyone();
    const Groups g = groups_of(*all);
    // The most played of the two stands for both.
    CHECK(g.shown_as(NEW) == OLD && g.shown_as(OLD) == OLD);
    CHECK(g.shown_as(KART) == KART && g.shown_as(NAMELESS) == NAMELESS);
    CHECK((g.members(NEW) == std::vector<uint64_t>{ OLD, NEW }));
    CHECK(g.members(KART) == std::vector<uint64_t>{ KART });
    CHECK(g.by_name.at("sample box") == OLD);
}

// Named by a parent: the two apart when only one of the names is another's,
// a third with them when it is given their name.
static void test_chosen()
{
    const auto all = everyone();
    const auto homebrew = [](const GameStat& g) { return (g.app_id >> 56) == 5; };
    const auto own = [](const GameStat& g) { return std::string(g.name); };
    Groups g = group(*all, homebrew, own, [](const GameStat& s) { return s.app_id == NAMELESS ? "Sample box" : ""; });
    CHECK(g.shown_as(NAMELESS) == OLD && g.members(OLD).size() == 3);
    g = group(*all, homebrew, own, [](const GameStat& s) { return s.app_id == NEW ? "Files" : ""; });
    CHECK(g.shown_as(NEW) == NEW && g.shown_as(OLD) == OLD);
    CHECK(g.by_name.at("files") == NEW && g.by_name.at("sample box") == OLD);
    // Both renamed: still found by the name their next forwarder will have.
    g = group(*all, homebrew, own, [](const GameStat& s) { return s.app_id == NAMELESS ? "" : "Files"; });
    CHECK(g.shown_as(NEW) == OLD && g.by_name.at("files") == OLD && g.by_name.at("sample box") == OLD);
}

static void test_everyone()
{
    const auto all = everyone();
    auto out = std::make_unique<PlayStats>();
    all->hours_ok = all->prev_week_ok = true;
    all->prev_week_s = 7;
    show(*all, all.get(), {}, nullptr, groups_of(*all), *out);
    CHECK(out->count == 3);
    const GameStat* g = find(*out, OLD);
    CHECK(g && g->total_s == 6000 && g->today_s == 200 && g->week_s == 500 && g->launches == 4);
    CHECK(g->day_s[0] == 200 && g->day_s[1] == 300 && g->first_played == 50 && g->last_played == 950);
    CHECK(!find(*out, NEW));
    // Every account's own hours and week before stay as read.
    CHECK(out->hours_ok && out->prev_week_ok && out->prev_week_s == 7);
    // No second is lost or added.
    uint64_t before = 0, after = 0;
    for (uint32_t i = 0; i < all->count; i++) before += all->games[i].total_s;
    for (uint32_t i = 0; i < out->count; i++) after += out->games[i].total_s;
    CHECK(before == after);
}

static void test_account()
{
    const auto all = everyone();
    const Groups g = groups_of(*all);
    auto mine = std::make_unique<PlayStats>();
    auto out = std::make_unique<PlayStats>();
    put(*mine, KART, "Kart", 300, 1000, 40000, 100, 800);
    mine->hours_ok = mine->prev_week_ok = true;
    mine->prev_week_s = 50;

    // Given to it: in, from every account's read, once.
    OwnedLog log{};
    log.prev_week_s = 80;
    log.hours.sessions = 3;
    show(*mine, all.get(), { OLD, NEW }, &log, g, *out);
    CHECK(out->count == 2 && find(*out, KART)->total_s == 40000);
    CHECK(find(*out, OLD) && find(*out, OLD)->total_s == 6000);
    CHECK(out->hours_ok && out->hours.sessions == 3 && out->prev_week_s == 80);

    // The log not read: said unread, not shown short.
    show(*mine, all.get(), { OLD, NEW }, nullptr, g, *out);
    CHECK(out->count == 2 && !out->hours_ok && !out->prev_week_ok);

    // Every account's read missing, or nothing given: as the console says.
    show(*mine, nullptr, { OLD, NEW }, &log, g, *out);
    CHECK(out->count == 1 && out->hours_ok && out->prev_week_s == 50);
    show(*mine, all.get(), {}, nullptr, g, *out);
    CHECK(out->count == 1 && out->hours_ok && out->prev_week_s == 50);

    // A title the account has figures for already is not counted twice.
    put(*mine, NEW, "sample box", 10, 10, 10, 400, 410);
    show(*mine, all.get(), { OLD, NEW }, &log, g, *out);
    CHECK(find(*out, OLD)->total_s == 6000);
}

static void test_full()
{
    auto all = std::make_unique<PlayStats>();
    for (uint32_t i = 0; i < PLAYSTATS_MAX; i++) put(*all, KART + i, "Game", 1, 1, 1, 1, 1);
    auto homebrew = std::make_unique<PlayStats>();
    put(*homebrew, OLD, "Sample Box", 1, 1, 1, 1, 1);
    auto out = std::make_unique<PlayStats>();
    show(*all, homebrew.get(), { OLD }, nullptr, groups_of(*homebrew), *out);
    CHECK(out->count == PLAYSTATS_MAX && out->truncated);
}

int main()
{
    test_names();
    test_groups();
    test_chosen();
    test_everyone();
    test_account();
    test_full();
    return CHECK_DONE("homebrew_view tests passed");
}

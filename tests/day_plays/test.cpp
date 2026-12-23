// Host tests for source/util/day_plays.cpp: what was played today and when,
// from the console's play log (breaks, two games in turn, a game begun the day
// before or still running, a crash, the console's clock changed), whatever the
// pieces the log is fed in.
#include "check.h"

#include <algorithm>
#include <cstdio>
#include <vector>

#include "util/day_plays.hpp"

using day_plays::Play;
using day_plays::Reader;

namespace
{
constexpr uint64_t KART = 0x0100AAAABBBBC000ULL, ISLAND = 0x0100DDDDEEEE8000ULL;
constexpr uint64_t M = 60, H = 3600;
constexpr uint64_t MIDNIGHT = 1797811200;   // 2026-12-21 00:00 UTC
constexpr uint64_t NOW = MIDNIGHT + 16 * H;

using Log = std::vector<PlayLogEvent>;

void put(Log& log, uint64_t app, uint8_t kind, uint64_t at)
{
    log.push_back({ app, kind, at, 0, { 0, 0 } });
}

void play(Log& log, uint64_t app, uint64_t at, uint64_t seconds)
{
    put(log, 0, PlayLogEv_Launch, at);
    put(log, app, PlayLogEv_Focus, at);
    put(log, app, PlayLogEv_Exit, at + seconds);
}

std::vector<Play> read(const Log& log, size_t piece = 256, uint64_t now = NOW)
{
    Reader reader(MIDNIGHT, now);
    for (size_t i = 0; i < log.size(); i += piece) reader.feed(log.data() + i, std::min(piece, log.size() - i));
    return reader.finish();
}
}   // namespace

int main()
{
    CHECK(read({}).empty());

    // Two games, a short break in the second, a long one: three plays
    Log day;
    play(day, KART, MIDNIGHT + 8 * H, 20 * M);
    play(day, ISLAND, MIDNIGHT + 12 * H, 10 * M);
    play(day, ISLAND, MIDNIGHT + 12 * H + 14 * M, 6 * M);
    play(day, ISLAND, MIDNIGHT + 14 * H, 30 * M);
    const std::vector<Play> all = { { KART, MIDNIGHT + 8 * H, MIDNIGHT + 8 * H + 20 * M },
                                    { ISLAND, MIDNIGHT + 12 * H, MIDNIGHT + 12 * H + 20 * M },
                                    { ISLAND, MIDNIGHT + 14 * H, MIDNIGHT + 14 * H + 30 * M } };
    CHECK(read(day) == all);
    CHECK(read(day, 1) == all);

    // Begun the day before: from midnight. Over before it: not today's
    Log night;
    play(night, KART, MIDNIGHT - 3 * H, H);
    play(night, KART, MIDNIGHT - 10 * M, 25 * M);
    CHECK(read(night) == std::vector<Play>({ { KART, MIDNIGHT, MIDNIGHT + 15 * M } }));

    // Still running: until now. Less than a minute: left out
    Log running;
    play(running, ISLAND, MIDNIGHT + 9 * H, 30);
    put(running, 0, PlayLogEv_Launch, NOW - 12 * M);
    put(running, KART, PlayLogEv_Focus, NOW - 12 * M);
    put(running, KART, PlayLogEv_Focus, NOW - 5 * M);   // said twice
    CHECK(read(running) == std::vector<Play>({ { KART, NOW - 12 * M, NOW } }));

    // Something else takes the focus with no event of the game's own (a crash)
    Log crash;
    put(crash, KART, PlayLogEv_Focus, MIDNIGHT + 10 * H);
    put(crash, 0, PlayLogEv_Away, MIDNIGHT + 10 * H + 5 * M);
    put(crash, KART, PlayLogEv_Exit, MIDNIGHT + 11 * H);
    CHECK(read(crash) == std::vector<Play>({ { KART, MIDNIGHT + 10 * H, MIDNIGHT + 10 * H + 5 * M } }));

    // The clock set back while playing: nothing to place. Set back after: in order
    Log back;
    put(back, KART, PlayLogEv_Focus, MIDNIGHT + 10 * H);
    put(back, KART, PlayLogEv_Unfocus, MIDNIGHT + 9 * H);
    play(back, ISLAND, MIDNIGHT + 12 * H, 10 * M);
    play(back, KART, MIDNIGHT + 11 * H, 10 * M);
    CHECK(read(back) == std::vector<Play>({ { KART, MIDNIGHT + 11 * H, MIDNIGHT + 11 * H + 10 * M },
                                            { ISLAND, MIDNIGHT + 12 * H, MIDNIGHT + 12 * H + 10 * M } }));

    // Two days with no end: a log that lost it
    Log lost;
    put(lost, KART, PlayLogEv_Focus, MIDNIGHT - 40 * H);
    CHECK(read(lost).empty());

    return CHECK_DONE("day_plays tests passed");
}

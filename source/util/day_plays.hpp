// day_plays — what was played since a moment (today's midnight) and when, from
// the console's play log fed in pieces, oldest first: one play per game and
// stretch, breaks of less than PLAYLOG_SESSION_GAP_S in the same game left
// in. The rules are playlog's: a game is played while it has the focus, until
// something takes it. Unlike util/game_sessions, every game and nobody's name:
// where today's play stands on the line of a day (activity/home_shore). Pure
// (no console): host-tested (tests/day_plays).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "util/playlog.h"

namespace day_plays
{

struct Play
{
    uint64_t app_id = 0;
    uint64_t from = 0, to = 0;   // user clock

    bool operator==(const Play&) const = default;
};

class Reader
{
  public:
    // The play between two moments, cut there; one shorter than `least` seconds is left out.
    Reader(uint64_t from, uint64_t until, uint64_t least = 60) : since(from), now(until), least_s(least) {}

    void feed(const PlayLogEvent* events, size_t n);
    // After the last one: what still has the focus is played until now.
    std::vector<Play> finish();

  private:
    void end(uint64_t at);

    uint64_t          since, now, least_s;
    uint64_t          focused = 0;   // the application with the focus, since `begun`
    uint64_t          begun   = 0;
    std::vector<Play> plays;
};

}   // namespace day_plays

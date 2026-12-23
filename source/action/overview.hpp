// overview — what the main screen shows of the console now, read in one go for
// Today (tab/dashboard_tab), for the tiles of the "mosaique" appearance
// (activity/home_tiles) and the shore of the "horizon" one (activity/home_shore): the play timer, the parental controls, the network
// clock, today's play time. Each reading also feeds what watches the console
// while PlayGuard is open: the changes made outside it (action/outside_watch),
// a timer that stopped counting (action/timer_health), the notification bell.
// UI thread only.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "action/pt_logic.hpp"
#include "util/pctl_ops_c.hpp"

namespace overview
{

// Today's play time from the activity log, for when the timer does not say
// (no game counted yet today, no limit today).
struct TodayLog
{
    bool     ok         = false;
    uint64_t played_s   = 0;
    uint16_t played_min = 0;   // rounded, at most a day
};

struct Reading
{
    PctlStatus status      = {};
    PtState    pt          = {};
    SysInfo    sys         = {};
    Result     accuracy_rc = 0;
    bool       accurate    = false;   // the network clock, meaningful when accuracy_rc succeeded
    bool       unlocked    = false;   // temporarily, PlayGuard's own pause not counted
    bool       has_pin     = false;
    bool       stalled     = false;   // the console is not counting play time
    TodayLog   log;
    std::vector<std::string> outside;   // the changes seen outside PlayGuard, a line each

    bool clock_inaccurate() const { return R_SUCCEEDED(accuracy_rc) && !accurate; }
};

// Reads the console: one pctl session and what the screens keep already.
Reading read();

// Today's ring in words: "40 min" and "left", "free" and "no limit".
struct RingWords
{
    std::string value;
    std::string caption;
};
RingWords ring_words(const PtState& pt, const pt_logic::RingState& ring);

// Today's time played in words: "Played: 1 h 20 of 2 h", or why there is none.
std::string played_words(const PtState& pt, bool unlocked, const TodayLog& log);

// What stops play first today, with `extra` minutes more when some are being
// chosen, in words and as moments of the day (minutes after midnight).
struct Ahead
{
    pt_logic::NextStop stop;
    int         now  = 0;
    int         left = -1;             // minutes of play left, the extra ones in; -1: none counting down
    bool        with_extra = false;    // `extra` counts in it
    bool        no_limit   = false;    // none today
    std::string text;                  // "If play goes on, time is up around 16:40"; "" for nothing to say
    const char* icon = "timer";
};
Ahead ahead(const PtState& pt, bool unlocked, int extra = 0);

}   // namespace overview

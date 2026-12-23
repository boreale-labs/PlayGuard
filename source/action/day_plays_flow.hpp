// day_plays_flow — today's plays, the game and the time of day of each, read
// from the console's play log off the UI thread (util/day_plays): what stands
// on the line of the day (activity/home_shore). The log is read from the day
// before on only, once per reading of the play data. UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <vector>

namespace day_plays_flow
{

// Minutes after midnight, on the console's clock.
struct Moment
{
    uint64_t app_id = 0;
    int      from = 0, to = 0;

    bool operator==(const Moment&) const = default;
};

// The last ones read, the oldest first; none before the first reading, nor once
// the day is over.
const std::vector<Moment>& today();

// Reads them again when the play data was read since, unless a reading runs.
// `done` runs once they changed: it checks that its screen is still there. Only
// the last caller's is kept.
void read(std::function<void()> done);

}   // namespace day_plays_flow

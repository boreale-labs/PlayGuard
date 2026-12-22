// atlas_cover_flow — Activity › Game covers from Atlas (config atlas_covers,
// off by default): Atlas' list of covers read from the SD card and asked for
// again once a week, then the cover of each game PlayGuard shows downloaded
// once and kept in cache/atlas_covers/ (32 MB at most, the oldest go). A game
// keeps its icon until its cover is there, and for good without a connection
// or with a list that cannot be read. action/game_icons draws them, after the
// picture a parent chose (action/game_cover). Not in applet mode, which shows
// no icon. UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace atlas_cover_flow
{

// At start-up: nothing is read or asked while the setting is off.
void start();
// The setting changed: the icons already shown follow.
void set_on(bool on);

// Where the cover of `title` is or will be kept; "" when it has none to show
// (off, no list yet, a game Atlas does not name, a homebrew).
std::string file(uint64_t title);
// These games are shown and their covers are not on the SD card: downloaded
// one at a time, their icons renewed as they come.
void want(const std::vector<uint64_t>& titles);

}   // namespace atlas_cover_flow

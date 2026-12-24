// atlas_cover_flow — the covers from Atlas offered as a forwarder's icon
// (Protection › Forwarders › Change the icon: activity/icon_sheet), beside its
// own, PlayGuard's library, the album and the SD card's pictures. No screen
// shows them in place of a title's icon. Nothing is asked of the network
// until the parent asks for them, once a run, after reading what is sent:
// Atlas' list is then read (kept a week), and the covers of the games played
// here downloaded, each once, into cache/atlas_covers/ (32 MB at most, the
// oldest go). The one chosen is copied beside the SD card's pictures
// (icons/atlas/), so the forwarder can be made again with the cache cleared.
// UI thread only, but for read() and get().
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "util/atlas_covers.hpp"

namespace atlas_cover_flow
{

struct Cover
{
    std::string icon;   // as a forwarder names it (atlas_covers::ref_of)
    std::string game;   // the game's name, as every screen says it
};

// The covers of the games played here, the most played first: every one once
// the parent asked for them in this run, until then those on the SD card.
std::vector<Cover> offered();
// The parent asked for them in this run.
bool asked();
// They do: the list read off the UI thread, then `done` on it (false: it could
// not be had, and nothing is asked again until the next press).
void ask(std::function<void(bool)> done);

// Its picture on the SD card, else empty.
std::vector<uint8_t> read(const std::string& icon);
// The same, downloaded first when it is not there (a worker thread's).
atlas_covers::Answer get(const std::string& icon, std::vector<uint8_t>* picture);

// Chosen: its copy kept for the forwarder. True too for any other icon, which
// needs none; false when the SD card refused it.
bool keep(const std::string& icon);

}   // namespace atlas_cover_flow

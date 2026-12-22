// game_cover — a game's or a homebrew's own picture in PlayGuard: chosen on
// its screen in Activity among the SD card's pictures and the album
// (activity/icon_sheet), kept as a small copy (util/game_covers), and shown
// by every screen that draws the title through action/game_icons. What leaves
// PlayGuard, or changes the console, keeps the title's own icon: the HOME
// menu, the forwarders, Remote access. A homebrew's picture is its
// forwarders' together, as its name (action/game_rename). UI thread only,
// but for read().
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "util/pctl_ops_c.hpp"

namespace game_cover
{

using Bytes = std::vector<uint8_t>;

// Where a chosen picture's copy is: in memory until it is on the SD card,
// else its file.
struct Source
{
    std::shared_ptr<const Bytes> fresh;
    std::string path;
    bool empty() const { return !fresh && path.empty(); }
};
// The copy `id` shows, empty() when no picture was chosen for it.
Source source(uint64_t id);
// Its JPEG, from any thread; empty when it cannot be read.
Bytes read(const Source& source);

// Raised by every change: an icon drawn before may be out of date.
unsigned version();
// The files on the SD card changed (a full backup restored): read again.
void reload();

// An icon changed otherwise (its cover from Atlas): version() raised, the
// screens told.
void redraw();

// `id` can take a picture: a game or a homebrew, on a console that shows
// icons (not in applet mode, which spares the memory).
bool can_choose(uint64_t id);
// The sheet of pictures, then the PIN as for any change; `done` once the
// picture chosen (or the title's own icon) can be drawn.
void ask(const GameStat& game, std::function<void()> done = nullptr);
// Back to the title's own icon, the PIN asked too.
void restore(const GameStat& game, std::function<void()> done = nullptr);

}   // namespace game_cover

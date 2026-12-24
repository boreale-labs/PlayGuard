// game_rename — a game's or a homebrew's own name in PlayGuard: chosen on its
// screen in Activity, kept in util/game_names' file, shown by every screen
// that names a title (play_data::game_name, play_data::installed_name) and by
// the exports of what they show. What leaves PlayGuard or is kept as a record
// keeps the title's own name: the console, the forwarders, Home Assistant, the
// change history and the day-by-day log. A homebrew's name is its forwarders'
// together, the ones made again later included, and two homebrews given the
// same name show as one. UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>

#include "util/pctl_ops_c.hpp"

namespace game_rename
{

// The name chosen for `id`, "" none. `own`: the title's own name, by which a
// homebrew's new forwarder is known.
std::string chosen(uint64_t id, const std::string& own = "");
// Raised by every change: what was made with the names before is out of date.
unsigned version();
// The file on the SD card changed (a full backup restored): read again.
void reload();

// `id` can be renamed: a game or a homebrew, not a program of the console's.
bool can_rename(uint64_t id);
// A forwarder, PlayGuard's own included.
bool is_homebrew(uint64_t id);
// `game` and the titles shown with it, each with its own name ("" none known).
std::map<uint64_t, std::string> titles_of(const GameStat& game);
// What `game` is called without the chosen name: its own name, or its
// titles' when homebrews of several names were made one ("a · b").
std::string original(const GameStat& game);

// The keyboard, then the PIN as for any change; `done` once renamed.
void ask(const GameStat& game, std::function<void()> done = nullptr);
// Back to the title's own name, the PIN asked too.
void restore(const GameStat& game, std::function<void()> done = nullptr);

}   // namespace game_rename

// first_read — the reads worth a screen the first time (or once their cache is
// lost): the play data behind Activity and Today (action/play_data) and the
// check of the installed games (action/game_scan). Each says where it is as it
// goes; the main screen shows it with the kit's task screen (a whole screen
// while nothing is in hand yet, a card in a corner otherwise, nothing when it
// is quick). They go on by themselves: nothing waits for either. When both
// run, one is shown at a time, the one that began first.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

#include "activity/task_screen.hpp"
#include "util/task_progress.hpp"

namespace first_read
{

enum class Read
{
    PLAY,    // the play log and the games' names
    GAMES,   // the installed games' check
};

// From the reading thread or the UI's. `known`: the games already in hand from
// an earlier read.
void begin(Read read, size_t known);
// `done` of `total` read, the last one `app_id`, named `name`. From the reading
// thread: its icon is read there, for the screen to show.
void step(Read read, size_t done, size_t total, uint64_t app_id, const std::string& name);
void end(Read read);

// Where it is: not running before its first step, so that a read with
// everything cached is never shown, and while the other one is shown.
task_progress::Progress progress(Read read);

// The watches of both reads, for `screen` to hold.
struct Watches
{
    std::unique_ptr<TaskWatch> play, games;
};
Watches watch(aurore::Activity* screen);

}   // namespace first_read

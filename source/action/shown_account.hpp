// shown_account — whose play time the Activity screens show: every account
// (-1) or one, as an index in play_data::accounts(). The same for the Activity
// tab and the week of the "horizon" main screen (activity/shore_week); the last
// one chosen is remembered for the next run (config's activity_account_last).
// UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "action/play_data.hpp"

namespace shown_account
{

// The one Activity starts on (config's activity_account), once per run.
void start();

int                index();   // -1: every account
const PlayAccount* get();     // nullptr: every account
play_data::Key     key();
// Its figures as the screens show them (play_data::shown); null until read.
std::shared_ptr<const PlayStats> stats();

// Shows this one from now on, remembered.
void choose(int index);

std::string              label(const PlayAccount* account);   // "All accounts", or its name
std::vector<std::string> keys();                              // in play_data::accounts() order

// Asks which period the Activity screens show (config's activity_period,
// remembered for the next run); `done` once another one is chosen.
void pick_period(std::function<void()> done);

}   // namespace shown_account

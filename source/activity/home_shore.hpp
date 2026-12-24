// home_shore — PlayGuard's main screen under the "horizon" appearance: a
// landscape whose shore is the line of the day (boreale-kit's
// view/horizon_home). Today says the play left, when the games were played and
// when play stops, with extra time under it; the week (activity/shore_week) and
// the rules (activity/shore_rules) are the places beside it. The seven sections of
// the settings are a press of + away, each on a screen of its own (activity/tab_screen_activity).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <memory>
#include <string>

#include "action/overview.hpp"
#include "view/horizon_home.hpp"

namespace home_shore
{

constexpr const char* TODAY = "today";

// The place of a tab (ui::tab), opened on the line `row`: "" when it has none, when that line
// is only in the whole tab, or when the tab is hidden in Preferences.
std::string place_of(int position, const std::string& row);

struct Hooks
{
    std::function<void()>     read;         // reads `now` again (overview::read)
    std::function<void()>     read_again;   // the same, then HorizonHome::refresh(): after a change made from it
    std::function<void(bool)> on_place;     // another place is shown: Today, or not
};

// The main screen, which says what `now` holds.
horizon_home::HorizonHome* make(std::shared_ptr<const overview::Reading> now, Hooks hooks);

// The seven sections of the settings in a sheet at the side.
void open_settings();

}   // namespace home_shore

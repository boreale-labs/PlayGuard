// shore_rules — the rules, a place of the "horizon" main screen
// (activity/home_shore): the week's limits in a sentence and as seven arcs on
// the shore, edited there with the stick (view/cadran_week), saved together, and
// under them what else stops play: the bedtime, the end of the time, the age,
// the PIN. The whole Play timer tab is a button away. The changes not saved yet
// are kept while another place is shown.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <memory>

#include "action/overview.hpp"
#include "view/horizon_home.hpp"

namespace shore_rules
{

// The week in it, for a link to it (MainActivity::open_tab), as in the Play timer tab.
constexpr const char* WEEK = "cpt_week";

struct Rules
{
    horizon_home::Place      place;
    std::function<void(int)> on_day;   // the focus on a day (0 = Sunday), the place shown
};

// `on_shown`: its views are being made. `read_again`: after a change.
Rules make(std::shared_ptr<const overview::Reading> now, std::function<void()> on_shown, std::function<void()> read_again);

}   // namespace shore_rules

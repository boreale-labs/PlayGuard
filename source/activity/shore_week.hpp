// shore_week — the week, a place of the "horizon" main screen
// (activity/home_shore): the last seven days as bars on the shore
// (view/shore_bars), for everyone or one account, and beside them the day under
// the focus: what was played, over its limit or not, by game. A on a day goes
// into it, a game opens its own screen; the whole Activity tab is a button away.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <memory>

#include "action/overview.hpp"
#include "view/horizon_home.hpp"

namespace shore_week
{

// `on_shown`: its views are being made. `rules`: the place of the week's limits, on a day
// (0 = Sunday); empty when that place is hidden.
horizon_home::Place place(std::shared_ptr<const overview::Reading> now, std::function<void()> on_shown,
                          std::function<void(int day)> rules);

}   // namespace shore_week

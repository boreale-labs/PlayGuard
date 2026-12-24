// PlayTimerScreen — the short screens behind Play timer's lines, each one a few
// lines (boreale-kit's settings_lines) over the console's timer, read again
// after every change:
//   * Bedtime: the time every day, by day of the week, when play is allowed again;
//   * Extra time: the amounts offered, the usual limit put back by itself;
//   * Advanced: the switch that shows the debug-class actions (the "Time's
//     up" alarm, pausing and resuming the countdown) and, last and apart,
//     removing the limit.
// A line that has no effect now is not there; its setting is kept.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/guarded.hpp>
#include <functional>
#include <memory>
#include <string>

#include "action/settings_rules.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/settings_rows.hpp"

class PlayTimerScreen : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/settings.xml");

    enum class Kind
    {
        BEDTIME,
        EXTRA,
        ADVANCED,
    };
    explicit PlayTimerScreen(Kind which) : kind(which) {}

    void onContentAvailable() override;
    void onResume() override;

    // What Play timer's lines say of a screen: "21:00 → 06:00", "+15 min / +30 min / +1 h".
    static std::string bedtime_says(const PtState& pt);
    static std::string extra_says();

  private:
    Kind    kind;
    PtState pt = {};
    settings_rules::Facts facts;   // what its lines depend on, read with it
    std::unique_ptr<settings_rows::Rows> rows;
    ui::Alive alive = ui::make_alive();

    settings_lines::Lines bedtime_lines();
    settings_lines::Lines extra_lines();
    settings_lines::Lines advanced_lines();
    std::function<bool()> when(settings_rules::Setting s);   // whether it applies now
    void refresh();
    // refresh(), once a flow is over: nothing if the screen is gone by then.
    std::function<void()> refresher() { return ui::guarded(this->alive, [this]() { this->refresh(); }); }
    void remove_limit();

    AURORE_BIND(aurore::Box, root, "set_root");
};

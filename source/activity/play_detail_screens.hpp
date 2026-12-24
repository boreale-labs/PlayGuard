// PlaySummaryScreen, PlayHoursScreen — what is behind the Activity tab's
// figures, a screen each: the last seven days as bars with the figures over
// the period (chosen there too), and the week hour by hour with its
// sessions. Of the account the tab shows (action/shown_account), read again
// when play_data has a new read. Read-only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/guarded.hpp>

#include "util/pctl_ops_c.hpp"
#include "view/play_days.hpp"
#include "view/play_hours.hpp"

// Their common part: filled when opened, then at each new read while on top.
class PlayDetailScreen : public aurore::Activity
{
  public:
    ~PlayDetailScreen() override;
    void onResume() override;

  protected:
    void start(const std::string& title);   // from onContentAvailable()
    virtual void fill() = 0;

  private:
    int  listener = 0;       // play_data::listen id
    bool stale    = false;   // a read arrived under another screen
    ui::Alive alive = ui::make_alive();
};

class PlaySummaryScreen : public PlayDetailScreen
{
  public:
    CONTENT_FROM_XML_RES("activity/play_summary.xml");
    void onContentAvailable() override;

  private:
    PtState pt = {};   // the limits drawn on the bars, as the screen opened
    void fill() override;

    AURORE_BIND(PlayDaysView,       days,        "ps_days");
    AURORE_BIND(aurore::DetailCell, period,      "ps_period");
    AURORE_BIND(aurore::DetailCell, per_day,     "ps_per_day");
    AURORE_BIND(aurore::DetailCell, top,         "ps_top");
    AURORE_BIND(aurore::DetailCell, days_played, "ps_days_played");
    AURORE_BIND(aurore::DetailCell, busiest,     "ps_busiest");
    AURORE_BIND(aurore::DetailCell, session,     "ps_session");
    AURORE_BIND(aurore::Label,      none,        "ps_none");
};

class PlayHoursScreen : public PlayDetailScreen
{
  public:
    CONTENT_FROM_XML_RES("activity/play_hours.xml");
    void onContentAvailable() override;

  private:
    void fill() override;

    AURORE_BIND(PlayHoursView,      hours,      "ph_hours");
    AURORE_BIND(aurore::DetailCell, sessions,   "ph_sessions");
    AURORE_BIND(aurore::DetailCell, longest,    "ph_longest");
    AURORE_BIND(aurore::DetailCell, busy_hours, "ph_busy_hours");
    AURORE_BIND(aurore::DetailCell, late,       "ph_late");
};

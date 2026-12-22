// GameSessionsActivity — one game's sessions, from its screen in Activity:
// how many and their average length, the longest, the time by day of the week
// as bars, then the newest ones (when, how long, and whose when every
// account's are shown). Read from the console's play log when the screen
// opens (action/game_sessions_flow), which says how far it got.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <memory>
#include <string>

#include "action/play_data.hpp"
#include "util/game_sessions.hpp"
#include "view/play_days.hpp"

class GameSessionsActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/game_sessions.xml");

    // `account`: whose sessions, "" everyone's.
    GameSessionsActivity(uint64_t id, std::string name, play_data::Key account);

    void onContentAvailable() override;

  private:
    void show(Result rc, const std::shared_ptr<const game_sessions::Sessions>& found);
    void add_latest(const std::shared_ptr<const game_sessions::Sessions>& found, size_t from);

    uint64_t       id;
    std::string    name;
    play_data::Key account;
    std::shared_ptr<bool> alive = std::make_shared<bool>(true);   // the reading stops with it

    AURORE_BIND(aurore::Label,      title,    "gss_title");
    AURORE_BIND(aurore::Box,        progress, "gss_progress");
    AURORE_BIND(aurore::Label,      loading,  "gss_loading");
    AURORE_BIND(aurore::Label,      status,   "gss_status");
    AURORE_BIND(aurore::DetailCell, sessions, "gss_sessions");
    AURORE_BIND(aurore::DetailCell, longest,  "gss_longest");
    AURORE_BIND(aurore::Header,     weekdays_header, "gss_weekdays_header");
    AURORE_BIND(PlayDaysView,       weekdays, "gss_weekdays");
    AURORE_BIND(aurore::Header,     latest_header, "gss_latest_header");
    AURORE_BIND(aurore::Box,        latest,   "gss_latest");
    AURORE_BIND(aurore::Label,      note,     "gss_note");
};

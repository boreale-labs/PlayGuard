// GameListActivity — a game's figures behind a line of its screen
// (activity/game_activity): the months, or the user accounts. A title, one line
// a figure, and a note when there is none. Read-only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <string>
#include <utility>
#include <vector>

class GameListActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/settings.xml");

    using Lines = std::vector<std::pair<std::string, std::string>>;   // what, how long
    GameListActivity(std::string what, std::string game, Lines figures, std::string why_none)
        : title(std::move(what)), name(std::move(game)), lines(std::move(figures)), note(std::move(why_none)) {}

    void onContentAvailable() override;

  private:
    std::string title, name;
    Lines       lines;
    std::string note;

    AURORE_BIND(aurore::Box, root, "set_root");
};

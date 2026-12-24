// GameLookActivity — a game's screen › Name and picture: the name PlayGuard
// shows for it (action/game_rename) and its picture (action/game_cover), each
// with its own to go back to once another was chosen. PlayGuard's alone: the
// HOME menu keeps the game's.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/ui/guarded.hpp>
#include <memory>

#include "util/pctl_ops_c.hpp"

class GameLookActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/game_look.xml");

    explicit GameLookActivity(const GameStat& shown) : game(shown) {}

    void onContentAvailable() override;

  private:
    void show_name();
    void show_picture();

    GameStat game;
    std::unique_ptr<cadran::List> dressed;
    ui::Alive alive = ui::make_alive();

    AURORE_BIND(aurore::Image,      icon,     "gl_icon");
    AURORE_BIND(aurore::Label,      name,     "gl_name");
    AURORE_BIND(aurore::DetailCell, rename,   "gl_rename");
    AURORE_BIND(aurore::DetailCell, restore,  "gl_restore");
    AURORE_BIND(aurore::Label,      rename_note, "gl_rename_note");
    AURORE_BIND(aurore::DetailCell, picture,  "gl_picture");
    AURORE_BIND(aurore::DetailCell, picture_restore, "gl_picture_restore");
    AURORE_BIND(aurore::Label,      picture_note, "gl_picture_note");
};

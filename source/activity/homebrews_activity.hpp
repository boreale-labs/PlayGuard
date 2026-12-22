// HomebrewsActivity — who plays each homebrew (action/homebrews): the console
// opens no user account in one, so its play time is in no account's figures.
// One line per homebrew played, most played first, with its time and the
// account it was given to; A asks who plays it. A homebrew that asks for its
// account itself is left out (its time has one already): checked in the
// background when the screen opens.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <memory>
#include <vector>

#include "action/homebrews.hpp"
#include "view/game_cell.hpp"

class HomebrewsActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/homebrews.xml");

    void onContentAvailable() override;
    ~HomebrewsActivity() override;

  private:
    struct Line
    {
        uint64_t  id = 0;
        uint64_t  total_s = 0;
        GameCell* cell = nullptr;
    };
    std::vector<Line> lines;
    int listener = 0;   // play_data::listen(): one was given to another account
    std::shared_ptr<bool> alive = std::make_shared<bool>(true);

    void build(const std::vector<homebrews::Item>& items);
    // Each line's time and account.
    void fill();
    void show_icons();

    AURORE_BIND(aurore::Label, intro,    "hb_intro");
    AURORE_BIND(aurore::Box,   progress, "hb_progress");
    AURORE_BIND(aurore::Box,   list,     "hb_list");
    AURORE_BIND(aurore::Label, empty,    "hb_empty");
    AURORE_BIND(aurore::Label, note,     "hb_note");
};

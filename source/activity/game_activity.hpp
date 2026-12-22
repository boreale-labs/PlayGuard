// GameActivity — one game of the Activity tab on its own screen: icon and
// name, the last seven days as bars, today / 7 days / all time, launches,
// first and last play, its age rating (and whether the level in force blocks
// it), and the all-time play time of each user account (read in the
// background when the screen opens: a few requests for this game only), with
// the time no account holds. Its sessions have a screen of their own
// (activity/game_sessions_activity). Its name can be changed for PlayGuard's
// screens (action/game_rename), its picture too (action/game_cover), and a
// homebrew says who plays it, and asks
// (action/homebrews).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <memory>
#include <vector>

#include "action/play_data.hpp"
#include "util/activity_history.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/play_days.hpp"

class GameActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/game.xml");

    // `stats` is the Activity tab's read (for the weekday names and whether
    // the 7-day figures are meaningful); `icon` may be empty. `account`: whose
    // figures `game` holds, "" every account's (the time no account holds can
    // then be told).
    // `history`: the dated archive's figures for the same accounts (the months
    // and what imports gave), null until it was read.
    GameActivity(GameStat game, std::shared_ptr<const PlayStats> stats, std::vector<unsigned char> icon,
                 play_data::Key account, std::shared_ptr<const activity_history::History> history = nullptr);

    void onContentAvailable() override;
    ~GameActivity() override;

  private:
    // The accounts' figures, once read (an error `accounts_rc` when there are none).
    void show_accounts();
    void show_months();
    // Who plays it: a homebrew no account has a figure for, on a console with
    // accounts to choose from.
    void show_owner();
    // Its name, chosen or its own, and the lines to change it (action/game_rename).
    void show_name();

    // Its picture, chosen or its own icon, and the lines to change it (action/game_cover).
    void show_picture();

    GameStat game;
    std::shared_ptr<const PlayStats> stats;
    std::shared_ptr<const activity_history::History> history;
    std::vector<unsigned char> icon_bytes;
    play_data::Key account;
    bool every_account;
    bool no_account = false;   // the console has no account's figure for it
    std::vector<AccountPlay> by_account;
    Result accounts_rc = 0;
    bool rename_ready = false;  // the lines that rename it have their actions
    bool picture_ready = false; // those of its picture too, and
    int  picture_listener = 0;  // its cover from Atlas followed (play_data::listen)
    bool owner_ready = false;   // the line asking who plays it is up
    int  listener = 0;          // play_data::listen(): who plays it changed
    std::shared_ptr<bool> alive = std::make_shared<bool>(true);   // guards the accounts' read

    AURORE_BIND(aurore::Image,      icon,     "ga_icon");
    AURORE_BIND(aurore::Label,      name,     "ga_name");
    AURORE_BIND(aurore::DetailCell, owner,    "ga_owner");
    AURORE_BIND(aurore::DetailCell, rename,   "ga_rename");
    AURORE_BIND(aurore::DetailCell, restore,  "ga_restore");
    AURORE_BIND(aurore::Label,      rename_note, "ga_rename_note");
    AURORE_BIND(aurore::DetailCell, picture,  "ga_picture");
    AURORE_BIND(aurore::DetailCell, picture_restore, "ga_picture_restore");
    AURORE_BIND(aurore::Label,      picture_note, "ga_picture_note");
    AURORE_BIND(PlayDaysView,     days,     "ga_days");
    AURORE_BIND(aurore::DetailCell, today,    "ga_today");
    AURORE_BIND(aurore::DetailCell, week,     "ga_week");
    AURORE_BIND(aurore::DetailCell, total,    "ga_total");
    AURORE_BIND(aurore::DetailCell, launches, "ga_launches");
    AURORE_BIND(aurore::DetailCell, first,    "ga_first");
    AURORE_BIND(aurore::DetailCell, last,     "ga_last");
    AURORE_BIND(aurore::DetailCell, sessions, "ga_sessions");
    AURORE_BIND(aurore::DetailCell, rating,   "ga_rating");
    AURORE_BIND(aurore::Header,     months_header, "ga_months_header");
    AURORE_BIND(aurore::Box,        months,   "ga_months");
    AURORE_BIND(aurore::Header,     accounts_header, "ga_accounts_header");
    AURORE_BIND(aurore::Box,        accounts, "ga_accounts");
    AURORE_BIND(aurore::Label,      accounts_note, "ga_accounts_note");
};

// GameActivity — one game of the Activity tab on its own screen: icon and
// name, when it was played, its launches, its age rating (and whether the level
// in force blocks it); the last seven days as bars, today / 7 days / all time.
// Then a line for each thing behind it, a screen each: its sessions
// (activity/game_sessions_activity), the months of the archive, the all-time
// play time of each user account (read in the background when the screen opens:
// a few requests for this game only) with the time no account holds, and its
// name and picture in PlayGuard (activity/game_look_activity). A homebrew says
// who plays it, and asks (action/homebrews).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/view/cadran_digits.hpp>
#include <memory>
#include <string>
#include <vector>

#include "action/play_data.hpp"
#include "activity/game_list_activity.hpp"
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
    void onResume() override;
    ~GameActivity() override;

  private:
    // The accounts' figures, or why there are none.
    struct Accounts
    {
        GameListActivity::Lines lines;
        std::string note;
    };
    Accounts accounts_figures() const;
    void show_accounts();
    GameListActivity::Lines months() const;
    // Who plays it: a homebrew no account has a figure for, on a console with
    // accounts to choose from.
    void show_owner();
    void show_look();
    void show_played();

    GameStat game;
    std::shared_ptr<const PlayStats> stats;
    std::shared_ptr<const activity_history::History> history;
    std::vector<unsigned char> icon_bytes;
    play_data::Key account;
    bool every_account;
    bool no_account = false;   // the console has no account's figure for it
    std::vector<AccountPlay> by_account;
    Result accounts_rc = 0;
    bool accounts_read = false; // or failed: by_account and accounts_rc say which
    bool look_opened = false;   // its name and picture may have changed under the screen open now
    GameListActivity::Lines month_list;
    std::unique_ptr<cadran::List> dressed;
    bool owner_ready = false;   // the line asking who plays it is up
    int  listener = 0;          // play_data::listen(): who plays it changed
    std::shared_ptr<bool> alive = std::make_shared<bool>(true);   // guards the accounts' read

    AURORE_BIND(aurore::Image,      icon,     "ga_icon");
    AURORE_BIND(aurore::Label,      name,     "ga_name");
    AURORE_BIND(aurore::DetailCell, owner,    "ga_owner");
    AURORE_BIND(aurore::Label,      last,     "ga_last");
    AURORE_BIND(aurore::Label,      first,    "ga_first");
    AURORE_BIND(aurore::Label,      rating,   "ga_rating");
    AURORE_BIND(aurore::Label,      installer, "ga_installer");
    AURORE_BIND(PlayDaysView,       days,     "ga_days");
    AURORE_BIND(CadranDigits,       today,    "ga_today");
    AURORE_BIND(CadranDigits,       week,     "ga_week");
    AURORE_BIND(CadranDigits,       total,    "ga_total");
    AURORE_BIND(aurore::Label,      total_sub, "ga_total_sub");
    AURORE_BIND(aurore::DetailCell, sessions, "ga_sessions");
    AURORE_BIND(aurore::DetailCell, months_cell, "ga_months");
    AURORE_BIND(aurore::DetailCell, accounts, "ga_accounts");
    AURORE_BIND(aurore::DetailCell, look,     "ga_look");
};

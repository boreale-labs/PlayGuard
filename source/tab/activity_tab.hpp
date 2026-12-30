// ActivityTab — the accounts as chips, the period and the export / share, three
// figures (today, the last seven days with their bars, all time) from the
// console's play data, the four games most played over the period as cards
// with their week as a sparkline (A: the game's own screen). Under them the
// ways in: every game of the period (activity/games_activity: a list or
// covers), the days and the figures over the period, and when the week was
// played (activity/play_detail_screens). The export / share chip writes to
// the SD card (CSV, JSON, XLSX or PDF) or shows the week as a QR code. Read-only, so also in read-only
// mode. The data comes from play_data (read off the main thread, shared with
// Today, and kept on the SD card for the next run): what is known
// shows at once, and is read again in the background when over a minute old,
// without a spinner; Ⓧ reads it again with one. It starts on the account shown last,
// or one chosen under "Account by default" (config's activity_account). A
// user account new to PlayGuard is flagged under the account filter
// (action/outside_watch). "Who plays the homebrews" gives each homebrew to an
// account (activity/homebrews_activity): the console tells none for them.
// With consoles linked, the chip before the period chooses whose play time:
// this console (all of the above), every linked console, one of them or one
// person (tab/activity_group).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <chrono>
#include <memory>
#include <vector>

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/view/cadran_digits.hpp>

#include "tab/activity_group.hpp"
#include "tab/tab_base.hpp"
#include "util/activity_summary.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/waiting_image.hpp"

class ActivityTab : public TabBase
{
  public:
    ActivityTab();
    ~ActivityTab() override;
    static aurore::View* create();

    // Asks for a format, then writes every game of `data` (most played over
    // `period` first) to the exports folder; `account` says whose figures
    // they are (nullptr: every account).
    static void export_stats(std::shared_ptr<const PlayStats> data, int period, const PlayAccount* account);
    // Asks for a format, then writes the day-by-day history kept on the SD
    // card (util/activity_archive), all of it.
    static void export_journal();

  protected:
    void refresh() override;

  private:
    enum Period { Today = 0, Week = 1, AllTime = 2, Month = 3, Year = 4, History = 5 };   // as activity_summary's
    int period = Week;
    // The dated archive's side of the shown account (Year, History, imports),
    // and its games that the read has not: the cards may point into `extra`.
    std::shared_ptr<const activity_history::History> history;
    activity_summary::Extra extra;
    std::shared_ptr<const PlayStats> kept;   // the figures on screen
    // A game card: its icon, name, time today and over the period, its week.
    struct Card
    {
        uint64_t      app_id = 0;
        const GameStat* game = nullptr;   // in the read, or in `extra`
        aurore::Box*    box    = nullptr;
        WaitingImage*   icon   = nullptr;
        aurore::Label*  name   = nullptr;
        CadranDigits* today  = nullptr;
        aurore::Label*  rest   = nullptr;
        aurore::Box*    grew_row = nullptr; // the game played most more than the week before: ▲ and how much
        aurore::Label*  grew   = nullptr;
        aurore::Box*    bars[7] = {};
    };
    cadran::List list;
    std::vector<aurore::Box*> chips;   // every account, then each one
    std::vector<Card> cards;
    // Nothing played over the period: why, and all time when it has some.
    cadran::kit::Empty empty;
    aurore::Box* see_all = nullptr;

    // Shows this account (-1: every account), remembered for the next run
    // when Activity starts on the last one shown; its data read again when
    // over a minute old.
    void show_account(int account);
    // The account shown (-1: every account) and its data (nullptr: not read yet).
    static int shown_account();
    static std::shared_ptr<const PlayStats> shown_data();
    // The screen again from the data at hand (a read arrived, a choice changed).
    void rebuild();
    // The console's play-timer state, for today's limit: read when
    // the tab is made (each time the sidebar reaches it, so after a change on
    // another screen), on Ⓧ and once a minute, not at every rebuild (a pctl
    // session and about ten requests on the UI thread).
    const PtState& play_timer();

    // Reads the data again. `shown`: with the spinner, even over a list (Ⓧ);
    // otherwise only when there is nothing to show yet.
    void fetch(bool shown);
    // rebuild()'s line under the ways in: why there is nothing, or what could
    // not be read.
    void show_status(const PlayStats& s, bool none_played);
    void export_to_sd() const;
    void choose_period();
    void build_cards();
    void build_chips();
    // The top: the chips, the three figures and the game cards.
    void show_top();
    void show_icons();
    // With consoles linked: the chip, and what is in sight for the scope
    // chosen (this console's figures, or the group's).
    bool group_scope() const;
    void apply_scope();
    void choose_scope();
    void set_scope(const std::string& scope);
    // Reads the group again (and, for a person of this console, that account's
    // figures, so that its games are told).
    void fetch_group();
    std::unique_ptr<ActivityGroupPanel> group;

    int listener = 0;                                 // play_data::listen id
    // Data arrived while another screen (a game's own screen, All games, a
    // dialog) was on top, or All games changed the period: the tab is rebuilt
    // once it is back.
    bool stale = false;
    bool spinner = false;   // Ⓧ pressed: the spinner stays until its read ends
    PtState pt = {};
    bool pt_read = false;
    std::chrono::steady_clock::time_point pt_at;

    AURORE_BIND(aurore::DetailCell, account_default, "ac_account_default");
    AURORE_BIND(aurore::Label,      new_account, "ac_new_account");
    AURORE_BIND(aurore::DetailCell, games,       "ac_games");
    AURORE_BIND(aurore::DetailCell, summary,     "ac_summary");
    AURORE_BIND(aurore::DetailCell, hours,       "ac_hours");
    AURORE_BIND(aurore::DetailCell, homebrews,   "ac_homebrews");
    AURORE_BIND(aurore::Box,        progress,    "ac_progress");
    AURORE_BIND(aurore::Label,      capped,      "ac_capped");
    AURORE_BIND(aurore::Label,      status,      "ac_status");
    AURORE_BIND(aurore::Label,      note,        "ac_note");
    AURORE_BIND(aurore::Box,        accounts_row, "ac_accounts");
    AURORE_BIND(aurore::Box,        period_chip,  "ac_period");
    AURORE_BIND(aurore::Label,      period_label, "ac_period_label");
    AURORE_BIND(aurore::Box,        import_chip,  "ac_import");
    AURORE_BIND(aurore::Box,        scope_chip,   "ac_scope");
    AURORE_BIND(aurore::Label,      scope_label,  "ac_scope_label");
    AURORE_BIND(aurore::Box,        local_box,    "ac_local");
    AURORE_BIND(aurore::Box,        group_box,    "ac_group");
    AURORE_BIND(aurore::Box,        export_chip,  "ac_export");
    AURORE_BIND(aurore::Label,      games_title,  "ac_games_title");
    AURORE_BIND(CadranDigits,     today_value,  "ac_today");
    AURORE_BIND(aurore::Label,      today_sub,    "ac_today_sub");
    AURORE_BIND(CadranDigits,     week_value,   "ac_week");
    AURORE_BIND(aurore::Label,      week_sub,     "ac_week_sub");
    AURORE_BIND(aurore::Label,      week_trend,   "ac_week_trend");
    AURORE_BIND(aurore::Box,        week_trend_row, "ac_week_trend_row");
    AURORE_BIND(CadranIcon,       week_trend_icon, "ac_week_trend_icon");
    AURORE_BIND(aurore::Box,        week_bars,    "ac_week_bars");
    AURORE_BIND(CadranDigits,     total_value,  "ac_total");
    AURORE_BIND(aurore::Label,      total_sub,    "ac_total_sub");
    AURORE_BIND(aurore::Box,        games_grid,   "ac_cards");
    AURORE_BIND(aurore::Label,      games_note,   "ac_games_note");
};

// MainActivity — root screen: a TabFrame (sidebar of tabs) described in
// resources/xml/activity/main.xml. The tabs live in source/tab/. Under the
// "mosaique" appearance, large tiles instead (activity/home_tiles), each
// opening its tab on a screen of its own (activity/tab_screen_activity).
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <memory>
#include <string>

#include <aurore.hpp>

#include <aurore/cadran/ui/guarded.hpp>

#include "action/overview.hpp"
#include "action/sidebar_logic.hpp"
#include "util/config.hpp"

namespace mosaic_home
{
class MosaicHome;
}

class MainActivity : public aurore::Activity
{
  public:
    // The sidebar as the kit's sidebar_logic takes it: the tabs that may be
    // hidden, and Today, where PlayGuard opens when the chosen one is.
    static constexpr sidebar_logic::Tabs SIDEBAR{ config::HIDEABLE_TABS, "dashboard" };

    // activity/main.xml, or the tiles.
    aurore::View* createContentView() override;

    void onContentAvailable() override;
    void onResume() override;

    ~MainActivity() override;

    // "PlayGuard", and the header's pill again (temporarily unlocked and
    // read-only say so on every tab: view/title_state).
    void update_title();

    // Shows tab `position` (ui::tab) and focuses its content: the view
    // with id `row` when given and shown, else its first one. In tiles, the
    // tab's own screen; ui::tab::home stays on the tiles.
    void open_tab(int position, const std::string& row = "");

    // The main screen is in tiles, and is the screen on top.
    static bool tiles_on_top();
    // The tiles read the console again, when they are the screen on top.
    static void refresh_tiles();

    // Preferences › Tabs in the sidebar: shows or hides the sidebar's tabs as
    // config hidden_tabs says, at once (the tiles: once back on them); nothing
    // when no main screen is open.
    static void apply_hidden_tabs();

    // Preferences › Start on the child screen: the first screen is this one
    // with the child screen over it (the parent comes in with the PIN, Ⓐ
    // there). Called before the screen is pushed; `open_child_if_asked` after.
    static void start_on_child();
    static void open_child_if_asked();

    // Quits (the closing screen first when a lock at exit was asked for:
    // the last frame the console keeps is that one, not PlayGuard's) and, on
    // the child screen, offers to turn parental controls back on, if they are
    // still temporarily unlocked, as the child screen is shown.
    static void quit();
    static void offer_relock();

    // Quits, but first asks to lock again when parental controls are still
    // temporarily unlocked (B twice on the sidebar, the child screen's B).
    static void quit_or_relock();

  private:
    // The tiles, and what they say; null with the sidebar.
    mosaic_home::MosaicHome*           tiles = nullptr;
    std::shared_ptr<overview::Reading> reading;
    aurore::RepeatingTimer             tiles_timer;
    int                                play_listener = 0;
    bool                               tiles_stale   = false;   // tabs hidden or shown meanwhile
    void start_tiles();
    void read_tiles();
    void remake_tiles();

    // Midnight while the app is open: what start-up does for a new day
    // (extra time from the day before) is done then too.
    aurore::RepeatingTimer day_timer;
    std::string day;

    // The notification bell: Y opens its list, the footer says how many
    // entries are to do; the state behind it read again every minute.
    aurore::RepeatingTimer notice_timer;
    int notice_listener = 0;

    // The checks of start-up, one per frame once the screen is drawn.
    void start_steps();
    // Start-up on the child screen: the steps wait for the parent (their
    // screens are not for the child), and run when this one is back on top.
    bool steps_waiting = false;
    ui::Alive alive = ui::make_alive();
};

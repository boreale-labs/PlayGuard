// ConnectionsTab — what PlayGuard talks to, a line each, its state at the end:
// Home Assistant (activity/sync_activity, over MQTT), the Lantern server
// (boreale-kit's screen, action/server_screen), the components (boreale-kit's screen: the
// Boréale agent, the recovery module) and the other Boréale homebrews on the
// console, each with its version; Ⓐ on one closes PlayGuard and starts it
// (hbloader's next load), or says to open it from the homebrew menu when it
// cannot be started from here (an applet, no .nro known).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>
#include <functional>
#include <vector>

#include "action/boreale_apps_logic.hpp"
#include "tab/tab_base.hpp"
#include "util/refresh_gate.hpp"
#include "view/settings_rows.hpp"

class ConnectionsTab : public TabBase
{
  public:
    ConnectionsTab();
    static aurore::View* create();

    // At start-up, on a task of its own: reads the homebrews' list (the SD
    // card's /config/boreale/apps, a tenth of a second when cold), so that the
    // tab's first refresh copies it instead of reading it on the UI thread.
    // Used once, within half a minute; later refreshes read it as before (warm).
    static void prefetch_apps(std::function<void()> done);

  protected:
    void refresh() override;

  private:
    std::vector<boreale_apps_logic::App> others;   // without PlayGuard
    cadran::List        list;
    settings_rows::Rows rows;
    RefreshGate         sd_gate;   // the refreshes that read the SD card

    settings_lines::Lines menu();
    void read_homebrews();
    void show_link();
    void show_components();
    std::function<void()> server_changed();
    // A line's value, in amber when there is something to do about it.
    void say(const char* row, const std::string& value, const char* color);
};

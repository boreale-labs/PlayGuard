// ConnectionsTab — what PlayGuard talks to: Remote access (the MQTT / Home
// Assistant link), the Lantern server (its messages, the encrypted backups it
// keeps, what this console shares with it), the components (boreale-kit's
// screen: the Boréale agent, the recovery module) and the homebrews installed on the
// console, listed: PlayGuard first, each with its version; Ⓐ on another one
// closes PlayGuard and starts it (hbloader's next load), or says to open it
// from the homebrew menu when it cannot be started from here (an applet, no
// .nro known).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>

#include "util/refresh_gate.hpp"
#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/boreale_apps_logic.hpp"
#include "tab/tab_base.hpp"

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
    cadran::List list;
    RefreshGate sd_gate;   // the refreshes that read the SD card
    std::string seen;   // what the homebrews list shows: built again when it changes

    aurore::DetailCell* homebrew_cell(const boreale_apps_logic::App& app);
    void refresh_homebrews();
    void show_server();
    std::function<void()> server_changed();
    AURORE_BIND(aurore::DetailCell, remote,      "bh_remote");
    AURORE_BIND(aurore::DetailCell, server,         "bh_server");
    AURORE_BIND(aurore::DetailCell, server_messages, "bh_server_messages");
    AURORE_BIND(aurore::DetailCell, server_backups, "bh_server_backups");
    AURORE_BIND(aurore::DetailCell, server_sharing, "bh_server_sharing");
    AURORE_BIND(aurore::Label,      server_note,    "bh_server_note");
    AURORE_BIND(aurore::DetailCell, components,  "bh_components");
    AURORE_BIND(aurore::Box,        homebrews,   "bh_list");
};

// ProtectionTab — what children may open: the age restrictions (a screen of
// their own, tab/restrictions_tab), the PIN and the companion phone app as
// tiles, then blocking all games, the temporary unlock, protecting PlayGuard
// and the homebrew menu (a line to Forwarders), delete everything.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>

#include "tab/tab_base.hpp"

class ProtectionTab : public TabBase
{
  public:
    ProtectionTab();
    static aurore::View* create();
    void willAppear(bool resetState = false) override;

  protected:
    void refresh() override;

  private:
    cadran::List list;
    // The homebrew menu's lock, read from the SD card when the tab appears
    // (back from Forwarders too), not at each 5 s refresh.
    bool hbmenu_locked = false;
    AURORE_BIND(aurore::DetailCell, ages,           "sc_ages");
    AURORE_BIND(aurore::DetailCell, pin,            "sc_pin");
    AURORE_BIND(aurore::DetailCell, companion,      "sc_companion");
    AURORE_BIND(aurore::DetailCell, hbmenu_lock,    "sc_hbmenu_lock");
    AURORE_BIND(aurore::DetailCell, forwarders,     "sc_forwarders");
    AURORE_BIND(aurore::Header,     actions_header, "sc_actions_header");
    AURORE_BIND(aurore::BooleanCell, console_lock_cell, "sc_console_lock");
    AURORE_BIND(aurore::DetailCell, unlock,         "sc_unlock");
    AURORE_BIND(aurore::BooleanCell, auto_relock,   "sc_auto_relock");
    AURORE_BIND(aurore::Header,     danger_header,  "sc_danger_header");
    AURORE_BIND(aurore::DetailCell, del,            "sc_delete");
};

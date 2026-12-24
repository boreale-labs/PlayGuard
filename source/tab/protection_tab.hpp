// ProtectionTab — what children may open, one line each: the age restrictions
// (tab/restrictions_tab), the PIN (activity/pin_activity), blocking all games,
// the protected homebrew (activity/forwarders_activity), the phone app while
// it is linked, the temporary unlock, and Advanced
// (activity/protection_screens). A line opens its short screen; what does not
// apply now is not shown.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/settings_rules.hpp"
#include "tab/tab_base.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/settings_rows.hpp"

class ProtectionTab : public TabBase
{
  public:
    ProtectionTab();
    static aurore::View* create();
    void willAppear(bool resetState = false) override;

  protected:
    void refresh() override;

  private:
    // The homebrew menu's lock, read from the SD card when the tab appears
    // (back from its screen too), not at each 5 s refresh.
    bool                  hbmenu_locked = false;
    PctlStatus            st = {};   // what the last refresh read
    settings_rules::Facts facts;     // what the lines depend on, read with it
    cadran::List          list;
    settings_rows::Rows   rows;

    settings_lines::Lines lines();
    void unlock_now();
};

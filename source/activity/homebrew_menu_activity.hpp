// HomebrewMenuActivity — Protection › Protected homebrew › Homebrew menu: a
// card first, the menu locked or open, its ways back, what opens it without the
// PIN, the rescue module (A: each a press away, and the forwarders made again);
// then its lock (action/hbmenu_lock.hpp), every homebrew protected in one go,
// the check of what Atmosphère reads, and the rescue sheet.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>
#include <functional>
#include <memory>
#include <vector>

#include "action/forwarders_logic.hpp"

class HomebrewMenuActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/homebrew_menu.xml");

    void onContentAvailable() override;

  private:
    std::vector<forwarders_logic::Row> homebrews;   // as last read
    std::unique_ptr<cadran::List> dressed;
    std::shared_ptr<bool> alive = std::make_shared<bool>(true);

    // Everything read again: the card and the lines.
    void refresh();
    std::function<void(bool)> then_refresh();
    // A on the card: what it says, each a press away.
    void fixes();

    AURORE_BIND(aurore::Box,        summary,     "hm_summary");
    AURORE_BIND(aurore::DetailCell, lock_cell,   "hm_lock");
    AURORE_BIND(aurore::DetailCell, protect_all, "hm_protect_all");
    AURORE_BIND(aurore::DetailCell, check_cell,  "hm_check");
    AURORE_BIND(aurore::DetailCell, rescue_cell, "hm_rescue");
};

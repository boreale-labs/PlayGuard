// ConsoleTab — the console PlayGuard runs on, a line each: the versions it runs
// (firmware, Atmosphère, hekate, sys-patch), the installed games check, and
// the information about it (compatibility, storage, serial number, game
// patches). The first and the last open a short screen
// (activity/console_screens).
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>

#include "tab/tab_base.hpp"
#include "view/settings_rows.hpp"

class ConsoleTab : public TabBase
{
  public:
    ConsoleTab();
    static aurore::View* create();

  protected:
    void refresh() override;

  private:
    cadran::List        list;
    settings_rows::Rows rows;
};

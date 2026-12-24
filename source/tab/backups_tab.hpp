// BackupsTab — the settings backups and what PlayGuard changed, a line each:
// the changes, a backup saved now (the last one's day at the end), one
// restored, the full backup (a short screen: saved in one file, restored from
// it) and how many are kept. The encrypted ones a Lantern server keeps are
// with the server (activity/lantern_server_activity).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>

#include "tab/tab_base.hpp"
#include "view/settings_rows.hpp"

class BackupsTab : public TabBase
{
  public:
    BackupsTab();
    static aurore::View* create();

  protected:
    void refresh() override;

  private:
    cadran::List        list;
    settings_rows::Rows rows;

    settings_lines::Lines menu();
};

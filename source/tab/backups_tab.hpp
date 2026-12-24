// BackupsTab — the settings backups and what PlayGuard changed: how many
// changes are recorded and the last backup as tiles, then the backups'
// actions, the settings' and the full one. The encrypted ones a Lantern server
// keeps are with the server (tab/connections_tab).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>

#include "tab/tab_base.hpp"

class BackupsTab : public TabBase
{
  public:
    BackupsTab();
    static aurore::View* create();

  protected:
    void refresh() override;

  private:
    cadran::List list;
    AURORE_BIND(aurore::DetailCell, changes,        "hs_changes");
    AURORE_BIND(aurore::DetailCell, last_backup,    "hs_last_backup");
    AURORE_BIND(aurore::DetailCell, backup_save,    "hs_backup_save");
    AURORE_BIND(aurore::DetailCell, backup_restore, "hs_backup_restore");
    AURORE_BIND(aurore::DetailCell, backup_keep,    "hs_backup_keep");
    AURORE_BIND(aurore::DetailCell, full_save,      "hs_full_save");
    AURORE_BIND(aurore::DetailCell, full_restore,   "hs_full_restore");
};

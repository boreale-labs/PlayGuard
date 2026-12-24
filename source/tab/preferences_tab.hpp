// PreferencesTab — how PlayGuard itself looks and behaves, as a menu of short screens
// (boreale-kit's activity/prefs_screens): Appearance, Language and calendar, Text size,
// At start-up, Controllers and sleep, Notifications, and Sidebar under a look that has
// one. PlayGuard gives its own lines: the week's first day, what it opens on, the kinds
// of notifications and the sidebar's tabs. A setting that shapes one feature lives in
// that feature's tab; "Logs and reports" is in Help and about › Help & diagnostics (HelpTab).
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>

#include "tab/tab_base.hpp"
#include "view/settings_rows.hpp"

class PreferencesTab : public TabBase
{
  public:
    PreferencesTab();
    static aurore::View* create();

  protected:
    void refresh() override;

  private:
    cadran::List        list;
    settings_rows::Rows rows;
};

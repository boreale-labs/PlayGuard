// HelpTab — Help and about › Help & diagnostics, a screen of its own: first steps,
// sending a report online, and the diagnostic report (export, and the GitHub
// account it is sent with, shown once signed in), then "Logs and reports", a
// short screen of its own (boreale-kit). What is for developers is
// in DevTab (Help and about › Developer).
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <memory>

#include "tab/tab_base.hpp"
#include "view/help_rows.hpp"
#include "view/settings_rows.hpp"

class HelpTab : public TabBase
{
  public:
    HelpTab();

  protected:
    void refresh() override;

  private:
    AURORE_BIND(aurore::Box, column, "hp_column");
    help_rows::Rows rows;   // boreale-kit's lines
    std::unique_ptr<settings_rows::Rows> logs;   // the line of Logs and reports
};

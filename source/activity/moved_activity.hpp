// MovedActivity — once after an update that moved settings: each section, and
// the settings a parent used to find elsewhere that are in it now. Only the ones
// moved since the layout they were last told about (config::Config::screens_seen),
// by the names the screens give them, so a rename is followed.
// Among the first screens of an update (action/start_path).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>

class MovedActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/moved.xml");

    // Whether it is still to be told, and can be kept as told.
    static bool wanted_at_start();

    void onContentAvailable() override;

  private:
    void close_screen();

    AURORE_BIND(aurore::Box,    column,    "mv_column");
    AURORE_BIND(aurore::Box,    sections,  "mv_sections");
    AURORE_BIND(aurore::Button, close_key, "mv_close");
};

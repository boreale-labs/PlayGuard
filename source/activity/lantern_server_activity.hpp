// LanternServerActivity — Connections › Lantern server: the parent's own server
// (action/lantern_server_flow) and what it offers this console: its messages,
// the encrypted backups it keeps, what this console shares with it. Nothing is
// named that it has not said it has. Connected to none: only how to connect one.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <functional>
#include <memory>
#include <string>

#include <aurore/cadran/ui/guarded.hpp>

#include "view/settings_rows.hpp"

class LanternServerActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/connection.xml");

    // `row`: the line the focus starts on, while it is shown ("sv_backups").
    explicit LanternServerActivity(std::string row = "") : focus(std::move(row)) {}

    void onContentAvailable() override;
    void onResume() override;

    // The server in a word, for the line that opens this screen; whether there
    // is something to do about it.
    static std::string summary(bool& todo);

  private:
    std::string                          focus;
    std::unique_ptr<settings_rows::Rows> rows;
    ui::Alive                            alive = ui::make_alive();
    aurore::RepeatingTimer               timer;

    settings_lines::Lines server_lines();
    void                  refresh();
    std::function<void()> changed();   // refresh(), while the screen is there

    AURORE_BIND(aurore::Label, title, "cn_title");
    AURORE_BIND(aurore::Label, text,  "cn_text");
    AURORE_BIND(aurore::Box,   lines, "cn_lines");
};

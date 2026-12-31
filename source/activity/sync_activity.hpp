// SyncActivity — Connections › Home Assistant: the remote link's settings that
// are PlayGuard's (sync.conf), in short screens of a few lines each
// (boreale-kit's settings_lines):
//   * the link: how it stands, what it publishes, the orders it takes. Off,
//     only how to connect it;
//   * Published data: a switch for each thing published beside the parental
//     controls, which always are;
//   * Orders received: what they may do;
//   * Advanced: its status in full, its log, the console's id, the topics.
// The broker's settings (link.conf) are boreale-kit's screen, "Connection".
// Every change of a setting goes through the PIN check of a console change
// (Protection › Protect PlayGuard with the PIN): the link can change the console.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <memory>
#include <string>

#include <aurore/cadran/ui/guarded.hpp>

#include "sync/sync_conf.h"
#include "view/settings_rows.hpp"

class SyncActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/connection.xml");

    enum class Kind
    {
        LINK,
        PUBLISHED,
        ORDERS,
        ADVANCED,
    };
    explicit SyncActivity(Kind which = Kind::LINK) : kind(which) {}

    void onContentAvailable() override;
    void onResume() override;

  private:
    Kind     kind;
    SyncConf conf{};
    // Goes with the screen: a save finishing after it touches nothing (ui::guarded).
    ui::Alive alive = ui::make_alive();
    std::unique_ptr<settings_rows::Rows> rows;
    aurore::RepeatingTimer               status_timer;
    std::string                          status_line;
    std::string                          clear_said;

    settings_lines::Lines link_lines();
    settings_lines::Lines published_lines();
    settings_lines::Lines orders_lines();
    settings_lines::Lines advanced_lines();
    void refresh();
    void refresh_status();
    void show_status();
    // After the PIN check: shows `next`, saves sync.conf off the UI thread, then
    // applies it. Refused, or not saved: the screen shows what is on the card.
    void commit(SyncConf next);

    AURORE_BIND(aurore::Label, title, "cn_title");
    AURORE_BIND(aurore::Label, text,  "cn_text");
    AURORE_BIND(aurore::Box,   lines, "cn_lines");
};

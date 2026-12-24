// ForwardersActivity — Protection › Protected homebrew: a card first, the
// homebrew menu locked or open, its ways back, what opens it without the PIN,
// the rescue module (A: each a press away, and the forwarders made again);
// then the homebrew on the HOME menu as games (NRO forwarders,
// core/forwarder.h), each with its icon. A on one: its details, rename it,
// change its publisher, install it again, delete it; one made by another app
// can be seen and deleted. Below: PlayGuard itself on the HOME menu in one
// press while it is not there, or another homebrew of /switch; the homebrew
// menu locked (action/hbmenu_lock.hpp), every one protected, and the rules of
// the protected ones (activity/protection_screens). Above it all, whether the
// console can start them (its signature patches). The list is rebuilt after
// every change.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>
#include <memory>
#include <vector>

#include "action/forwarder_flow.hpp"
#include "action/forwarders_logic.hpp"

class GameCell;

class ForwardersActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/forwarders.xml");

    void onContentAvailable() override;
    void onResume() override;

  private:
    std::vector<forwarders_logic::Row> list_rows;
    std::vector<std::pair<uint64_t, GameCell*>> cells;   // for their icons
    std::unique_ptr<cadran::List> dressed;                // the lines under the list, dressed
    std::shared_ptr<bool> alive = std::make_shared<bool>(true);

    // The list again: the focus on `keep`, else on the forwarder `focus_id`.
    void rebuild(uint64_t focus_id = 0, aurore::View* keep = nullptr);
    // The same, now (rebuild waits for the dialogs over the screen to close).
    void build(uint64_t focus_id = 0, aurore::View* keep = nullptr);
    // A on the card: what it says, each a press away.
    void fixes();
    // Deleted, then ZR a few seconds to put it back.
    void remove_with_undo(const forwarders_logic::Row& row);
    // ZR for a few seconds runs `undo` (as the change history's).
    void offer_undo(std::function<void()> undo);
    void withdraw_undo();
    aurore::ActionIdentifier undo_action = 0;
    size_t                 undo_timer = 0;
    void show_patches();
    void show_self();
    // The lock's cell and the card at the top.
    void show_lock();
    void show_rules();
    void load_icons();
    void actions(const forwarders_logic::Row& row);
    void details(const forwarders_logic::Row& row);
    void rename(const forwarders_logic::Row& row);
    void change_author(const forwarders_logic::Row& row);
    void change_version(const forwarders_logic::Row& row);
    void pick_homebrew();
    // Hours when a protected one starts without the PIN, or those it never
    // opens (`closed`): forwarders_pickers::hours, then hours().
    void pick_hours(const forwarders_logic::Row& row, bool closed);
    // The icon its line in the list shows (0: none yet).
    int icon_of(uint64_t id) const;
    // Sets them, then ZR a few seconds to put the ones before back.
    void hours(const forwarders_logic::Row& row, bool closed, const forwarder_flow::Hours& h);
    // Closed once the day's play time is used up, or no longer; ZR to undo.
    void limit(const forwarders_logic::Row& row, bool on);
    // Asks for the PIN or no longer, ZR then putting it back for a few seconds.
    void pin(const forwarders_logic::Row& row, bool on);
    // Its icon: its .nro's, or a screenshot of the album.
    void pick_icon(const forwarders_logic::Row& row);
    // After a change: the list again, the focus on `id` when it is there.
    std::function<void(bool)> then_rebuild(uint64_t id = 0);

    AURORE_BIND(aurore::Label,      warning,   "fw_patches");
    AURORE_BIND(aurore::Box,        summary,   "fw_summary");
    AURORE_BIND(aurore::Box,        list,      "fw_list");
    AURORE_BIND(aurore::Label,      empty,     "fw_empty");
    AURORE_BIND(aurore::DetailCell, self_cell, "fw_self");
    AURORE_BIND(aurore::DetailCell, other,     "fw_other");
    AURORE_BIND(aurore::Header,     lock_header, "fw_lock_header");
    AURORE_BIND(aurore::DetailCell, set_pin, "fw_set_pin");
    AURORE_BIND(aurore::DetailCell, lock_cell, "fw_lock");
    AURORE_BIND(aurore::DetailCell, protect_all, "fw_protect_all");
    AURORE_BIND(aurore::DetailCell, rules_cell, "fw_rules");
};

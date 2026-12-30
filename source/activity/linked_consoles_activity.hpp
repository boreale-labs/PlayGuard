// LinkedConsolesActivity — Connections › Linked consoles: the consoles of the
// same broker this one shares its play time with (a child's Switch and
// Switch 2, say). Each console seen is a line that asks for a link, accepts
// or refuses one, or unlinks; a link holds once both consoles confirmed it,
// each behind its own parental PIN. Then who plays: the accounts that are the
// same person on several consoles, proposed by their names or chosen by hand,
// behind the PIN too. Then how far back each linked console's play time is
// taken for Activity, and how it comes. Under them the group's settings: the play
// time shared in a day, the offline buffer a console keeps when it loses the
// others, the part kept for a console that never comes online. The Boréale
// agent carries it out (action/linked_flow); without it, or without the
// broker, the screen says what is missing and opens the way to it.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/guarded.hpp>
#include <memory>

#include "action/linked_flow.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/settings_rows.hpp"

class LinkedConsolesActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/linked_consoles.xml");

    void onContentAvailable() override;
    void onResume() override;

    // The most consoles the screen lists: the eight the agent keeps in mind
    // and the members it never saw.
    static constexpr size_t SLOTS = 12;
    // The most lines of accounts: persons, then the ones alone.
    static constexpr size_t PEOPLE_SLOTS = 24;
    // A group holds eight consoles: seven others.
    static constexpr size_t PAST_SLOTS = 7;

  private:
    linked_flow::Status st;
    PtState pt{};   // what this console holds, and so tells the group
    linked_flow::People people;
    std::unique_ptr<settings_rows::Rows> needs, consoles, accounts, past, settings;
    // The linked consoles, and what is taken of each one's play time.
    std::vector<linked_logic::Console> linked;
    std::vector<linked_flow::History> histories;
    ui::Alive alive = ui::make_alive();

    void read();
    void refresh();
    void again();
    void press(size_t slot);
    void press_account(size_t slot);
    void press_proposals();
    void press_history(size_t slot);
    std::string history_words(size_t slot) const;
    settings_lines::Lines history_lines();
    // An account as a line says it: its name and console.
    std::string where(const people_logic::Account& a) const;
    settings_lines::Lines people_lines();
    void pick_minutes(const std::string& title, const std::vector<uint16_t>& quick, uint16_t now, bool off,
                      std::function<void(uint16_t)> set);
    settings_lines::Lines needs_lines();
    settings_lines::Lines console_lines();
    settings_lines::Lines settings_lines_();

    AURORE_BIND(aurore::Label,  status,   "lk_status");
    AURORE_BIND(aurore::Box,    needs_box, "lk_needs");
    AURORE_BIND(aurore::Header, consoles_header, "lk_consoles_header");
    AURORE_BIND(aurore::Box,    consoles_box, "lk_consoles");
    AURORE_BIND(aurore::Label,  empty,    "lk_empty");
    AURORE_BIND(aurore::Header, people_header, "lk_people_header");
    AURORE_BIND(aurore::Box,    people_box, "lk_people");
    AURORE_BIND(aurore::Label,  people_note, "lk_people_note");
    AURORE_BIND(aurore::Header, past_header, "lk_past_header");
    AURORE_BIND(aurore::Box,    past_box, "lk_past");
    AURORE_BIND(aurore::Label,  past_note, "lk_past_note");
    AURORE_BIND(aurore::Header, settings_header, "lk_settings_header");
    AURORE_BIND(aurore::Box,    settings_box, "lk_settings");
    AURORE_BIND(aurore::Label,  note,     "lk_note");
};

namespace linked_screens
{
// On a screen of play-time settings: the line `lk_shared` of its XML, shown
// while this console is linked (what is set there applies to every linked
// console), which opens the linked consoles. `shown` false keeps it hidden.
void shared_line(aurore::Activity& screen, bool shown = true);
}   // namespace linked_screens

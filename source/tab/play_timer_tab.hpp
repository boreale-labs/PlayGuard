// PlayTimerTab — the child's rules, one line each: the per-day limits, the
// weekly one, bedtime, what happens when the time is up, the eye-care pauses,
// extra time, the network clock they count on, and Advanced. A line opens its
// short screen (activity/play_timer_screens and the others); what does not
// apply now is not shown. With a sidebar, the week comes first as the editor
// (CadranWeekView: A on a day edits it with the stick, the changes are saved
// together; the time played in its bars). "Block all games" is Protection's.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/view/cadran_digits.hpp>

#include "action/settings_rules.hpp"
#include "action/week_edit.hpp"
#include "tab/tab_base.hpp"
#include "view/cadran_week.hpp"
#include "view/pt_state_header.hpp"
#include "view/settings_rows.hpp"

class PlayTimerTab : public TabBase
{
  public:
    PlayTimerTab();
    ~PlayTimerTab() override;
    static aurore::View* create();

  protected:
    void refresh() override;   // the console read again; edits not saved yet stay

  private:
    PtState pt = {};   // the state the last refresh read
    settings_rules::Facts facts;   // what its lines depend on, read with it
    WeekEdit&           week = console_week();   // its limits, the changes not saved yet
    cadran::List        list;
    settings_rows::Rows rows;
    aurore::ActionIdentifier save_action = 0;   // + while there is something to save
    int          play_listener = -1;            // play_data: the week's time played
    uint32_t     played_min[7] = {};            // its minutes, per weekday
    bool         played_ok = false;

    settings_lines::Lines lines();
    void show_played();
    void show_played_key(int day);   // the focused day's figures, else the key
    void rerender();

    AURORE_BIND(PtStateHeader,     state_header,    "pt_state_header");
    AURORE_BIND(aurore::Box,         top,             "pt_top");
    AURORE_BIND(aurore::Label,       fw_note,         "pt_fw_note");
    AURORE_BIND(aurore::Label,       kicker,          "pt_kicker");
    AURORE_BIND(CadranDigits,      summary,         "pt_week_summary");
    AURORE_BIND(CadranWeekView,    week_editor,     "cpt_week");
    AURORE_BIND(aurore::Box,         keys_idle,       "cpt_keys_idle");
    AURORE_BIND(aurore::Box,         played_key,      "cpt_played_key");
    AURORE_BIND(aurore::Box,         over_key,        "cpt_over_key");
    AURORE_BIND(aurore::Label,       played_text,     "cpt_played_text");
    AURORE_BIND(aurore::Box,         keys_edit,       "cpt_keys_edit");
    AURORE_BIND(aurore::Rectangle,   pending_dot,     "pt_pending_dot");
    AURORE_BIND(aurore::Label,       pending_text,    "pt_pending");
    AURORE_BIND(aurore::Button,      discard_button,  "pt_discard");
    AURORE_BIND(aurore::Button,      save_button,     "pt_save");
};

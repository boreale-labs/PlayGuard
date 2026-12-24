// PlayTimerPerDayActivity — per-day limits editor: the week's limits day by
// day, and a saved profile's. The week is the editor, as on the Play timer
// (CadranWeekView: the stick changes a day, X opens its picker: a quick value,
// an exact duration or "No limit"); the edits are staged (action/week_edit),
// drawn in the warning colour until saved; quick fills set several days at
// once (every day, weekdays, weekend); a line opens the saved profiles; "Save"
// (also +) writes the seven values through the play-timer gate, as the
// weekly budget's own week while one applies. B leaves (asking first,
// when there are unsaved edits, whether to save them). For a saved profile, it starts from the profile's
// days and "Save" hands them back instead of writing anything.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <array>
#include <aurore.hpp>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/ui/guarded.hpp>

#include "action/week_edit.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/pt_state_header.hpp"

class CadranWeekView;

class PlayTimerPerDayActivity : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/play_timer_perday.xml");

    using Days = std::array<u16, 7>;

    PlayTimerPerDayActivity() = default;
    // Profile mode: `title` names the screen, `days` are the starting point,
    // `on_save` stores the result and returns true when it did (the screen
    // then closes). Nothing is written to the console.
    PlayTimerPerDayActivity(std::string title, const Days& days, std::function<bool(const Days&)> on_save);

    void onContentAvailable() override;
    void onResume() override;

  private:
    bool profile_mode = false;
    std::string profile_title;
    std::function<bool(const Days&)> on_profile_save;
    ui::Alive alive = ui::make_alive();

    PtState  live = {};
    WeekEdit profile_week;                                                  // a saved profile's
    WeekEdit& week = this->profile_mode ? this->profile_week : console_week();

    // The week as on the Play timer (view/cadran_week_card.xml).
    aurore::View*     cadran_card = nullptr;
    CadranWeekView* cadran_week = nullptr;
    std::unique_ptr<cadran::List> dressed;
    aurore::ActionIdentifier save_action = 0;

    // onContentAvailable()'s actions: the cells', then the screen's buttons.
    void bind_cells();
    void bind_buttons();
    void build_week();
    bool may_edit() const;
    // The console read again, the edits not saved yet kept; a failed read
    // keeps the last one, so that they stay comparable with it.
    void reload();
    void rerender();
    void show_save(int unsaved);
    void fill_days(std::vector<int> days, const std::string& title);
    void open_profiles();
    void save();

    AURORE_BIND(PtStateHeader,    state_header, "pt_state_header");
    AURORE_BIND(aurore::Label,      unavailable,  "pt_unavailable");
    AURORE_BIND(aurore::DetailCell, pt_every_day, "pt_every_day");
    AURORE_BIND(aurore::DetailCell, pt_weekdays,  "pt_weekdays");
    AURORE_BIND(aurore::DetailCell, pt_weekend,   "pt_weekend");
    AURORE_BIND(aurore::DetailCell, pt_profiles,  "pt_profiles");
    AURORE_BIND(aurore::Header,     save_header,  "pt_save_header");
    AURORE_BIND(aurore::DetailCell, pt_revert,    "pt_revert");
    AURORE_BIND(aurore::DetailCell, pt_save,      "pt_save");
};

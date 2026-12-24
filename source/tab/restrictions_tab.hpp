// RestrictionsTab — the restriction levels side by side as tiles, each with
// its age limit, whether social media posting and communication are
// restricted and how many installed games it blocks, the one in force in
// teal (A on another asks to set it, saying what it restricts). Under them, a
// line to Custom's settings while it is in force (activity/protection_screens),
// how many installed games the level blocks by their age rating (the last game
// check's, action/rating_flow), A listing them, the rating organisation and VR
// mode. Same settings as System Settings.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <vector>

#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/view/cadran_digits.hpp>
#include <aurore/cadran/view/cadran_icon.hpp>

#include "tab/tab_base.hpp"
#include "util/pctl_ops_c.hpp"

class RestrictionsTab : public TabBase
{
  public:
    RestrictionsTab();
    // On its own screen, from Protection.
    static void open_screen();

  protected:
    void refresh() override;

  private:
    struct Tile
    {
        uint32_t         level = 0;
        aurore::Box*       box   = nullptr;
        aurore::Box*       badge = nullptr;
        CadranDigits*    age   = nullptr;
        aurore::Label*     note  = nullptr;
        // Each line: what it is about, then at the right its state: a
        // padlock when restricted (with a count where there is one), else
        // "Allowed" in words; "—" when unknown.
        aurore::Label*     sns       = nullptr;
        aurore::Label*     sns_state = nullptr;
        CadranIcon*      sns_icon  = nullptr;
        aurore::Label*     comm       = nullptr;
        aurore::Label*     comm_state = nullptr;
        CadranIcon*      comm_icon  = nullptr;
        aurore::Box*       games_row   = nullptr;   // the installed games it blocks (a game check made)
        aurore::Label*     games       = nullptr;
        aurore::Label*     games_state = nullptr;
        CadranIcon*      games_icon  = nullptr;
        bool             to_settings = false;   // A goes to Custom's settings
    };

    cadran::List list;
    std::vector<Tile> tiles;
    PctlStatus st = {};   // what the last refresh read
    int age_now = -1;     // the age the level in force restricts to (0 none), -1 unknown

    Tile make_tile(uint32_t level, bool last);
    // Asks to set this restriction level (0 none … 4 custom), saying what a
    // preset restricts, then sets it.
    void choose_level(int level);
    // Custom's settings, on their own screen.
    void open_custom();
    // "Restrict software by age rating: Up to 12 years (PEGI)" and the two others.
    std::string settings_text(const PctlCustomSettings& s) const;
    void show_tiles(bool custom);

    AURORE_BIND(aurore::DetailCell,  custom_cell,   "rs_custom");
    AURORE_BIND(aurore::BooleanCell, vr,            "rs_vr");
    AURORE_BIND(aurore::DetailCell,  org,           "rs_org");
    AURORE_BIND(aurore::DetailCell,  blocked,       "rs_blocked");
};

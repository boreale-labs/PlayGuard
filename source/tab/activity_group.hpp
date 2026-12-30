// activity_group — what the Activity tab shows for the group of linked
// consoles instead of this console alone: three figures (today, the last 7
// days with each console's share in their bars, the period), then each
// console, each person and each game, with the console the time was played
// on. A console or a person can be chosen (a scope); what is not known of an
// absent console is said, never shown as no play. Built once, filled again at
// each read (action/group_activity). Read-only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/guarded.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/view/cadran_digits.hpp>

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "action/group_activity.hpp"
#include "view/waiting_image.hpp"

// A scope: "" this console (the tab's own figures), "all", "c:<console id>"
// or "p:<person's name>".
namespace activity_scope
{
inline const std::string HERE;
inline const std::string ALL = "all";
// The scopes to choose from, with their names, this console first.
std::vector<std::pair<std::string, std::string>> list(const group_activity::Data& data);
// The name of `scope`; "All linked consoles" for one that is gone.
std::string label(const group_activity::Data* data, const std::string& scope);
// Whether `scope` still names a console or a person of `data`.
bool exists(const group_activity::Data& data, const std::string& scope);
}   // namespace activity_scope

class ActivityGroupPanel
{
  public:
    // Fills `into` (empty); `choose` shows another scope.
    ActivityGroupPanel(aurore::Box* into, std::function<void(const std::string&)> choose);

    // `data` nullptr: being read.
    void show(std::shared_ptr<const group_activity::Data> data, const std::string& scope, int period);
    void show_icons();

    static constexpr size_t CONSOLES = 9, PERSONS = 16, GAMES = 20;

  private:
    struct Tile
    {
        aurore::Label* title = nullptr;
        CadranDigits*  value = nullptr;
        aurore::Label* sub = nullptr;
    };
    struct Row
    {
        aurore::Box*   box = nullptr;
        aurore::Box*   swatch = nullptr;
        aurore::Label* name = nullptr;
        aurore::Label* sub = nullptr;
        CadranDigits*  value = nullptr;
        aurore::Box*   bar = nullptr;     // the share of the period's total
        WaitingImage*  icon = nullptr;
        uint64_t       app_id = 0;
        std::string    target;            // the scope A shows
        std::string    detail;            // a game's own breakdown
    };

    std::function<void(const std::string&)> choose;
    ui::Alive alive = ui::make_alive();
    aurore::Label* note = nullptr;
    aurore::Label* reading = nullptr;
    aurore::Box*   body = nullptr;
    Tile today_tile, week_tile, period_tile;
    aurore::Box* week_bars = nullptr;
    aurore::Box* stacks[7] = {};
    aurore::Box* segments[7][CONSOLES] = {};
    aurore::Label *consoles_title = nullptr, *persons_title = nullptr, *games_title = nullptr, *more = nullptr, *foot = nullptr;
    std::vector<Row> consoles, persons, games;

    Tile make_tile(aurore::Box* row, bool last);
    Row  make_row(aurore::Box* into, bool with_swatch, bool with_icon);
    void press(const Row& row);
    void fill_games(const group_activity::Result& r, const group_activity::Data& data);
};

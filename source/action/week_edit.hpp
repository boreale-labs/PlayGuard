// week_edit — the week's limits being changed: the console's (or, while a
// weekly budget applies, the week the parent set, of which the console holds a
// lowered one), the changes not saved yet over them, and what saves or drops
// them. The Play timer tab and the rules of the "horizon" main screen
// (activity/shore_rules) edit through it, with a CadranWeekView each: the same
// one (console_week()), so what is not saved yet is still there from one to the
// other and after either closes. UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "util/pctl_ops_c.hpp"

class WeekEdit
{
  public:
    // The timer as just read: its week, the days changed and not saved yet kept
    // over it. One that could not be read keeps them too.
    void read(const PtState& pt);
    // A week that is not the console's (a saved profile's), as it is now: no budget applies to it.
    void start(const uint16_t days[7]);

    const uint16_t* pending() const { return this->days; }   // as it will be, 0 = Sunday
    const uint16_t* saved() const { return this->base; }     // as it is
    bool            valid() const { return this->pt.valid; }

    bool changes() const { return this->changed() > 0; }
    int  changed() const;         // how many days
    std::string count_text() const;   // "2 unsaved changes"; "" with none
    // "2 unsaved changes · Fri 2 h → 2 h 30": how many, the first one of the week; "" with none.
    std::string changes_text() const;

    // Whether a day may be edited now; says why when not (read-only, a timer not read).
    bool may_edit() const;
    void set(int day, uint16_t minutes);
    void copy(int day, bool weekend);   // to Monday to Friday, or to the weekend
    // The day's limit chosen in a list, then `then`.
    void pick(int day, std::function<void()> then);

    // Writes the week, through the play timer's gate; `refresh` once it is done.
    void save(std::function<void()> refresh);
    // Asks, then drops the changes; `then` once they are gone.
    void discard(std::function<void()> then);

    // On the way out: `leave` at once with nothing to save; else asks, to save
    // first or to leave without (dropped). B stays.
    void ask_before_leaving(std::function<void()> leave);

  private:
    PtState  pt        = {};
    uint16_t days[7]   = {};
    uint16_t base[7]   = {};
    bool     budget_on = false;
};

// The console's week, as it is being changed: one for the whole app.
WeekEdit& console_week();

namespace week_words
{
// "2 h every day", "2 h on weekdays · 3 h on weekends", "No limit".
std::string summary(const uint16_t days[7]);
// "2 h", "—" for none.
std::string limit(uint16_t minutes);
// The seven limits in minutes (-1: none), Sunday first, for a journal line.
std::string minutes(const uint16_t days[7]);
}   // namespace week_words

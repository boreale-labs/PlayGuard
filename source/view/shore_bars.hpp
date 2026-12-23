// ShoreBars — seven days standing on the shore of the "horizon" landscape: a
// bar for the time played each day, amber over the day's limit, the limit a
// dotted line across it, the lake mirroring its foot. The stick goes from one
// day to the next; A, or a second touch, opens the one under the focus. The
// bars grow from the shore when they are first shown and move to new figures
// (at once with the motion off).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <string>

#include <aurore.hpp>
#include <aurore/cadran/view/cadran_digits.hpp>

class ShoreBars : public aurore::Box
{
  public:
    struct Day
    {
        std::string name;             // "Fri."
        uint32_t    minutes = 0;      // played
        int         limit   = -1;     // minutes; -1: none
        bool        today   = false;

        bool operator==(const Day&) const = default;
    };
    using Days = std::array<Day, 7>;

    // The shore is `ABOVE` px under its top.
    static constexpr float ABOVE = 206, BELOW = 44;

    ShoreBars();

    void show(const Days& days);
    // The day under the focus, the last one that had it otherwise.
    int  chosen() const { return this->current; }
    void focus_day(int index);

    std::function<void(int)> on_focus;   // another day is chosen
    std::function<void(int)> on_open;    // A

    void draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style style,
              aurore::FrameContext* ctx) override;

  private:
    class Column;

    float tall(int index) const;   // how much of the scale the bar shows now, 0 to 1

    Days                   days;
    std::array<Column*, 7> columns = {};
    std::array<float, 7>   from    = {}, to = {};
    float                  top     = 1;   // the minutes of the tallest thing shown
    aurore::Time           since   = 0;
    int                    current = 6;
};

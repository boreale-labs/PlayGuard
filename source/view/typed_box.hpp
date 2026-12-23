// TypedBox — a column of rows that the letters typed on a keyboard go through,
// to the row that starts with them, as the profile's platform does it (Aurore's
// docs/profiles.md, "Typing in a list"). Nothing on a console, whose profile
// has no such search. Aurore's RecyclerFrame does it by itself; this is for the
// lists whose rows are all built (All games, Check the installed games).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <functional>
#include <string>
#include <vector>

class TypedBox : public aurore::Box, public aurore::TypeAheadTarget
{
  public:
    struct Row
    {
        aurore::View* view;   // what takes the focus
        std::string text;     // what is typed, most often its name
    };

    TypedBox() : aurore::Box(aurore::Axis::COLUMN) {}

    // The rows in the order shown, asked at each letter: they may be rebuilt
    // meanwhile. Without it, typing does nothing.
    void set_rows(std::function<std::vector<Row>()> get) { this->rows = std::move(get); }

    bool takesTyping() override;
    bool isTyping() override;
    bool typed(const std::string& character) override;

    static aurore::View* create() { return new TypedBox(); }

  private:
    std::function<std::vector<Row>()> rows;
    aurore::TypeAhead search;
};

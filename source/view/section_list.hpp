// section_list — the seven sections of the settings, one line each: an icon, a
// name, a line under it and, when something is to do there, how many things.
// In the sheet of the "horizon" main screen (activity/home_shore), and on the
// screen that says where the settings went (activity/moved_activity).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <functional>
#include <string>
#include <vector>

namespace section_list
{

// As wide as its parent, as high as its words: the line under the name wraps.
aurore::Box* row(const std::string& icon, const std::string& name, const std::string& note);

// The seven sections, in config::START_TABS' order. A on one calls `open` with
// its position (ui::tab); what is to do in each is counted again when the list
// is shown again.
class Sections : public aurore::Box
{
  public:
    explicit Sections(std::function<void(int)> open);

    void willAppear(bool resetState = false) override;

  private:
    void show_counts();

    struct Line
    {
        std::string    tab;
        aurore::Box*   row   = nullptr;
        aurore::Label* count = nullptr;
    };
    std::vector<Line> lines;
};

}   // namespace section_list

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "view/section_list.hpp"

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/mosaic.hpp>
#include <aurore/cadran/view/cadran_icon.hpp>
#include <aurore/core/touch/tap_gesture.hpp>

#include "action/notices.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"

namespace section_list
{

namespace
{
constexpr float ROW_HEIGHT = 64, SQUARE = 40, RADIUS = 14;
}

aurore::Box* row(const std::string& icon, const std::string& name, const std::string& note)
{
    namespace kit = cadran::kit;
    auto* box = new aurore::Box(aurore::Axis::ROW);
    box->setAlignItems(aurore::AlignItems::CENTER);
    box->setMinHeight(aurore::dp(ROW_HEIGHT));
    box->setPadding(aurore::dp(6), aurore::dp(12), aurore::dp(6), aurore::dp(12));

    auto* square = new aurore::Box(aurore::Axis::ROW);
    square->setWidth(aurore::dp(SQUARE));
    square->setHeight(aurore::dp(SQUARE));
    square->setShrink(0);
    square->setCornerRadius(aurore::dp(12));
    square->setAlignItems(aurore::AlignItems::CENTER);
    square->setJustifyContent(aurore::JustifyContent::CENTER);
    square->setMarginRight(aurore::dp(14));
    square->setThemeColor("backgroundColor", "aurore/button/default_enabled_background");
    square->addView(kit::icon(icon.c_str(), 22, "cadran/text"));
    box->addView(square);

    auto* words = new aurore::Box(aurore::Axis::COLUMN);
    words->setGrow(1);
    words->setWidth(0);
    aurore::Label* title = kit::label(name, 20);
    cadran::mosaic::make_strong(title);
    words->addView(title);
    aurore::Label* under = kit::label(note, 16, "cadran/text2");
    under->setSingleLine(false);
    under->setMarginTop(aurore::dp(2));
    words->addView(under);
    box->addView(words);
    return box;
}

Sections::Sections(std::function<void(int)> open) : aurore::Box(aurore::Axis::COLUMN)
{
    this->setAlignItems(aurore::AlignItems::STRETCH);
    int n = 0;
    for (const char* tab : config::START_TABS) {
        const int position = ui::tab::of(n++);
        if (!ui::tab::is_section(position)) continue;
        Line line;
        line.tab = tab;
        line.row = row(ui::tab::icon(position), aurore::getStr("playguard/tabs/" + line.tab), aurore::getStr("playguard/sections/" + line.tab));
        line.row->setId("section_" + line.tab);
        line.row->setFocusable(true);
        line.row->setHideHighlightBackground(true);
        line.row->setCornerRadius(aurore::dp(RADIUS));
        line.row->setHighlightCornerRadius(aurore::dp(RADIUS));
        line.row->setAccessibilityRole(aurore::AccessibilityRole::CELL);
        line.row->addGestureRecognizer(new aurore::TapGestureRecognizer(line.row));
        line.row->registerClickAction([open, position](aurore::View*) {
            open(position);
            return true;
        });
        line.count = cadran::kit::label("", 18, "cadran/amber");
        line.count->setSingleLine(true);
        line.count->setShrink(0);
        line.count->setMarginLeft(aurore::dp(12));
        line.row->addView(line.count);
        this->addView(line.row);
        this->lines.push_back(line);
    }
    this->show_counts();
}

void Sections::willAppear(bool resetState)
{
    this->show_counts();
    aurore::Box::willAppear(resetState);
}

void Sections::show_counts()
{
    for (const Line& line : this->lines) {
        const int count = notices::tab_count(line.tab);
        ui::set_text(line.count, count > 0 ? std::to_string(count) : "");
        ui::set_visible(line.count, count > 0);
    }
}

}   // namespace section_list

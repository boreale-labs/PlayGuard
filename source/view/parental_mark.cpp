// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "view/parental_mark.hpp"

#include <algorithm>

#include <aurore/cadran/ui/cadran_kit.hpp>

#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "view/title_state.hpp"

static constexpr float SIZE = 40;
static constexpr const char* MARK_ID = "parental_mark";

namespace
{
struct Look
{
    const char* icon;   // nullptr: nothing read yet
    const char* ink;
};

Look look_now()
{
    if (ui::known_paused()) return { "pause", "cadran/teal" };
    if (ui::known_unlocked()) return { "unlock", "cadran/amber" };
    const std::optional<bool> on = ui::known_restriction();
    if (!on) return { nullptr, "cadran/text" };
    return *on ? Look { "shield", "cadran/text" } : Look { "alert", "cadran/coral" };
}
}   // namespace

ParentalMark::ParentalMark()
{
    this->setId(MARK_ID);
    this->setFocusable(false);
    this->setWidth(SIZE);
    this->setHeight(SIZE);
    this->setAlignSelf(aurore::AlignSelf::CENTER);
    this->setAlignItems(aurore::AlignItems::CENTER);
    this->setJustifyContent(aurore::JustifyContent::CENTER);
    this->icon = cadran::kit::icon("shield", 26, "cadran/text");
    this->addView(this->icon);
    this->addGestureRecognizer(new aurore::TapGestureRecognizer(this, []() {
        klog::debug("home", "tap on the parental controls' icon");
        if (ui::known_paused()) TitleState::open(TitleState::Kind::PAUSED);
        else if (ui::known_unlocked()) TitleState::open(TitleState::Kind::UNLOCKED);
        else ui::open_tab(ui::tab::protection);
    }));
    this->changed = ui::parental_changed()->subscribe([this]() { this->update(); });
    this->update();
}

ParentalMark::~ParentalMark()
{
    ui::parental_changed()->unsubscribe(this->changed);
}

aurore::View* ParentalMark::hitTest(aurore::Point point)
{
    // aurore::View::hitTest skips a view that cannot take the focus.
    if (this->getAlpha() == 0.0f || this->getVisibility() != aurore::Visibility::VISIBLE) return nullptr;
    return this->getFrame().pointInside(point) ? this : nullptr;
}

void ParentalMark::update()
{
    const Look look = look_now();
    this->setVisibility(look.icon ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
    if (!look.icon) return;
    klog::verbose("home", "parental controls' icon: {}", look.icon);
    this->icon->setIcon(look.icon);
    this->icon->setThemeColor("color", look.ink);
}

// Just before the bell, wherever it is: in the header's row at the right of
// the main screen, or in the bar of Horizon's home (boreale-kit), once.
static void mark_beside_bell(aurore::View* focus)
{
    if (!focus) return;
    while (focus->hasParent()) focus = focus->getParent();
    aurore::View* bell = focus->getView("notice_bell");
    auto*         row  = bell ? dynamic_cast<aurore::Box*>(bell->getParent()) : nullptr;
    if (!row) return;
    const auto& views = row->getChildren();
    for (aurore::View* view : views)
        if (view->getId() == MARK_ID) return;
    const auto at = static_cast<size_t>(std::ranges::find(views, bell) - views.begin());
    klog::debug("home", "parental controls' icon added beside the bell, at {}", at);
    row->addView(new ParentalMark(), at);
}

void ParentalMark::install()
{
    aurore::Application::getGlobalFocusChangeEvent()->subscribe(mark_beside_bell);
}

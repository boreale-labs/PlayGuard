// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/lock_activity.hpp"

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/horizon.hpp>

#include "action/pin_lock.hpp"
#include "activity/main_activity.hpp"
#include "activity/rescue_activity.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "view/horizon_scene.hpp"

using namespace aurore::literals;

namespace
{
constexpr float WORDS_TOP = 158, BUTTON_TOP = 520, HOUSE = 1.0f, HOUSE_AXIS = 190;

// Everyone is asleep: the house in the middle of the shore, what is locked over it.
aurore::View* make_shore()
{
    namespace scene = horizon_scene;
    using cadran::mosaic::Landscape;
    auto* screen = new scene::Screen();
    scene::Canvas& canvas = screen->canvas();
    auto* house = new scene::House(HOUSE);
    house->set_lit(0);
    house->setPositionTop(Landscape::down(scene::SHORE) - aurore::dp(scene::BAR) - house->tall());
    house->setPositionLeft(aurore::dp(640 - HOUSE_AXIS * HOUSE));
    canvas.addView(house);

    auto* words = new aurore::Box(aurore::Axis::COLUMN);
    words->setAlignItems(aurore::AlignItems::CENTER);
    CadranIcon* lock = cadran::kit::icon("lock", 34, "cadran/text");
    lock->setMarginBottom(aurore::dp(14));
    words->addView(lock);
    aurore::Label* title = scene::words("playguard/pin_lock/locked_title"_i18n, 44, "cadran/text", true);
    aurore::Label* body  = scene::words("playguard/pin_lock/locked_body"_i18n, 22);
    for (aurore::Label* label : { title, body }) {
        label->setMaxHeight(aurore::View::AUTO);
        label->setMaxWidthPercentage(100);
        words->addView(label);
    }
    body->setMarginTop(aurore::dp(10));
    canvas.put(words, WORDS_TOP);

    aurore::Box* row = canvas.row(BUTTON_TOP);
    row->setJustifyContent(aurore::JustifyContent::CENTER);
    aurore::Box* enter = scene::button("lock_enter", "lock", "playguard/pin_lock/enter"_i18n, nullptr);
    enter->setId("lock_enter");
    row->addView(enter);
    return screen;
}
}   // namespace

aurore::View* LockActivity::createContentView()
{
    return cadran::horizon::wanted() ? make_shore() : aurore::View::createFromXMLResource("activity/lock.xml");
}

void LockActivity::onContentAvailable()
{
    klog::debug("lock", "LockActivity: opened");
    enter->registerClickAction([this](aurore::View*) {
        klog::debug("lock", "tap: enter");
        this->try_unlock();
        return true;
    });
    this->getContentView()->registerAction("hints/exit"_i18n, aurore::BUTTON_B, [](aurore::View*) {
        aurore::Application::quit();
        return true;
    });
    // Straight to the PIN screen; this one stays behind it for a retry.
    aurore::sync([this]() { this->try_unlock(); });
}

void LockActivity::try_unlock()
{
    if (!pin_lock::ask(pin_lock::Reason::Open)) {
        klog::info("lock", "unlock refused (PIN not accepted)");
        ui::refuse(pin_lock::refusal_text());
        return;
    }
    klog::info("lock", "unlocked: {}", over ? "back to the covered screens" : "main screen");
    // Back to the screens it covered, or the main screen in place of this
    // one (nothing to come back to).
    if (over) {
        // Only this screen: if another one went over it meanwhile, the pop
        // would take that one and leave the console unlocked for nothing.
        if (!ui::on_top(this)) {
            aurore::Logger::warning("pin_lock: the lock screen is not on top, left in place");
            return;
        }
        aurore::Application::popActivity(aurore::TransitionAnimation::NONE);
    } else ui::replace_screen(new MainActivity());
}

void LockActivity::lock_again()
{
    // The recovery screen is where a forgotten PIN is fixed: never covered.
    for (aurore::Activity* a : aurore::Application::getActivitiesStack())
        if (dynamic_cast<LockActivity*>(a) || dynamic_cast<RescueActivity*>(a)) return;
    aurore::Logger::info("pin_lock: back after a while away, locked again");
    aurore::Application::pushActivity(new LockActivity(true), aurore::TransitionAnimation::NONE);
}

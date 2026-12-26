// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "ui/keys.hpp"
#include "activity/tab_screen_activity.hpp"

#include <utility>

#include "action/history_flow.hpp"
#include "action/notices.hpp"
#include "tab/about_tab.hpp"
#include "tab/activity_tab.hpp"
#include "tab/backups_tab.hpp"
#include "tab/connections_tab.hpp"
#include "tab/console_tab.hpp"
#include "tab/dashboard_tab.hpp"
#include "tab/play_timer_tab.hpp"
#include "tab/preferences_tab.hpp"
#include "tab/protection_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "view/notice_bell.hpp"

using namespace aurore::literals;

namespace
{
constexpr float SIDES = 72;   // as resources/xml/activity/settings.xml, boreale-kit's

// The tab's id in config::START_TABS, which names its title too.
std::string id_of(int position)
{
    int n = 0;
    for (const char* tab : config::START_TABS)
        if (ui::tab::of(n++) == position) return tab;
    return config::START_TABS[0];
}

aurore::View* make_tab(int position)
{
    switch (position) {
        case ui::tab::play_timer: return new PlayTimerTab();
        case ui::tab::activity: return new ActivityTab();
        case ui::tab::protection: return new ProtectionTab();
        case ui::tab::console: return new ConsoleTab();
        case ui::tab::connections: return new ConnectionsTab();
        case ui::tab::backups: return new BackupsTab();
        case ui::tab::preferences: return new PreferencesTab();
        case ui::tab::about: return new AboutTab();
        default: return new DashboardTab();
    }
}

aurore::AppletFrame* make_frame(int position)
{
    aurore::View* tab = make_tab(position);
    // Its lines as wide as those of the screens they open, not as beside a sidebar
    if (auto* box = dynamic_cast<aurore::Box*>(tab))
        for (aurore::View* view : box->getChildren())
            if (auto* scroll = dynamic_cast<aurore::ScrollingFrame*>(view); scroll && !scroll->getChildren().empty())
                if (auto* content = dynamic_cast<aurore::Box*>(scroll->getChildren().front())) {
                    content->setPaddingLeft(aurore::dp(SIDES));
                    content->setPaddingRight(aurore::dp(SIDES));
                }
    auto* frame = new aurore::AppletFrame(tab);
    frame->setTitle(aurore::getStr("playguard/tabs/" + id_of(position)));
    frame->setId("tab_screen");
    return frame;
}

// Closes the screens over `screen`, one after the other; then `next`.
void back_to(aurore::Activity* screen, std::function<void()> next)
{
    if (ui::on_top(screen) || !aurore::Application::popActivity(aurore::TransitionAnimation::NONE, [screen, next]() { back_to(screen, next); }))
        next();
}
}   // namespace

TabScreenActivity::TabScreenActivity(int position) : aurore::Activity(make_frame(position)), tab(position)
{
}

TabScreenActivity::~TabScreenActivity()
{
    notices::unlisten(this->notice_listener);
    history_flow::screen_closed(this->getContentView());
    if (aurore::getHintsOptionalOwner() == this->getContentView()) aurore::setHintsOptionalOwner(nullptr);
}

void TabScreenActivity::onContentAvailable()
{
    klog::debug("tab_screen", "'{}' opened on its own screen", id_of(this->tab));
    aurore::View* content = this->getContentView();
    aurore::setHintsOptionalOwner(content);
    this->notice_listener = NoticeBell::attach(content);
    const auto preferences = [](aurore::View*) {
        klog::info("tab_screen", "-: opening Preferences");
        TabScreenActivity::open(ui::tab::preferences);
        return true;
    };
    content->registerAction("playguard/tabs/preferences"_i18n, keys::PREFERENCES, preferences, this->tab == ui::tab::preferences);
#if !defined(__SWITCH__) && !defined(__EMSCRIPTEN__)
    content->registerAction(aurore::AuroreKeyCombination(aurore::AURORE_KBD_KEY_MINUS), preferences);
#endif
}

void TabScreenActivity::onResume()
{
    klog::verbose("tab_screen", "'{}' resumed", id_of(this->tab));
    aurore::setHintsOptionalOwner(this->getContentView());
    ui::keep_focus(this);
}

void TabScreenActivity::focus_row(const std::string& row)
{
    if (row.empty()) return;
    aurore::View* view = this->getView(row);
    if (view && view->getVisibility() == aurore::Visibility::VISIBLE) aurore::Application::giveFocus(view);
    else klog::debug("tab_screen", "'{}': no row '{}' to focus", id_of(this->tab), row);
}

void TabScreenActivity::open(int position, const std::string& row)
{
    const auto& stack = aurore::Application::getActivitiesStack();
    for (size_t i = stack.size(); i-- > 0;) {
        auto* screen = dynamic_cast<TabScreenActivity*>(stack[i]);
        if (!screen) break;
        if (screen->tab != position) continue;
        klog::debug("tab_screen", "'{}' is open already: back to it", id_of(position));
        back_to(screen, [screen, row]() { screen->focus_row(row); });
        return;
    }
    auto* screen = new TabScreenActivity(position);
    aurore::Application::pushActivity(screen);
    screen->focus_row(row);
}

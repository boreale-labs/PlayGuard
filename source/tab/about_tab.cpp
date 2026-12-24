// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "tab/about_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>

#include "action/sys_notes_flow.hpp"
#include "activity/about_screens.hpp"
#include "activity/onboarding_activity.hpp"
#include "activity/prefs_screens.hpp"
#include "app.hpp"
#include "kit_text.hpp"
#include "tab/dev_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "view/made_in_france.hpp"

using namespace aurore::literals;

namespace
{
// The version line when a newer release is known: the release the last update
// check found, with the commit in developer mode and the modes, as Console's.
std::string newer_status(bool* newer)
{
    std::string flags;
    if (app::read_only()) flags += " · " + kit_text::str("about/flag_read_only");
    if (app::dev_mode()) flags += " · " + kit_text::str("about/flag_dev");
    const std::string commit = app::dev_mode() && !app::commit().empty() ? " (" + app::commit() + ")" : "";
    return sys_notes_flow::status_text(sys_notes::Which::PlayGuard, newer) + commit + flags;
}

about_rows::Hooks hooks()
{
    about_rows::Hooks h;
    h.tagline = "playguard/cadran/about/tagline"_i18n;
    h.open_notes = []() {
        klog::info("tab", "about: release notes opened");
        sys_notes_flow::open(sys_notes::Which::PlayGuard);
    };
    h.newer_status = newer_status;
    h.display_version = app::display_version;   // the release a development build leads to, as the Developer section says
    h.release_pr = app::release_pr;   // "RC #n" on the version line of a release pull request build
    h.turn_dev_mode_on = []() {
        klog::info("tab", "about: developer mode turned on (was {})", app::dev_mode());
        const std::string on = kit_text::str("dev/on_all");
        app::set_dev_mode(true, true, on, on + " " + kit_text::str("toast/config_err"));
    };
    return h;
}

// "1.6.0 available", from the last update check.
std::string newer_release()
{
    const sys_notes_flow::Status s = sys_notes_flow::status(sys_notes::Which::PlayGuard);
    return s.newer ? aurore::getStr("playguard/tools/tile_newer", s.latest) : "";
}

settings_lines::Lines menu()
{
    settings_lines::Line help = about_screens::help_line([]() {
        return settings_lines::Lines{ settings_lines::opens("hp_first_steps", "sparkle", "playguard/onboarding/open"_i18n, {}, []() {
            klog::info("tab", "help: guide opened again");
            aurore::Application::pushActivity(new OnboardingActivity());
        }) };
    });
    settings_lines::Line dev = settings_lines::opens(about_rows::ID_DEV, "code", "playguard/dev/section"_i18n, {}, []() {
        klog::debug("tab", "about: developer section opened (developer mode {})", app::dev_mode());
        ui::open_screen(new DevTab(), "playguard/dev/section"_i18n);
    });
    dev.applies = app::dev_mode;
    // The credits besides the kit's (the developer, the interface, the family, the licence, the source).
    const about_rows::Credits credits = { { "playguard/about/credit_upstream"_i18n, "playguard/about/credit_upstream_value"_i18n },
                                          { "playguard/about/credit_fixes"_i18n, "anbingxi" } };
    return { about_screens::updates_line(newer_release), help, prefs_screens::logs_line(), dev,
             about_screens::credits_line(credits), about_screens::support_line() };
}
}   // namespace

AboutTab::AboutTab()
    : TabBase("xml/tab/about.xml", false), list(this), about(hooks())
{
    aurore::Box* column = this->list.content();
    about.add_hero(column);
    this->rows = std::make_unique<settings_rows::Rows>(column, menu());
    auto* made_in_france = new MadeInFrance();
    made_in_france->setMarginTop(32);
    made_in_france->setMarginBottom(8);
    column->addView(made_in_france);
    this->list.apply(this->rows->icons());
}

void AboutTab::refresh()
{
    klog::verbose("tab", "about: refresh");
    about.refresh();
    this->rows->refresh();
    this->list.sync();
    cadran::set_pill("");
}

aurore::View* AboutTab::create()
{
    return new AboutTab();
}

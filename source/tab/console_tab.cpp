// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "tab/console_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>

#include "action/game_notice.hpp"
#include "action/notices.hpp"
#include "activity/console_screens.hpp"
#include "activity/game_check_activity.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;

namespace
{
settings_lines::Lines menu()
{
    // Its state too when nothing is wrong; else left to the bell's reason (mark()).
    settings_lines::Line games = settings_lines::opens("cn_games", "gamepad", "playguard/tiles/games"_i18n, []() {
        const int checked = game_notice::checked_count();
        return checked < 0 || notices::count_of({ "games" }) > 0 ? std::string() : aurore::getStr("playguard/tools/games_ok", checked);
    }, []() {
        klog::debug("tab", "console: installed-games check opened");
        aurore::Application::pushActivity(new GameCheckActivity());
    });
    return { console_screens::versions_line(), games, console_screens::info_line() };
}
}   // namespace

ConsoleTab::ConsoleTab()
    : TabBase("xml/tab/console.xml"), list(this), rows(this->list.content(), menu())
{
    this->list.apply(this->rows.icons());
    // What the notification bell says is to do here, on its row.
    this->mark(this->rows.cell("cn_games"), { "games" });
    this->mark(this->rows.cell(console_screens::ID_INFO), { "sd_space", "patches" });
}

void ConsoleTab::refresh()
{
    perf::Timed timed("Console refresh");   // the diagnostic report's timings
    klog::verbose("tab", "console: refresh");
    this->rows.refresh();
    this->update_marks();   // a value gone leaves its place to the reason
    this->list.sync();
    cadran::set_pill("");
}

aurore::View* ConsoleTab::create()
{
    return new ConsoleTab();
}

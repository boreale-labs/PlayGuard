// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/moved_activity.hpp"

#include <string>
#include <vector>

#include "action/start_path.hpp"
#include "core/sim_env.h"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "view/section_list.hpp"

namespace
{
struct Setting
{
    const char* name;     // its key in the catalogs
    int         layout;   // the config::SCREENS_LAYOUT it moved in
};

struct Section
{
    int                  position;   // ui::tab
    const char*          name;
    std::vector<Setting> settings;
};

const std::vector<Section>& moved()
{
    static const std::vector<Section> SECTIONS = {
        { ui::tab::play_timer, "playguard/tabs/play_timer",
          { { "playguard/play_timer/perday/title", 2 }, { "playguard/play_timer/section_advanced", 2 }, { "playguard/tabs/clock", 1 } } },
        { ui::tab::protection, "playguard/tabs/protection",
          { { "playguard/restrictions/title", 2 }, { "playguard/security/pin", 2 }, { "playguard/console_lock/title", 2 }, { "playguard/forwarders/title", 2 } } },
        { ui::tab::connections, "playguard/tabs/connections",
          { { "playguard/sync/title", 2 }, { "playguard/server/title", 2 }, { "kit/component/title", 2 } } },
        { ui::tab::backups, "playguard/tabs/backups",
          { { "playguard/tools/section_backup", 2 }, { "playguard/history/title", 2 } } },
        { ui::tab::about, "playguard/tabs/about",
          { { "kit/log/screen", 2 }, { "playguard/tools/section_update", 1 } } },
    };
    return SECTIONS;
}
}   // namespace

bool MovedActivity::wanted_at_start()
{
    // Not for the simulator's measures, which are the screens' own (tests/perf/app.env)
    if (sim_env_flag("PLAYGUARD_SIM_NO_MOVED")) return false;
    return config::get().screens_seen < config::SCREENS_LAYOUT && config::loaded() != config::Loaded::Stuck && !config::shared_newer();
}

void MovedActivity::onContentAvailable()
{
    column->getParent()->setId("cadran_list");   // dressed here: Cadran does not lay it out again as a list
    if (aurore::View* trail = start_path::trail()) column->addView(trail, 0);
    for (const Section& section : moved()) {
        std::string names;
        for (const Setting& setting : section.settings)
            if (setting.layout > config::get().screens_seen) names += (names.empty() ? "" : ", ") + aurore::getStr(setting.name);
        if (!names.empty()) sections->addView(section_list::row(ui::tab::icon(section.position), aurore::getStr(section.name), names));
    }
    // The list takes the first focus: with a large text, the screen opens at its top.
    sections->setFocusable(true);
    sections->setHideHighlight(true);
    close_key->registerClickAction([this](aurore::View*) {
        this->close_screen();
        return true;
    });
    this->registerAction(aurore::getStr("kit/signin/continue"), aurore::BUTTON_B, [this](aurore::View*) {
        this->close_screen();
        return true;
    });
}

void MovedActivity::close_screen()
{
    klog::info("main", "where the settings went: read (layout {} -> {})", config::get().screens_seen, config::SCREENS_LAYOUT);
    config::get().screens_seen = config::SCREENS_LAYOUT;
    ui::save_config();
    aurore::Application::popActivity();
}

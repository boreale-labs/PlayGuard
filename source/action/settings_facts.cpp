// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/settings_facts.hpp"

#include <algorithm>

#include "app.hpp"
#include "action/switch2_agent.hpp"
#include "action/breaks_flow.hpp"
#include "action/console_lock.hpp"
#include "action/ha_update_flow.hpp"
#include "action/pt_logic.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/modules.hpp"
#include "util/paths.hpp"

namespace settings_facts
{

void timer(settings_rules::Facts& f, const PtState& pt)
{
    f.timer       = pt.fw_supported;
    f.timer_read  = pt.valid;
    f.configured  = pt.valid && pt_configured(pt.block);
    f.any_limit   = pt.valid && std::ranges::any_of(pt.day_min, [](uint16_t m) { return m != PT_DAY_NOLIMIT; });
    f.any_bedtime = pt_logic::bedtime_layout_ok(pt, ui::today_weekday())
                        ? std::ranges::any_of(pt.bed, [](const PtBedtime& b) { return b.on; })
                        : pt.bedtime_valid && pt.bedtime_enabled;
    f.suspends    = !pt.alarm_only;
    f.alarm_off   = pt.alarm_disabled_valid && pt.alarm_disabled;
    f.pauses_on   = breaks_flow::load().enabled;
    f.all_blocked = console_lock::active();
    f.advanced    = config::get().advanced;
}

void controls(settings_rules::Facts& f, const PctlStatus& s)
{
    f.pin_known    = s.pin_length_ok && s.pin_length > 0;
    f.no_pin       = s.pin_length_ok && s.pin_length == 0;
    f.protects     = config::get().pin_lock != "off";
    f.all_blocked  = console_lock::active();
    f.no_phone_app = s.pairing_active_ok && !s.pairing_active;
    f.level_set    = s.safety_level_ok && s.safety_level != PctlSafetyLevel_None;
    f.no_level     = s.safety_level_ok && s.safety_level == PctlSafetyLevel_None;
    f.custom_level = s.safety_level_ok && s.safety_level == PctlSafetyLevel_Custom && s.settings_ok;
}

void link(settings_rules::Facts& f, const SyncConf& conf)
{
    f.link          = conf.enabled;
    f.orders        = conf.policy != SyncPolicy_Off;
    f.games_sent    = conf.publish_games;
    f.hardware_sent = conf.publish_hardware;
    f.discovery     = conf.ha_discovery;
    f.integration   = !ha_update_flow::installed().empty();
}

void agent(settings_rules::Facts& f)
{
    // A kaiHEN plugin on a Switch 2, a sysmodule elsewhere.
    f.agent = app::switch2() ? switch2_agent::installed()
                             : modules::state(paths::sd_root(), modules::get(modules::Id::Agent)).installed;
}

bool on_this_model(settings_rules::Setting s)
{
    settings_rules::Facts f;
    f.switch2 = app::switch2();
    return settings_rules::applies(s, f);
}

}   // namespace settings_facts

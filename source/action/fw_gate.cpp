// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/fw_gate.hpp"
#include "core/fw_policy.h"

#include <utility>

#include <aurore.hpp>

#include "action/update_flow.hpp"
#include "activity/firmware_gate_activity.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/pctl_ops_c.hpp"
#include "util/update.hpp"
#include "util/validated_fw.hpp"
#include "core/sys_platform.h"

namespace fw_gate
{

namespace
{
const char* const NAMES[] = { "read_only", "probe", "risk" };

std::string s_choice;            // applied this session ("" before any choice)
bool        s_remembered = false;
bool        s_listed = false;   // the validated list names this firmware (this start)

bool from_name(const std::string& name, Choice* out)
{
    for (int i = 0; i < 3; i++)
        if (name == NAMES[i]) {
            *out = (Choice)i;
            return true;
        }
    return false;
}

void apply_session(Choice c)
{
    app::set_read_only(c != Choice::Risk);
    if (c == Choice::Probe) app::set_dev_mode(true, false);
    s_choice = NAMES[std::to_underlying(c)];
    klog::debug("fw_gate", "choice applied to this session: {} (read-only {})", s_choice, c != Choice::Risk ? "on" : "off");
}
}   // namespace

bool newer()
{
    SysInfo si;
    sysinfo_get(&si);
    const SysCompat compat = sysinfo_compat(&si);
    return compat == SysCompat_UntestedNewer || compat == SysCompat_Switch2Outside;
}

bool needed()
{
    return newer() && !validated_fw::in_effect();
}

std::string firmware()
{
    return ui::hos_text(sysinfo_hos_version());
}

std::string tested_max()
{
    return ui::hos_text(PCTL_FW_TESTED_MAX);
}

void check_validated()
{
    if (!newer()) return;
    const std::string console = sys_platform_get_is_switch2() ? "switch2" : "switch";
    s_listed = validated_fw::fetch(console, firmware(), app::version()) == validated_fw::Status::Validated;
}

void prepare()
{
    if (!newer()) {
        klog::verbose("fw_gate", "firmware {} is tested: no gate", firmware());
        return;
    }
    const auto& cfg = config::get();
    Choice c;
    const bool remembered = cfg.fw_gate_fw == firmware() && cfg.fw_gate_app == app::version() &&
                            from_name(cfg.fw_gate_choice, &c);
    // A choice the user made and had remembered stands over the list.
    validated_fw::set_in_effect(s_listed && !remembered);
    if (remembered) {
        app::set_read_only(true);
        apply_session(c);
        s_remembered = true;
        klog::info("fw_gate", "choice remembered for firmware {} and this version: {}", firmware(), cfg.fw_gate_choice);
    } else if (validated_fw::in_effect()) {
        klog::info("fw_gate", "firmware {} is validated: as a tested one, the tested range ends at {}", firmware(), tested_max());
    } else {
        klog::warn("fw_gate", "firmware {} is newer than the tested {}: read-only until a choice is made", firmware(), tested_max());
        app::set_read_only(true);
    }
}

void on_main_screen()
{
    if (!newer()) return;
    if (!needed()) {
        klog::debug("fw_gate", "main screen: validated firmware, no firmware screen");
        return;
    }
    if (!s_remembered) {
        klog::debug("fw_gate", "main screen: the firmware screen is pushed");
        ui::claim_start_screen("the firmware screen");   // first: nothing asked before it
        aurore::sync([]() { aurore::Application::pushActivity(new FirmwareGateActivity()); });
        return;
    }
    if (s_listed && app::read_only()) {
        // Kept read-only by their own choice: say the list would allow writes.
        ui::notify(aurore::getStr("playguard/fw_gate/validated_toast", firmware()));
        return;
    }
    update_flow::check_once([](const update_flow::Offer& o) {
        if (o.result.verdict != update::Verdict::UpdateSupports) {
            klog::debug("fw_gate", "update check: the offer does not support this firmware");
            return;
        }
        klog::info("fw_gate", "an update supporting firmware {} is offered: {}", firmware(), o.result.latest.version);
        ui::notify(aurore::getStr("playguard/fw_gate/update_toast", o.result.latest.version, firmware()));
    });
}

void apply(Choice choice, bool remember)
{
    klog::info("fw_gate", "choice made: {}, {}", NAMES[std::to_underlying(choice)], remember ? "remembered" : "for this session only");
    apply_session(choice);
    s_remembered = remember;
    auto& cfg = config::get();
    if (remember) {
        cfg.fw_gate_fw     = firmware();
        cfg.fw_gate_app    = app::version();
        cfg.fw_gate_choice = NAMES[std::to_underlying(choice)];
        ui::save_config();
    } else {
        forget();
    }
}

void forget()
{
    s_remembered = false;
    auto& cfg = config::get();
    if (cfg.fw_gate_fw.empty() && cfg.fw_gate_app.empty() && cfg.fw_gate_choice.empty()) return;
    klog::info("fw_gate", "remembered choice forgotten");
    cfg.fw_gate_fw.clear();
    cfg.fw_gate_app.clear();
    cfg.fw_gate_choice.clear();
    ui::save_config();
}

std::string summary()
{
    if (s_choice.empty()) return validated_fw::in_effect() ? "validated" : needed() ? "pending" : "none";
    return s_remembered ? s_choice + " (remembered)" : s_choice;
}

}   // namespace fw_gate

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/agent_checks.hpp"

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include <aurore.hpp>

#include "action/ntp_pick_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/settings_facts.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using sync_files::AgentSettings;

namespace agent_checks
{

namespace
{
bool allowed()
{
    if (pin_lock::allow_change()) return true;
    klog::info("sync", "agent setting change refused by the PIN gate");
    ui::notify(pin_lock::refusal_text());
    return false;
}

// Saved off the UI thread; the agent reads the file again by its date.
void save(const std::shared_ptr<AgentSettings>& shown, const AgentSettings& next)
{
    if (sync_files::agent_written_by_newer()) return ui::info("playguard/sync/agent_newer"_i18n);
    if (!allowed()) return;
    klog::info("sync", "agent settings changed: versions {}, clock {}", next.check_versions, next.check_clock);
    *shown = next;
    ui::write_later("agent.conf", [next]() {
        std::string error;
        if (sync_files::save_agent(next, &error)) return;
        klog::error("sync", "agent.conf not saved: {}", error);
        aurore::sync([error]() {
            ui::error("playguard/sync/save_err"_i18n + " — " + error);
            component_flow::changes().notify();   // the lines again, as the card has them
        });
    }, "agent.conf");
}

Line check(const char* id, const char* icon, const std::string& title, bool AgentSettings::*field, const std::shared_ptr<AgentSettings>& shown)
{
    return settings_lines::toggle(id, icon, title, [shown, field]() { return (*shown).*field; }, [shown, field](bool on) {
        AgentSettings next = *shown;
        next.*field = on;
        next.ntp_server = ntp_pick::current_server();   // the one the line under them shows
        save(shown, next);
    });
}
}   // namespace

component_flow::More more()
{
    settings_rules::Facts facts;
    settings_facts::agent(facts);
    if (!settings_rules::applies(settings_rules::Setting::AgentChecks, facts)) {
        klog::debug("sync", "no agent: its checks are not shown");
        return {};
    }
    // The agent starts from the server PlayGuard uses (region default included).
    static std::string followed;
    if (const std::string server = ntp_pick::current_server(); server != followed) ntp_pick::follow_agent(followed = server, nullptr);
    const auto shown = std::make_shared<AgentSettings>(sync_files::load_agent());
    Line versions = check("ag_versions", "search", "playguard/sync/agent_versions"_i18n, &AgentSettings::check_versions, shown);
    versions.help       = "playguard/help/agent_checks";
    versions.help_title = "playguard/sync/section_agent"_i18n;
    Line clock = check("ag_clock", "timer", "playguard/sync/agent_clock"_i18n, &AgentSettings::check_clock, shown);
    // The time server is PlayGuard's own (Network clock); the agent follows it.
    Line server = settings_lines::value("ag_ntp", "globe", "playguard/sync/agent_ntp"_i18n, []() { return ntp_pick::current_server(); }, [shown](std::function<void()> after) {
        if (!allowed()) return;
        ntp_pick::pick_server([shown, after = std::move(after)]() {
            *shown = sync_files::load_agent();
            after();
        });
    });
    server.applies = [shown]() { return shown->check_clock; };
    // What it looks up of Atmosphère, hekate and the firmware: none followed on a Switch 2.
    versions.applies = []() { return settings_facts::on_this_model(settings_rules::Setting::SystemNotices); };
    return { "playguard/sync/section_agent"_i18n, { versions, clock, server } };
}

}   // namespace agent_checks

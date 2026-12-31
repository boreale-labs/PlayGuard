// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/components_setup.hpp"

#include <aurore.hpp>
#include <functional>
#include <string>
#include <string_view>
#include <utility>

#include "action/agent_checks.hpp"
#include "action/agent_manage_flow.hpp"
#include "action/bundled_modules.hpp"
#include "action/component_flow.hpp"
#include "action/switch2_agent.hpp"
#include "action/history_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/rescue.hpp"
#include "action/sync_flow.hpp"
#include "ui/play_ui.hpp"
#include "util/agent_client.hpp"
#include "app.hpp"
#include "util/config.hpp"
#include "util/modules.hpp"
#include "util/pctl_ops_c.hpp"

#include "sync/agent_ipc.h"

using namespace aurore::literals;

namespace components_setup
{

namespace
{
void record(const std::string& title, const char* what)
{
    history_flow::record_event("module", "", aurore::getStr(std::string("playguard/modules/done/") + what, title));
}

// The PIN, as for a console change: the agent can change the console, and the
// recovery module can unlock it.
bool pin_given()
{
    if (pin_lock::allow_change()) return true;
    aurore::Logger::info("components: change refused, the PIN was not given");
    ui::notify(pin_lock::refusal_text());
    return false;
}

// What the Components screen may change.
bool allowed()
{
    // No Atmosphère under a Switch 2: nothing to install a module into.
    if (app::switch2()) {
        aurore::Logger::info("components: change refused, a Switch 2");
        ui::notify("playguard/common/switch2_blocked"_i18n);
        return false;
    }
    return pin_given();
}

// Whether the new agent answers: pg:agent registered and PlayGuard's Hello accepted.
sysmodule_flow::Answer answers(std::string& why)
{
    AgentHelloReply reply{};
    Result rc = 0;
    if (!agent_client::available() || !agent_client::open(&reply, &rc)) {
        aurore::Logger::verbose("components: the agent does not answer yet (rc 0x{:08X})", (unsigned)rc);
        return sysmodule_flow::Answer::Waiting;
    }
    const bool ok = reply.accepted;
    agent_client::close();
    reply.version[sizeof(reply.version) - 1] = '\0';
    if (ok) {
        aurore::Logger::info("components: the agent {} answers", reply.version);
        return sysmodule_flow::Answer::Yes;
    }
    aurore::Logger::warning("components: the agent {} refused PlayGuard's Hello, it speaks protocol {}", reply.version,
                            (int)reply.protocol);
    why = aurore::getStr("playguard/modules/agent/other_protocol", (int)reply.protocol);
    return sysmodule_flow::Answer::Refused;
}

void install_agent_hooks()
{
    auto& h = agent_manage_flow::hooks();
    h.bundle_dir = []() { return bundled_modules::dir(); };
    h.hold = [](bool on) { sync_flow::hold(on); };
    // The agent that was asked to leave is back already (the flow resumed it);
    // PlayGuard's own session again, or its own link when the agent is gone.
    // The kit's Switch 2 screen leaves releasing the hold to it too.
    h.link_back = []() {
        sync_flow::hold(false);
        sync_flow::reload();
    };
    h.record = [](const char* what) {
        record(modules::get(modules::Id::Agent).title, what);
        // Removed on purpose: the bell does not say it is gone (action/agent_watch).
        if (std::string_view(what) == "removed" && !config::get().agent_seen.empty()) {
            config::get().agent_seen.clear();
            ui::save_config();
        }
    };
    h.leave = [](std::function<void()> then) { sync_flow::agent_stopping(std::move(then)); };
    h.answers = answers;
    // The PIN only: the kit's Switch 2 screen asks it for the kaiHEN plugin.
    h.allowed = pin_given;
    // Its second contract with PlayGuard: without it, an agent of another
    // pg:agent would pass for a compatible one.
    h.ipc = AGENT_PROTOCOL;
}

component_flow::Entry rescue_entry()
{
    const modules::Module& module = modules::get(modules::Id::Rescue);
    component_flow::Entry  e;
    e.component = rescue::component();
    e.icon = "unlock";
    e.title = "playguard/modules/rescue/title"_i18n;
    e.about = "playguard/modules/rescue/about"_i18n;
    e.remove_text = "playguard/modules/rescue/remove_body"_i18n;
    e.contract.name = "playguard/modules/rescue/proof"_i18n;
    e.contract.value = [](int format) { return aurore::getStr("playguard/modules/rescue/proof_format", format); };
    e.contract.reads = e.contract.value(e.component.contract);
    e.carried = []() { return modules::bundled(bundled_modules::dir(), modules::get(modules::Id::Rescue)); };
    e.restart_pending = [](std::string* active) { return rescue::restart_pending(active); };
    e.active_build = [] { return rescue::active_build(); };
    e.allowed = allowed;
    e.record = [title = module.title](const char* what) {
        rescue::changed(what);
        record(title, what);
    };
    return e;
}
}   // namespace

void install()
{
    install_agent_hooks();
    // The sysmodule, unlike the plugin, is nothing a Switch 2 can take.
    component_flow::Entry agent = component_flow::agent_entry();
    agent.allowed = allowed;
    // The probe of this console's model only: the other one's runs nowhere here.
    component_flow::Entry probe = component_flow::probe_entry();
    probe.variants.clear();
    component_flow::set({ agent, rescue_entry(), probe });
    component_flow::set_more(agent_checks::more);
}

void open_agent()
{
    if (app::switch2()) return switch2_agent::open();
    install();
    component_flow::open();
}

}   // namespace components_setup

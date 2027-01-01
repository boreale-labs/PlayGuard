// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/folders_flow.hpp"

#include <aurore.hpp>
#include <chrono>
#include <string>
#include <thread>

#include "action/bundled_modules.hpp"
#include "action/rescue.hpp"
#include "activity/init_error_activity.hpp"
#include "app.hpp"
#include "app_id.h"
#include "bl_relay_nx.h"
#include "core/sysmodule_nx.h"
#include "sync/agent_ipc.h"
#include "util/agent_client.hpp"
#include "util/app_nro.hpp"
#include "util/folders_takeover.hpp"
#include "util/kaihen_plugin.hpp"
#include "util/kaihen_session.hpp"
#include "util/klog.hpp"
#include "util/launcher.hpp"
#include "util/modules.hpp"
#include "util/old_places.hpp"
#include "util/update.hpp"
#include "util/paths.hpp"

using namespace aurore::literals;

namespace folders_flow
{
namespace
{
using Lines = std::vector<std::pair<char, std::string>>;

app_rename::Report s_report;
Lines              s_lines;   // until the journal is open
bool               s_was_running = false;

void say(char level, const std::string& line) { s_lines.emplace_back(level, line); }

void pause_ms(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

// Whether the agent that runs speaks this build's protocol: it knows the new
// folder then, and is left as it is.
bool speaks_ours()
{
    AgentHelloReply reply{};
    if (!agent_client::available() || !agent_client::open(&reply)) return false;
    const bool ok = reply.accepted;
    agent_client::close();
    return ok;
}

// The sysmodule asked to leave the broker, then stopped. False when it still runs.
bool stop_sysmodule(uint64_t tid)
{
    if (bl_relay_available() && bl_relay_shutdown() == 0) {
        BlRelayInfo info;
        for (int i = 0; i < 20 && bl_relay_info(&info) == 0 && info.online; i++) pause_ms(250);
    }
    const Result rc = sysmodule_terminate(tid);
    if (R_SUCCEEDED(rc)) return true;
    say('E', std::format("the agent could not be stopped (0x{:08X})", (unsigned)rc));
    return false;
}

bool replace_sysmodule()
{
    const modules::Module& m     = modules::get(modules::Id::Agent);
    const std::string      root  = paths::sd_root();
    const modules::State   state = modules::state(root, m);
    if (!state.installed && !state.backup) {
        say('D', "no agent on the card");
        return true;
    }
    if (speaks_ours()) {
        say('D', "the agent that runs knows the new folder already");
        return true;
    }
    if (sysmodule_running(m.tid, nullptr)) {
        if (!stop_sysmodule(m.tid)) return false;
        s_was_running = true;
    }
    const modules::Bundle bundle = modules::bundled(bundled_modules::dir(), m);
    if (!bundle.present) {
        say('W', "this build carries no agent: the one on the card stays stopped until it is updated");
        s_was_running = false;
        return true;
    }
    if (bundle.sha256 == state.sha256) return true;
    const auto done = modules::install(root, m, bundle, true);
    if (!done) {
        // The old one is still there: it must not run on a moved folder.
        say('E', "the agent not replaced: " + done.error());
        if (s_was_running) sysmodule_launch(m.tid);
        s_was_running = false;
        return false;
    }
    say('I', "the agent " + bundle.version + " put in place of " + (state.version.empty() ? "an unknown one" : state.version));
    return true;
}

void settle_sysmodule(bool moved)
{
    const modules::Module& m     = modules::get(modules::Id::Agent);
    const std::string      root  = paths::sd_root();
    modules::State         state = modules::state(root, m);
    bool                   start = s_was_running;
    if (state.backup) {
        if (moved) modules::confirm(root, m);
        else if (const auto back = modules::rollback(root, m); !back) say('E', "the agent before not put back: " + back.error());
        else say('I', "the agent before put back, the folder not moved");
        // A cut between the two: started again if it starts with the console.
        start = start || state.at_boot;
    }
    if (!start || sysmodule_running(m.tid, nullptr)) return;
    if (const Result rc = sysmodule_launch(m.tid); R_FAILED(rc))
        say('W', std::format("the agent not started (0x{:08X}): it starts with the console", (unsigned)rc));
    else
        say('I', "the agent started again");
}

// kaiHEN's plugin: whether its last request ended well.
bool wait_action()
{
    uint32_t out = 0;
    for (int i = 0; i < 40; i++) {
        if (kaihen_session::action_done(&out)) return out == 0;
        pause_ms(250);
    }
    return false;
}

bool replace_plugin()
{
    const std::string      name  = kaihen_plugin::AGENT, root = paths::sd_root();
    const sysmodule::State state = kaihen_plugin::state(root, name);
    if (!state.installed) return true;
    if (speaks_ours()) return true;
    if (kaihen_session::running(name) == kaihen_session::Run::Yes) {
        if (kaihen_session::stop(name) != 0 || !wait_action()) {
            say('E', "the agent's plugin could not be stopped");
            return false;
        }
        s_was_running = true;
    }
    const sysmodule::Bundle bundle = kaihen_plugin::bundled(bundled_modules::dir() + "/agent-switch2", name);
    if (!bundle.present || bundle.sha256 == state.sha256) return true;
    std::string why;
    if (!kaihen_plugin::install(root, name, bundle, &why)) {
        say('E', "the agent's plugin not replaced: " + why);
        return false;
    }
    say('I', "the agent's plugin " + bundle.version + " put in place");
    return true;
}

void settle_plugin()
{
    if (!s_was_running) return;
    if (kaihen_session::start(kaihen_plugin::AGENT) != 0 || !wait_action())
        say('W', "the agent's plugin not started: kaiHEN starts it at its next launch");
    else
        say('I', "the agent's plugin started again");
}

std::string from_dir() { return paths::earlier_data_dir_of(APP_ID); }

class StopActivity : public InitErrorActivity
{
  public:
    StopActivity() : InitErrorActivity(0) {}
    void onContentAvailable() override
    {
        InitErrorActivity::onContentAvailable();
        static_cast<aurore::Label*>(this->getView("error_headline"))->setText("playguard/folders/stopped_title"_i18n);
        static_cast<aurore::Label*>(this->getView("error_body"))->setText("playguard/folders/stopped_body"_i18n);
        this->getView("error_code")->setVisibility(aurore::Visibility::GONE);
        this->getView("error_fw")->setVisibility(aurore::Visibility::GONE);
    }
};
}   // namespace

bool take_data()
{
    folders_takeover::Agent agent;
    agent.replace = []() { return app::switch2() ? replace_plugin() : replace_sysmodule(); };
    agent.settle  = [](bool moved) { app::switch2() ? settle_plugin() : settle_sysmodule(moved); };
    s_report = folders_takeover::carry(from_dir(), paths::data_dir_of(APP_ID), agent);
    return s_report.state != app_rename::State::Stopped;
}

bool waiting() { return s_report.state == app_rename::State::Waiting; }

void stop_screen()
{
    if (!aurore::Application::init()) return;
    aurore::Application::createWindow("playguard/title"_i18n);
    aurore::Application::pushActivity(new StopActivity(), aurore::TransitionAnimation::NONE);
    while (aurore::Application::mainLoop()) {
    }
}

void log_data()
{
    app_rename::log(s_report);
    for (const auto& [level, line] : s_lines) {
        switch (level) {
        case 'E': klog::error("takeover", "{}", line); break;
        case 'W': klog::warn("takeover", "{}", line); break;
        case 'I': klog::info("takeover", "{}", line); break;
        default: klog::debug("takeover", "{}", line); break;
        }
    }
    s_lines.clear();
}

bool take_nro()
{
    if (waiting()) return false;
    const app_nro::Report report = app_nro::take(paths::sd_root(), app::self_path(), app::version());
    app_nro::log(report);
    if (report.launch.empty()) return false;
    if (!launcher::can_launch() || !launcher::launch_nro(report.launch, app::open_route())) {
        klog::warn("takeover", "{} cannot be started from here: going on", report.launch);
        return false;
    }
    klog::info("takeover", "starting {}", report.launch);
    return true;
}

void tidy_old_places()
{
    if (waiting()) return;
    const folders_takeover::Old old = folders_takeover::still_used(paths::data_dir());
    folders_takeover::keep_gates(from_dir(), paths::data_dir(), old);
    if (old.nro)
        folders_takeover::hand_over(paths::sd_root(), app::self_path(), app::version());
    else if (!old.unknown)
        app_nro::log(app_nro::remove_earlier(paths::sd_root(), app::self_path(), app::version()));
}

size_t finish()
{
    size_t                 changed = folders_takeover::rewrite_icons(paths::data_dir());
    if (app::switch2()) return changed;   // no recovery module there, even with a Switch 1's on the card
    const modules::Module& m       = modules::get(modules::Id::Rescue);
    const std::string      root    = paths::sd_root();
    const modules::State   state   = modules::state(root, m);
    if (!state.installed) return changed;
    // A module of this number or a later one looks in the new folder already.
    if (state.source == "playguard-rescue" && !state.version.empty() &&
        update::compare_versions(state.version, old_places::RESCUE_SINCE) >= 0)
        return changed;
    const modules::Bundle bundle = modules::bundled(bundled_modules::dir(), m);
    if (!bundle.present || bundle.sha256 == state.sha256) return changed;
    if (const auto done = modules::install(root, m, bundle, false); !done) {
        klog::error("takeover", "the recovery module not replaced, it still looks in the old folder: {}", done.error());
        return changed;
    }
    klog::info("takeover", "the recovery module {} put in place, used from the next start of the console", bundle.version);
    aurore::sync([]() {
        rescue::changed("updated");
        aurore::Application::notify("playguard/folders/rescue_moved"_i18n);
    });
    return changed + 1;
}

}   // namespace folders_flow

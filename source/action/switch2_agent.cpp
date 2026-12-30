// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/switch2_agent.hpp"

#include <aurore.hpp>
#include <functional>
#include <utility>

#include "action/bundled_modules.hpp"
#include "action/history_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/sync_flow.hpp"
#include "activity/settings_activity.hpp"
#include "core/console_info.h"
#include "ui/play_ui.hpp"
#include "util/hen.hpp"
#include "util/hen_plugin.hpp"
#include "util/klog.hpp"
#include "util/modules.hpp"
#include "util/paths.hpp"

using namespace aurore::literals;

namespace switch2_agent
{

namespace
{
using settings_lines::Line;
using settings_lines::Lines;

constexpr long POLL_MS    = 500;
constexpr int  POLL_TRIES = 80;   // kaiHEN may wait for a game launch first
constexpr Result TIMED_OUT = 0xEA01;   // the kernel's "timed out"
constexpr Result STILL_CLOSING = 0xd5c;   // KAIHEN_RESULT_PLUGIN_STILL_RUNNING: asked to close, not gone after 5 s

bool s_busy = false;

std::string name()
{
    return hen_plugin::AGENT;
}

hen_plugin::State on_card()
{
    return hen_plugin::state(paths::sd_root(), name());
}

hen_plugin::Bundle carried()
{
    return hen_plugin::bundled(bundled_modules::dir() + "/agent-switch2", name());
}

void record(const char* what)
{
    history_flow::record_event("module", "",
                               aurore::getStr(std::string("playguard/modules/done/") + what,
                                              modules::get(modules::Id::Agent).title));
}

// Read once: what runs only changes with a restart.
ConsoleKaihen support()
{
    static const ConsoleKaihen s = []() {
        const ConsoleKaihen read = console_kaihen_support_read();
        if (read == ConsoleKaihen_Old || read == ConsoleKaihen_Restart)
            klog::warn("agent", "Switch 2: kaiHEN older than {}{}: the agent is not started", CONSOLE_KAIHEN_MIN,
                       read == ConsoleKaihen_Restart ? " is running (the card is newer: restart)" : "");
        else
            klog::debug("agent", "Switch 2: kaiHEN {}", read == ConsoleKaihen_Ok ? "supported" : "release not known");
        return read;
    }();
    return s;
}

// What to tell instead of starting it: the state's words and the explanation.
// Empty keys when kaiHEN is new enough, or nothing says it is not.
struct Need
{
    const char* state = nullptr;
    const char* body  = nullptr;
};
Need need()
{
    if (support() == ConsoleKaihen_Restart) return { "playguard/agent2/kaihen_restart", "playguard/agent2/kaihen_restart_body" };
    if (support() == ConsoleKaihen_Old || hen::running(name()) == hen::Run::TooOld)
        return { "playguard/agent2/kaihen_needed", "playguard/agent2/kaihen_needed_body" };
    return {};
}

void explain(const std::function<void()>& after)
{
    const Need n = need();
    klog::debug("agent", "Switch 2: explaining: {}", n.body ? n.body : "what the agent does");
    ui::info(aurore::getStr(n.body ? n.body : "playguard/agent2/about"));
    after();
}

bool allowed()
{
    if (s_busy) {
        ui::notify("playguard/agent2/busy"_i18n);
        return false;
    }
    if (pin_lock::allow_change()) return true;
    ui::notify(pin_lock::refusal_text());
    return false;
}

// kaiHEN's answer to a start or a stop, then `done` (UI thread).
void follow(int left, std::function<void(Result)> done)
{
    Result rc = 0;
    if (hen::action_done(&rc)) return done(rc);
    if (left <= 0) return done(TIMED_OUT);
    aurore::delay(POLL_MS, [left, done = std::move(done)]() { follow(left - 1, done); });
}

void ended(Result rc, const std::string& ok, const char* what, const std::function<void()>& after)
{
    s_busy = false;
    sync_flow::hold(false);
    sync_flow::reload();
    if (R_SUCCEEDED(rc)) {
        ui::notify(ok);
        record(what);
    } else if (rc == STILL_CLOSING) {
        klog::info("agent", "Switch 2: the agent is still closing");
        ui::info("playguard/agent2/still_closing"_i18n);
    } else {
        klog::warn("agent", "Switch 2: {} failed: 0x{:08X}", what, (unsigned)rc);
        ui::error("playguard/agent2/failed"_i18n, rc);
    }
    if (after) after();
}

void start_now(std::function<void()> after)
{
    s_busy = true;
    const Result rc = hen::start(name());
    const auto done = [after](Result r) { ended(r, "playguard/agent2/started"_i18n, "started", after); };
    if (R_FAILED(rc)) return done(rc);
    follow(POLL_TRIES, done);
}

// PlayGuard's session on it ends first, then kaiHEN asks it to leave.
void stop_then(std::function<void(Result)> done)
{
    s_busy = true;
    sync_flow::hold(true);
    sync_flow::agent_stopping([done = std::move(done)]() {
        const Result rc = hen::stop(name());
        if (R_FAILED(rc)) return done(rc);
        follow(POLL_TRIES, done);
    });
}

std::string state_text()
{
    const bool     installed = on_card().installed;
    const hen::Run run       = installed ? hen::running(name()) : hen::Run::No;
    klog::verbose("agent", "Switch 2: installed {}, running state {}", installed, static_cast<int>(run));
    if (run == hen::Run::Yes) return "playguard/agent2/running"_i18n;
    if (const Need n = need(); n.state) return aurore::getStr(n.state);
    if (!installed) return "playguard/agent2/not_installed"_i18n;
    if (run == hen::Run::No) return "playguard/agent2/stopped"_i18n;
    return "playguard/agent2/no_hen"_i18n;
}

void install(std::function<void()> after)
{
    if (!allowed()) return;
    const hen_plugin::Bundle b = carried();
    const bool               update = on_card().installed;
    std::string              error;
    if (!hen_plugin::install(paths::sd_root(), name(), b, &error)) {
        klog::error("agent", "Switch 2: install failed: {}", error);
        ui::error("playguard/agent2/failed"_i18n + " — " + error);
        return;
    }
    record(update ? "updated" : "installed");
    ui::notify("playguard/agent2/installed_ok"_i18n);
    if (after) after();
}

void remove_files(const std::function<void()>& after)
{
    std::string error;
    if (!hen_plugin::remove(paths::sd_root(), name(), &error)) ui::error("playguard/agent2/failed"_i18n + " — " + error);
    else {
        record("removed");
        ui::notify("playguard/agent2/removed_ok"_i18n);
    }
    if (after) after();
}

Lines lines()
{
    Lines out;
    out.push_back(settings_lines::value("s2_state", "chip", "playguard/agent2/state"_i18n, state_text,
                                        [](std::function<void()> after) { explain(after); }));
    out.push_back(settings_lines::value("s2_hen", "bolt", "kaiHEN", hen_release,
                                        [](std::function<void()> after) { explain(after); }));

    Line put = settings_lines::value(
        "s2_install", "download", "playguard/agent2/install"_i18n, []() { return carried().version; },
        [](std::function<void()> after) { install(std::move(after)); });
    put.applies = []() {
        const hen_plugin::Bundle b = carried();
        const hen_plugin::State  s = on_card();
        return b.present && (!s.installed || hen_plugin::differs(s, b));
    };
    put.named = []() { return on_card().installed ? "playguard/agent2/update"_i18n : "playguard/agent2/install"_i18n; };
    out.push_back(put);

    Line start = settings_lines::value("s2_start", "bolt", "playguard/agent2/start"_i18n, {}, [](std::function<void()> after) {
        if (!allowed()) return;
        if (need().state) return explain(after);
        ui::confirm_danger("playguard/agent2/start_body"_i18n, "playguard/agent2/start"_i18n,
                           [after]() { start_now(after); });
    });
    start.applies = []() { return on_card().installed && !need().state && hen::running(name()) == hen::Run::No; };
    out.push_back(start);

    Line stop = settings_lines::value("s2_stop", "stop", "playguard/agent2/stop"_i18n, {}, [](std::function<void()> after) {
        if (!allowed()) return;
        stop_then([after](Result rc) { ended(rc, "playguard/agent2/stopped_ok"_i18n, "stopped", after); });
    });
    stop.applies = []() { return hen::running(name()) == hen::Run::Yes; };
    out.push_back(stop);

    Line remove = settings_lines::value("s2_remove", "trash", "playguard/agent2/remove"_i18n, {}, [](std::function<void()> after) {
        if (!allowed()) return;
        ui::confirm_danger("playguard/agent2/remove_body"_i18n, "playguard/agent2/remove"_i18n, [after]() {
            if (hen::running(name()) != hen::Run::Yes) return remove_files(after);
            stop_then([after](Result rc) {
                if (R_FAILED(rc)) return ended(rc, "", "stopped", after);
                s_busy = false;
                sync_flow::hold(false);
                sync_flow::reload();
                remove_files(after);
            });
        });
    });
    remove.applies = []() { return on_card().installed; };
    out.push_back(remove);
    return out;
}
}   // namespace

std::string hen_release()
{
    // Read once: the release only changes with a restart.
    static const std::string text = []() -> std::string {
        ConsoleLive live;
        console_live_init(&live);
        console_live_read(&live);
        if (!live.kaihen[0]) return "—";
        const std::string fork = live.kaihen_fork;
        if (fork == "sean") return std::string(live.kaihen) + " (Sean)";
        if (fork == "okaihen" || fork == "ouncebrew") return std::string(live.kaihen) + " (" + fork + ")";
        return aurore::getStr("playguard/agent2/unknown_fork", std::string(live.kaihen));
    }();
    return text;
}

std::string summary()
{
    return state_text();
}

bool kaihen_todo()
{
    return need().state != nullptr;
}

void open()
{
    SettingsActivity::open({ .id = "agent_switch2", .title = modules::get(modules::Id::Agent).title, .lines = lines() });
}

}   // namespace switch2_agent

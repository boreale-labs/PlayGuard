// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "tab/connections_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <chrono>
#include <memory>
#include <string>
#include <utility>

#include "action/component_flow.hpp"
#include "action/components_setup.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/message_links.hpp"
#include "action/switch2_agent.hpp"
#include "action/sync_flow.hpp"
#include "action/linked_flow.hpp"
#include "activity/lantern_server_activity.hpp"
#include "activity/linked_consoles_activity.hpp"
#include "activity/settings_activity.hpp"
#include "activity/sync_activity.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "app.hpp"
#include "util/component_install.hpp"
#include "util/klog.hpp"
#include "util/launcher.hpp"
#include "util/modules.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;
using boreale_apps_logic::App;
using settings_lines::Line;
using settings_lines::Lines;

namespace
{
constexpr const char* CALM = "cadran/text2";
constexpr const char* TODO = "cadran/amber";
constexpr const char* GOOD = "cadran/teal";

void open_homebrew(const App& app)
{
    klog::debug("tab", "connections: homebrew {} pressed (nro '{}', can launch {})", app.module, app.nro, launcher::can_launch());
    if (!app.nro.empty() && launcher::can_launch() && launcher::launch_nro(app.nro)) {
        aurore::Logger::info("boreale: opens {} ({})", app.module, app.nro);
        aurore::Application::quit();   // hbloader starts it as soon as PlayGuard exits
        return;
    }
    klog::warn("tab", "connections: {} not launched from here, manual opening explained", app.module);
    ui::info(aurore::getStr("playguard/boreale/open_manual", app.name));
}

// The other homebrews, each with its version: Pulka's own sign, a gamepad for the rest.
void open_homebrews(const std::vector<App>& apps)
{
    klog::debug("tab", "connections: {} other homebrew(s) shown", apps.size());
    Lines lines;
    for (const App& app : apps)
        lines.push_back(settings_lines::value("bo_" + app.module, app.module == "pulka" ? "shelf" : "gamepad", app.name, [version = app.version]() {
            return version.empty() ? std::string() : aurore::getStr("playguard/cadran/about/version", version);
        }, [app](std::function<void()>) { open_homebrew(app); }));
    SettingsActivity::open({ .id = "homebrews", .title = "playguard/boreale/others"_i18n, .lines = std::move(lines) });
}
}   // namespace

ConnectionsTab::ConnectionsTab()
    : TabBase("xml/tab/connections.xml", false), list(this), rows(this->list.content(), this->menu())
{
    this->list.apply(this->rows.icons());
    this->mark(this->rows.cell("bh_server"), { "server_backup" });
    // The list again: built anew when the language changed, its words are to be
    // read in the new one. Before the line says anything.
    components_setup::install();
    // Read again every second while this tab is on top: coming back from the
    // components' screen shows what it just did.
    this->enable_auto_refresh(1000);
}

Lines ConnectionsTab::menu()
{
    Line homebrews = settings_lines::opens("bh_homebrews", "gamepad", "playguard/boreale/others"_i18n, [this]() {
        std::vector<std::string> names;
        for (const App& app : this->others) names.push_back(app.name);
        return settings_lines::summary(names);
    }, [this]() { open_homebrews(this->others); });
    homebrews.applies = [this]() { return !this->others.empty(); };
    // The kit's screen, shared with the other apps; the PIN and the history are
    // PlayGuard's (action/components_setup). None on a Switch 2: no Atmosphère.
    Line components = settings_lines::opens("bh_components", "bolt", "kit/component/title"_i18n, {}, []() { component_flow::open(); });
    components.applies = []() { return !app::switch2(); };
    // Its agent is a kaiHEN plugin instead (action/switch2_agent).
    Line plugin = settings_lines::opens("bh_agent2", "bolt", modules::get(modules::Id::Agent).title, {}, []() { switch2_agent::open(); });
    plugin.applies = []() { return app::switch2(); };
    // The consoles of the same broker this one shares its play time with.
    Line linked = settings_lines::opens("bh_linked", "users", "playguard/linked/title"_i18n, []() { return linked_flow::summary(linked_flow::recent()); }, []() {
        klog::debug("tab", "connections: linked consoles opened");
        aurore::Application::pushActivity(new LinkedConsolesActivity());
    });
    linked.todo = []() {
        bool todo = false;
        linked_flow::summary(linked_flow::recent(), &todo);
        return todo;
    };
    return { settings_lines::opens("bh_remote", "home", "playguard/sync/title"_i18n, {}, []() { aurore::Application::pushActivity(new SyncActivity()); }),
             linked,
             settings_lines::opens("bh_server", "server", "playguard/server/title"_i18n, {}, []() { aurore::Application::pushActivity(new LanternServerActivity()); }),
             components,
             plugin,
             homebrews };
}

void ConnectionsTab::say(const char* row, const std::string& value, const char* color)
{
    aurore::DetailCell* cell = this->rows.cell(row);
    ui::set_detail(cell, value);
    cell->detail->setThemeColor("textColor", color);
}

void ConnectionsTab::refresh()
{
    perf::Timed timed("Connections refresh");   // the diagnostic report's timings
    klog::verbose("tab", "connections: refresh");
    cadran::set_pill("");
    this->show_link();
    // The rest reads the SD card (the components' state, the homebrews' list) on the
    // UI thread: not every second, every three (and at once on the first call).
    if (!sd_gate.due(std::chrono::milliseconds(3000))) {
        aurore::Logger::verbose("connections: SD card not read again yet");
        return;
    }
    aurore::Logger::verbose("connections: SD card read for the components and the homebrews");
    this->show_components();
    bool              todo   = false;
    const std::string server = LanternServerActivity::summary(todo);
    // Its unread messages first: they are what one opens it for.
    const std::string unread = !todo && message_links::shown() ? message_links::detail() : "";
    this->say("bh_server", unread.empty() ? server : unread, todo ? TODO : CALM);
    lantern_server_flow::look(this->server_changed());
    message_links::look(this->server_changed());
    this->read_homebrews();
    this->rows.refresh();
    this->list.sync();
}

// The link, in a word: green while it is up, amber when it should be and is not.
void ConnectionsTab::show_link()
{
    const sync_flow::Status st = sync_flow::status();
    const bool online = st.running && st.link.state == SyncLink_Online;
    const bool going  = st.running && st.link.state == SyncLink_Connecting;
    this->say("bh_remote", sync_flow::state_text(), online ? GOOD : st.enabled && !going ? TODO : CALM);
}

// The component with something to do, in amber (their names when there are
// several); else those installed.
void ConnectionsTab::show_components()
{
    if (app::switch2()) return this->say("bh_agent2", switch2_agent::summary(), switch2_agent::kaihen_todo() ? TODO : CALM);
    std::vector<std::string> news, names, installed;
    for (const component_flow::Entry* e : component_flow::entries()) {
        const char*       color = nullptr;
        const std::string text  = component_flow::summary(*e, &color);
        const bool        warn  = color && std::string(color) == TODO;
        klog::debug("tab", "connections: {}: {} (to do: {})", e->title, text, warn);
        if (warn) {
            names.push_back(e->title);
            news.push_back(e->title + ": " + text);
        }
        if (!e->component.developer_only && component_install::state(paths::sd_root(), e->component).installed) installed.push_back(e->title);
    }
    if (!news.empty()) return this->say("bh_components", news.size() == 1 ? news.front() : settings_lines::summary(names), TODO);
    this->say("bh_components", installed.empty() ? kit_text::str("component/not_installed") : settings_lines::summary(installed), CALM);
}

// refresh(), the server said again at once: it is read from the SD card.
std::function<void()> ConnectionsTab::server_changed()
{
    return ui::guarded(this->alive, [this]() {
        this->sd_gate.invalidate();
        this->refresh();
    });
}

aurore::View* ConnectionsTab::create()
{
    return new ConnectionsTab();
}

namespace
{
struct PrefetchedApps
{
    std::vector<boreale_apps_logic::App> apps;
    std::chrono::steady_clock::time_point at;
};
std::shared_ptr<PrefetchedApps> s_prefetched;   // main thread only
}   // namespace

void ConnectionsTab::prefetch_apps(std::function<void()> done)
{
    ui::in_background("homebrews list", [done]() {
        auto read = std::make_shared<PrefetchedApps>();
        const auto start = std::chrono::steady_clock::now();
        read->apps = boreale_apps_logic::installed(paths::sd_root());
        read->at   = std::chrono::steady_clock::now();
        klog::debug("tab", "connections: {} homebrew(s) listed in the background", read->apps.size());
        aurore::Logger::debug("connections: {} homebrew(s) listed in {:.1f} ms", read->apps.size(),
                              std::chrono::duration<double, std::milli>(read->at - start).count());
        if (ui::quitting()) return;
        aurore::sync([read, done]() {
            s_prefetched = read;
            done();
        });
    });
}

void ConnectionsTab::read_homebrews()
{
    std::vector<App> apps;
    if (s_prefetched && std::chrono::steady_clock::now() - s_prefetched->at < std::chrono::seconds(30)) {
        apps = std::move(s_prefetched->apps);
        aurore::Logger::verbose("connections: list taken from the start-up reading");
    } else {
        apps = boreale_apps_logic::installed(paths::sd_root());
    }
    s_prefetched.reset();   // used, or too old
    std::erase_if(apps, [](const App& app) { return app.self; });
    if (apps.size() != this->others.size()) klog::debug("tab", "connections: {} other homebrew(s), {} before", apps.size(), this->others.size());
    this->others = std::move(apps);
}

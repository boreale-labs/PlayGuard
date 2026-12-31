// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/settings_facts.hpp"
#include "tab/connections_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <chrono>
#include <memory>
#include <string>
#include <utility>

#include "action/component_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/works_with_flow.hpp"
#include "action/components_setup.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/message_links.hpp"
#include "action/server_screen.hpp"
#include "action/servers_flow.hpp"
#include "action/switch2_agent.hpp"
#include "action/sync_flow.hpp"
#include "action/linked_flow.hpp"
#include "activity/linked_apps_activity.hpp"
#include "activity/linked_consoles_activity.hpp"
#include "activity/settings_activity.hpp"
#include "activity/sync_activity.hpp"
#include "activity/universe_activity.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "app.hpp"
#include "util/component_install.hpp"
#include "util/klog.hpp"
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
}   // namespace

ConnectionsTab::ConnectionsTab()
    : TabBase("xml/tab/connections.xml", false), list(this), rows(this->list.content(), this->menu())
{
    this->list.apply(this->rows.icons());
    this->mark(this->rows.cell("sl_servers"), { "server_backup" });
    // The list again: built anew when the language changed, its words are to be
    // read in the new one. Before the line says anything.
    components_setup::install();
    // Read again every second while this tab is on top: coming back from the
    // components' screen shows what it just did.
    this->enable_auto_refresh(1000);
}

Lines ConnectionsTab::menu()
{
    // The kit's screen: the other homebrews of this console and Boréale's sites.
    Line universe = settings_lines::opens("bh_universe", "globe", kit_text::str("universe/title"), [this]() {
        std::vector<std::string> names;
        for (const App& app : this->others) names.push_back(app.name);
        return settings_lines::summary(names);
    }, []() {
        klog::debug("tab", "connections: the Boréale universe opened");
        aurore::Application::pushActivity(new UniverseActivity());
    });
    // The kit's screen, shared with the other apps; the PIN and the history are
    // PlayGuard's (action/components_setup). No line with nothing to list: on a
    // Switch 2, the probe alone, in developer mode.
    Line components = settings_lines::opens("bh_components", "bolt", "kit/component/title"_i18n, {}, []() { component_flow::open(); });
    components.applies = []() { return !component_flow::entries().empty(); };
    // Its agent is a kaiHEN plugin instead (action/switch2_agent).
    Line plugin = settings_lines::opens("bh_agent2", "bolt", modules::get(modules::Id::Agent).title, {}, []() { switch2_agent::open(); });
    plugin.applies = []() { return settings_facts::on_this_model(settings_rules::Setting::KaihenPlugin); };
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
    // The apps of other authors that use the console's link: the kit's screen,
    // behind the parent's code, as every change it makes (screen_hooks).
    Line apps = settings_lines::opens("bh_linked_apps", "shield", kit_text::str("linked/title"), []() { return LinkedAppsActivity::summary(); }, []() {
        if (!pin_lock::confirm()) {
            klog::info("tab", "connections: linked apps refused: no PIN");
            return ui::refuse(pin_lock::refusal_text());
        }
        klog::debug("tab", "connections: linked apps opened");
        aurore::Application::pushActivity(new LinkedAppsActivity());
    });
    apps.todo = []() {   // an app waits for the parent's answer
        const char* color = nullptr;
        LinkedAppsActivity::summary(&color);
        return color && std::string(color) == TODO;
    };
    return { settings_lines::opens("bh_remote", "home", "playguard/sync/title"_i18n, {}, []() { aurore::Application::pushActivity(new SyncActivity()); }),
             linked,
             server_screen::line(),
             components,
             plugin,
             apps,
             // What goes with PlayGuard, ours and other authors' (the kit's screen).
             works_with_flow::line(),
             universe };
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
    servers_flow::look();
    message_links::look(this->server_changed());
    lantern_server_flow::look(this->server_changed());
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
    std::string said = sync_flow::state_text();
    if (st.unencrypted) said += " · " + kit_text::str("clear/pill");
    this->say("bh_remote", said, st.unencrypted || (st.enabled && !going && !online) ? TODO : online ? GOOD : CALM);
}

// The component with something to do, in amber (their names when there are
// several); else those installed.
void ConnectionsTab::show_components()
{
    if (app::switch2()) this->say("bh_agent2", switch2_agent::summary(), switch2_agent::kaihen_todo() ? TODO : CALM);
    const std::vector<const component_flow::Entry*> entries = component_flow::entries();
    if (entries.empty()) return;
    // A developer's tool is named only when the list holds nothing else (a Switch 2).
    bool tools_only = true;
    for (const component_flow::Entry* e : entries) tools_only &= e->component.developer_only;
    std::vector<std::string> news, names, installed;
    for (const component_flow::Entry* e : entries) {
        const char*       color = nullptr;
        const std::string text  = component_flow::summary(*e, &color);
        const bool        warn  = color && std::string(color) == TODO;
        klog::debug("tab", "connections: {}: {} (to do: {})", e->title, text, warn);
        if (warn) {
            names.push_back(e->title);
            news.push_back(e->title + ": " + text);
        }
        if ((tools_only || !e->component.developer_only) && component_install::state(paths::sd_root(), e->component).installed) installed.push_back(e->title);
    }
    if (!news.empty()) return this->say("bh_components", news.size() == 1 ? news.front() : settings_lines::summary(names), TODO);
    this->say("bh_components", installed.empty() ? kit_text::str("component/not_installed") : settings_lines::summary(installed), CALM);
}

// refresh() at once: what a server has to say is read from the SD card.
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

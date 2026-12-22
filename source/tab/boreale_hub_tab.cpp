// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "tab/boreale_hub_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <chrono>
#include <memory>

#include "action/component_flow.hpp"
#include "action/components_setup.hpp"
#include "action/sync_flow.hpp"
#include "activity/sync_activity.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/launcher.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;

namespace
{
// The remote link's state ("Online", "Offline", "Off").
std::string remote_state()
{
    const sync_flow::Status link = sync_flow::status();
    if (!link.enabled) return "playguard/sync/state_off"_i18n;
    const std::string text = link.running && link.link.state == SyncLink_Online ? "playguard/sync/state_online"_i18n
                                                                                : "playguard/sync/state_offline"_i18n;
    // Held by the agent: said, so that the two sections of this tab read as one.
    return link.agent ? aurore::getStr("playguard/sync/state_agent", text) : text;
}
}   // namespace

BorealeHubTab::BorealeHubTab()
    : TabBase("xml/tab/boreale_hub.xml"), list(this)
{
    remote->registerClickAction([](aurore::View*) {
        klog::debug("tab", "hub: remote access screen opened");
        aurore::Application::pushActivity(new SyncActivity());
        return true;
    });
    components->registerClickAction([](aurore::View*) {
        // The screen is the kit's, shared with the other apps; the PIN and the
        // history are PlayGuard's (action/components_setup).
        klog::debug("tab", "hub: components screen opened");
        component_flow::open();
        return true;
    });
    // As Console's: tiles (actions: their words under the title), the components'
    // in amber when one has something to do.
    this->list.tiles({ { "bh_remote", "server" } }, false);
    this->list.tiles({ { "bh_components", "bolt" } }, false);
    this->list.apply({});
    // The list again: built anew when the language changed, its words are to be
    // read in the new one. Before the tile says anything.
    components_setup::install();
    // Read again every second while this tab is on top: coming back from the
    // components' screen shows what it just did.
    this->enable_auto_refresh(1000);
}

void BorealeHubTab::refresh()
{
    perf::Timed timed("Boreale hub refresh");   // the diagnostic report's timings
    klog::verbose("tab", "hub: refresh");
    remote->setDetailText(remote_state());
    // The rest reads the SD card (the components' state, the homebrews' list) on the
    // UI thread: not every second, every three (and at once on the first call).
    if (!sd_gate.due(std::chrono::milliseconds(3000))) {
        aurore::Logger::verbose("hub: SD card not read again yet");
        cadran::set_pill("");
        return;
    }
    aurore::Logger::verbose("hub: SD card read for the components and the homebrews");
    // The components with something to say, in amber; else how the agent and the
    // recovery module are.
    std::string news, calm;
    for (const component_flow::Entry* e : component_flow::entries()) {
        const char*       color = nullptr;
        const std::string text = e->title + ": " + component_flow::summary(*e, &color);
        const bool        warn = color && std::string(color) == "cadran/amber";
        klog::debug("tab", "hub: {} (to do: {})", text, warn);
        if (e->component.developer_only && !warn) continue;
        std::string& line = warn ? news : calm;
        line += (line.empty() ? "" : " · ") + text;
    }
    components->setDetailText(news.empty() ? calm : news);
    ui::tile_tone(components, !news.empty());
    this->refresh_homebrews();
    this->list.sync();
    cadran::set_pill("");
}

aurore::View* BorealeHubTab::create()
{
    return new BorealeHubTab();
}

aurore::DetailCell* BorealeHubTab::homebrew_cell(const boreale_apps_logic::App& app)
{
    auto* cell = new aurore::DetailCell();
    cell->setText(app.name);
    std::string detail = app.version.empty() ? "" : aurore::getStr("playguard/cadran/about/version", app.version);
    if (app.self) {
        detail += (detail.empty() ? "" : " · ") + "playguard/boreale/this_app"_i18n;
        cell->setDetailText(detail);
        cell->setFocusable(false);
        return cell;
    }
    cell->setDetailText(ui::opens(detail));
    const std::string name = app.name, nro = app.nro, module = app.module;
    cell->registerClickAction([name, nro, module](aurore::View*) {
        klog::debug("tab", "hub: homebrew {} pressed (nro '{}', can launch {})", module, nro, launcher::can_launch());
        if (!nro.empty() && launcher::can_launch() && launcher::launch_nro(nro)) {
            aurore::Logger::info("boreale: opens {} ({})", module, nro);
            aurore::Application::quit();   // hbloader starts it as soon as PlayGuard exits
            return true;
        }
        klog::warn("tab", "hub: {} not launched from here, manual opening explained", module);
        ui::info(aurore::getStr("playguard/boreale/open_manual", name));
        return true;
    });
    return cell;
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

void BorealeHubTab::prefetch_apps(std::function<void()> done)
{
    ui::in_background("homebrews list", [done]() {
        auto read = std::make_shared<PrefetchedApps>();
        const auto start = std::chrono::steady_clock::now();
        read->apps = boreale_apps_logic::installed(paths::sd_root());
        read->at   = std::chrono::steady_clock::now();
        klog::debug("tab", "hub: {} homebrew(s) listed in the background", read->apps.size());
        aurore::Logger::debug("hub: {} homebrew(s) listed in {:.1f} ms", read->apps.size(),
                              std::chrono::duration<double, std::milli>(read->at - start).count());
        if (ui::quitting()) return;
        aurore::sync([read, done]() {
            s_prefetched = read;
            done();
        });
    });
}

void BorealeHubTab::refresh_homebrews()
{
    std::vector<boreale_apps_logic::App> apps;
    if (s_prefetched && std::chrono::steady_clock::now() - s_prefetched->at < std::chrono::seconds(30)) {
        apps = std::move(s_prefetched->apps);
        aurore::Logger::verbose("hub: list taken from the start-up reading");
    } else {
        apps = boreale_apps_logic::installed(paths::sd_root());
    }
    s_prefetched.reset();   // used, or too old
    // Built again only when it changed (each time the screen comes back,
    // after a dialog too: the focus stays where it was).
    std::string now;
    for (const auto& app : apps) now += app.module + "\n" + app.name + "\n" + app.version + "\n" + app.nro + "\n";
    if (now == this->seen) {
        klog::verbose("tab", "hub: homebrew list unchanged ({} apps)", apps.size());
        return;
    }
    klog::debug("tab", "hub: homebrew list changed, {} apps, rebuilt", apps.size());
    this->seen = now;

    // New cells in a new box, the focus moved to it, then the old one
    // removed: Aurore would keep a pointer to a deleted focused cell.
    auto* box = new aurore::Box(aurore::Axis::COLUMN);
    box->setAlignItems(aurore::AlignItems::STRETCH);
    aurore::View* first = nullptr;
    std::vector<std::string> ids;
    for (const auto& app : apps) {
        aurore::DetailCell* c = this->homebrew_cell(app);
        ids.push_back("bo_" + app.module);
        c->setId(ids.back());
        box->addView(c);
        if (!first && c->isFocusable()) first = c;
    }
    // In a card, each with its sign: PlayGuard's and PlayShelf's own, a
    // gamepad for the others.
    std::vector<std::pair<const char*, const char*>> icons;
    for (size_t i = 0; i < apps.size(); i++)
        icons.push_back({ ids[i].c_str(), apps[i].module == "playguard" ? "shield"
                                          : apps[i].module == "playshelf" ? "shelf" : "gamepad" });
    cadran::List(box, box).apply(icons);
    aurore::View* old = this->homebrews->getChildren().empty() ? nullptr : this->homebrews->getChildren()[0];
    this->homebrews->addView(box);
    if (old) {
        bool inside = false;
        for (aurore::View* v = aurore::Application::getCurrentFocus(); v; v = v->hasParent() ? v->getParent() : nullptr)
            inside |= v == old;
        if (inside && first) aurore::Application::giveFocus(first);
        this->homebrews->removeView(old);
    }
}

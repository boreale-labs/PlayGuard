// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "tab/connections_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <chrono>
#include <memory>

#include "action/component_flow.hpp"
#include "action/components_setup.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/message_links.hpp"
#include "action/pin_lock.hpp"
#include "action/server_backup_flow.hpp"
#include "action/server_sharing_flow.hpp"
#include "action/sync_flow.hpp"
#include "activity/sync_activity.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/launcher.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"
#include "view/server_card.hpp"

using namespace aurore::literals;

ConnectionsTab::ConnectionsTab()
    : TabBase("xml/tab/connections.xml"), list(this)
{
    remote->registerClickAction([](aurore::View*) {
        klog::debug("tab", "connections: remote access screen opened");
        aurore::Application::pushActivity(new SyncActivity());
        return true;
    });
    components->registerClickAction([](aurore::View*) {
        // The screen is the kit's, shared with the other apps; the PIN and the
        // history are PlayGuard's (action/components_setup).
        klog::debug("tab", "connections: components screen opened");
        component_flow::open();
        return true;
    });
    server_note->setSingleLine(false);
    this->mark(server_backups.getView(), { "server_backup" });
    server->registerClickAction([this](aurore::View*) {
        klog::info("tab", "connections: Lantern server asked");
        if (!pin_lock::confirm()) {
            klog::info("tab", "connections: Lantern server refused: no PIN");
            ui::refuse(pin_lock::refusal_text());
            return true;
        }
        lantern_server_flow::manage(this->server_changed());
        return true;
    });
    server_backups->registerClickAction([this](aurore::View*) {
        klog::info("tab", "connections: encrypted backups asked");
        server_backup_flow::open(this->server_changed());
        return true;
    });

    server_messages->registerClickAction([this](aurore::View*) {
        klog::info("tab", "connections: messages of the server asked");
        message_links::open(this->server_changed());
        return true;
    });

    // No PIN here: it is asked before a yes, not to look nor to stop.
    server_sharing->registerClickAction([](aurore::View*) {
        klog::info("tab", "connections: what is shared with the server asked");
        server_sharing_flow::open();
        return true;
    });

    // As Console's: tiles (actions: their words under the title), the components'
    // in amber when one has something to do.
    this->list.tiles({ { "bh_remote", "server" } }, false);
    this->list.tiles({ { "bh_components", "bolt" } }, false);
    this->list.apply({ { "bh_server", "server" }, { "bh_server_messages", "bell" }, { "bh_server_backups", "lock" }, { "bh_server_sharing", "eye" } });
    // The list again: built anew when the language changed, its words are to be
    // read in the new one. Before the tile says anything.
    components_setup::install();
    // Read again every second while this tab is on top: coming back from the
    // components' screen shows what it just did.
    this->enable_auto_refresh(1000);
}

void ConnectionsTab::refresh()
{
    perf::Timed timed("Connections refresh");   // the diagnostic report's timings
    klog::verbose("tab", "connections: refresh");
    remote->setDetailText(sync_flow::state_text());
    // The rest reads the SD card (the components' state, the homebrews' list) on the
    // UI thread: not every second, every three (and at once on the first call).
    if (!sd_gate.due(std::chrono::milliseconds(3000))) {
        aurore::Logger::verbose("connections: SD card not read again yet");
        cadran::set_pill("");
        return;
    }
    aurore::Logger::verbose("connections: SD card read for the components and the homebrews");
    // The components with something to say, in amber; else how the agent and the
    // recovery module are.
    std::string news, calm;
    for (const component_flow::Entry* e : component_flow::entries()) {
        const char*       color = nullptr;
        const std::string text = e->title + ": " + component_flow::summary(*e, &color);
        const bool        warn = color && std::string(color) == "cadran/amber";
        klog::debug("tab", "connections: {} (to do: {})", text, warn);
        if (e->component.developer_only && !warn) continue;
        std::string& line = warn ? news : calm;
        line += (line.empty() ? "" : " · ") + text;
    }
    components->setDetailText(news.empty() ? calm : news);
    ui::tile_tone(components, !news.empty());
    this->show_server();
    this->refresh_homebrews();
    this->list.sync();
    cadran::set_pill("");
}

// refresh(), the server said again at once: it is read from the SD card.
std::function<void()> ConnectionsTab::server_changed()
{
    return ui::guarded(this->alive, [this]() {
        this->sd_gate.invalidate();
        this->refresh();
    });
}

// The Lantern server, and what it offers: nothing is named that it has not
// said it has.
void ConnectionsTab::show_server()
{
    using lantern_server_flow::Answer;
    const auto mine = lantern_server_flow::current();
    const auto& heard = lantern_server_flow::seen();
    const bool offered = server_backup_flow::shown();
    const bool signed_out = mine && (mine->uid.empty() || heard.answer == Answer::SIGNED_OUT);
    ui::set_detail(server, !mine ? "playguard/server/not_connected"_i18n
                           : signed_out ? "playguard/server/signed_out"_i18n
                                        : lantern_server_flow::name_of(*mine));
    ui::set_visible(server_backups, offered);
    const int64_t last = server_backup_flow::last();
    server_backups->setDetailText(last > 0 ? server_card::ago(last) : "playguard/backup/tile_none"_i18n);
    const bool messages = !signed_out && message_links::shown();
    ui::set_visible(server_messages, messages);
    server_messages->setDetailText(message_links::detail());
    const bool sharing = !signed_out && heard.sharing != sharing::Offer::NONE;
    ui::set_visible(server_sharing, sharing);
    server_note->setText(!mine ? "playguard/server/connect_why"_i18n
                         : offered ? "playguard/server/note_backups"_i18n
                         : messages ? "playguard/server/note_messages"_i18n
                         : sharing ? "playguard/server/note_sharing"_i18n
                         : heard.answer == Answer::READ ? "playguard/server/note_nothing"_i18n
                         : heard.answer == Answer::SILENT ? "playguard/server/note_silent"_i18n
                         : signed_out ? "playguard/server/note_signed_out"_i18n
                                      : "playguard/server/note_asking"_i18n);
    klog::debug("tab", "connections: server {}, backups {}, messages {}", !mine ? "none" : signed_out ? "signed out" : "connected",
                offered ? "shown" : "not shown", messages ? "shown" : "not shown");
    lantern_server_flow::look(this->server_changed());
    message_links::look(this->server_changed());
}

aurore::View* ConnectionsTab::create()
{
    return new ConnectionsTab();
}

aurore::DetailCell* ConnectionsTab::homebrew_cell(const boreale_apps_logic::App& app)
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
        klog::debug("tab", "connections: homebrew {} pressed (nro '{}', can launch {})", module, nro, launcher::can_launch());
        if (!nro.empty() && launcher::can_launch() && launcher::launch_nro(nro)) {
            aurore::Logger::info("boreale: opens {} ({})", module, nro);
            aurore::Application::quit();   // hbloader starts it as soon as PlayGuard exits
            return true;
        }
        klog::warn("tab", "connections: {} not launched from here, manual opening explained", module);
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

void ConnectionsTab::refresh_homebrews()
{
    std::vector<boreale_apps_logic::App> apps;
    if (s_prefetched && std::chrono::steady_clock::now() - s_prefetched->at < std::chrono::seconds(30)) {
        apps = std::move(s_prefetched->apps);
        aurore::Logger::verbose("connections: list taken from the start-up reading");
    } else {
        apps = boreale_apps_logic::installed(paths::sd_root());
    }
    s_prefetched.reset();   // used, or too old
    // Built again only when it changed (each time the screen comes back,
    // after a dialog too: the focus stays where it was).
    std::string now;
    for (const auto& app : apps) now += app.module + "\n" + app.name + "\n" + app.version + "\n" + app.nro + "\n";
    if (now == this->seen) {
        klog::verbose("tab", "connections: homebrew list unchanged ({} apps)", apps.size());
        return;
    }
    klog::debug("tab", "connections: homebrew list changed, {} apps, rebuilt", apps.size());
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
    // In a card, each with its sign: PlayGuard's and Pulka's own, a
    // gamepad for the others.
    std::vector<std::pair<const char*, const char*>> icons;
    for (size_t i = 0; i < apps.size(); i++)
        icons.push_back({ ids[i].c_str(), apps[i].module == "playguard" ? "shield"
                                          : apps[i].module == "pulka" ? "shelf" : "gamepad" });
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

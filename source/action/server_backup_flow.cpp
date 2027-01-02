// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/server_backup_flow.hpp"

#include <algorithm>
#include <aurore.hpp>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "action/app_backup_flow.hpp"
#include "action/full_backup_flow.hpp"
#include "action/notices.hpp"
#include "action/servers_flow.hpp"
#include "kit_text.hpp"
#include "lantern_kit/backup_choice.hpp"
#include "lantern_kit/platform.hpp"
#include "lantern_kit/session.hpp"
#include "ui/play_ui.hpp"
#include "util/keep_awake.hpp"
#include "util/klog.hpp"

#ifndef __SWITCH__
#include "sim/sim_lantern.hpp"
#endif

using namespace aurore::literals;

namespace server_backup_flow
{

namespace
{
// Part of what each backup is encrypted with: never changed.
constexpr const char* HOMEBREW = "dev.boreale.playguard";

app_backup_flow::App app_of(std::function<void()> refresh)
{
    app_backup_flow::App app;
    app.homebrew = HOMEBREW;
    for (full_backup_flow::Kind& kind : full_backup_flow::kinds())
        app.parts.push_back({ std::move(kind.id), std::move(kind.name), std::move(kind.icon) });
    app.parts_of = full_backup::parts_of;   // only what is chosen is downloaded
    app.make     = [](app_backup_flow::Made* made, std::string* why) {
        keep_awake::Guard awake("server backup");
        return full_backup_flow::make(&made->content, &made->print, &made->parts, why);
    };
    app.contents = [](const std::string& content) {
        std::vector<app_backup::Item> items;
        for (full_backup_flow::Line& line : full_backup_flow::contents(content)) items.push_back({ std::move(line.name), line.bytes });
        return items;
    };
    // Only read and checked here: what comes back, and for whom, is asked next.
    auto received = std::make_shared<std::shared_ptr<const full_backup::Contents>>();
    app.restore   = [received](const std::string& content, std::string* why) {
        *received = full_backup_flow::read(content, why);
        return *received != nullptr;
    };
    app.restored = [received, refresh = std::move(refresh)]() {
        const auto from = std::exchange(*received, nullptr);
        if (from) full_backup_flow::restore(*from, "server " + from->created, refresh);
    };
    return app;
}
}   // namespace

void install()
{
    lantern_kit::set_up({ .scopes   = { "messages" },   // the kit adds those of its other screens
                          .services = { services::Service::BACKUPS },
                          // The one family PlayGuard has: the kit calls those itself, and follows the switch.
                          .extras   = { services::Extra::COMPANIONS } });
#ifndef __SWITCH__
    sim_lantern::install();
#endif
}

void start()
{
    // The one agreed to, in use or not: its page's Services turns them on.
    const std::string uid     = lantern_kit::load_choice().server;
    const auto        servers = lantern_kit::load_servers();
    const auto        server  = std::ranges::find(servers, uid, &lantern_kit::Server::uid);
    if (uid.empty() || server == servers.end()) {
        klog::verbose("backup", "of the day: no server agreed to");
        return;
    }
    // Not a failed backup: this app calls that server no more.
    if (lantern_kit::stays_away(server->uid)) {
        klog::info("backup", "of the day: the server is not called, what it requires was refused");
        return;
    }
    app_backup_flow::start_daily(*server, app_of(nullptr),
                                 { notices::open_label(kit_text::str("servers/title")),
                                   [id = server->id]() { servers_flow::open_server(id); } },
                                 []() { ui::refresh_shown_tab(); });
}

app_backup_flow::App app()
{
    notices::clear(app_backup_flow::NOTICE);   // its screen says how they stand
    return app_of([]() { ui::refresh_shown_tab(); });
}

}   // namespace server_backup_flow

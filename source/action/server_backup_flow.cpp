// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/server_backup_flow.hpp"

#include <aurore.hpp>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "action/app_backup_flow.hpp"
#include "action/full_backup_flow.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/notices.hpp"
#include "action/pin_lock.hpp"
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
    lantern_kit::set_up({ .scopes = { "messages" } });   // the kit adds those of its other screens
#ifndef __SWITCH__
    sim_lantern::install();
#endif
}

void start()
{
    const std::optional<lantern_kit::Server> server = lantern_server_flow::current();
    if (!server || lantern_kit::load_choice().server.empty()) {
        klog::verbose("backup", "of the day: no server agreed to");
        return;
    }
    // Not a failed backup: this app calls that server no more.
    if (lantern_kit::stays_away(server->uid)) {
        klog::info("backup", "of the day: the server is not called, what it requires was refused");
        return;
    }
    app_backup_flow::start_daily(*server, app_of(nullptr),
                                 { notices::open_label(kit_text::str("servers/title")), []() {
                                     if (const auto used = lantern_server_flow::current()) servers_flow::open_server(used->id);
                                 } },
                                 []() { ui::refresh_shown_tab(); });
}

bool shown()
{
    const auto server = lantern_server_flow::current();
    if (!server || server->uid.empty()) return false;
    const lantern_server_flow::Seen& seen = lantern_server_flow::seen();
    if (seen.answer == lantern_server_flow::Answer::READ) return app_backup::shown(seen.offer);
    return lantern_kit::load_choice().server == server->uid;
}

int64_t last()
{
    const auto server = lantern_server_flow::current();
    const lantern_kit::BackupChoice choice = lantern_kit::load_choice();
    return server && choice.server == server->uid ? choice.sent : 0;
}

void open(std::function<void()> refresh)
{
    const auto server = lantern_server_flow::current();
    if (!server) return;
    if (!pin_lock::confirm()) {
        klog::info("backup", "encrypted backups refused: no PIN");
        return ui::refuse(pin_lock::refusal_text());
    }
    notices::clear(app_backup_flow::NOTICE);   // its screen says how they stand
    app_backup_flow::open(*server, app_of(std::move(refresh)));
}

}   // namespace server_backup_flow

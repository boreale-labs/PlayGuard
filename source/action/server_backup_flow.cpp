// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/server_backup_flow.hpp"

#include <atomic>
#include <aurore.hpp>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "action/app_backup_flow.hpp"
#include "action/full_backup_flow.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/notice_sources.hpp"
#include "action/notices.hpp"
#include "action/pin_lock.hpp"
#include "kit_text.hpp"
#include "lantern_kit/backup_choice.hpp"
#include "lantern_kit/platform.hpp"
#include "ui/play_ui.hpp"
#include "util/keep_awake.hpp"
#include "util/klog.hpp"

#ifndef __SWITCH__
#include "sim/sim_lantern.hpp"
#endif

using namespace aurore::literals;
using app_backup::Sent;

namespace server_backup_flow
{

namespace
{
// Part of what each backup is encrypted with: never changed.
constexpr const char* HOMEBREW = "dev.boreale.playguard";
constexpr const char* NOTICE = "server_backup";

std::atomic<bool> s_sending = false;   // the backup of the day is on its way

app_backup_flow::App app_of(std::function<void()> refresh)
{
    app_backup_flow::App app;
    app.homebrew = HOMEBREW;
    app.what     = "playguard/server/what"_i18n;
    app.make     = [](app_backup_flow::Made* made, std::string* why) {
        keep_awake::Guard awake("server backup");
        return full_backup_flow::make(&made->content, &made->print, why);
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

// What to tell of a backup of the day that did not go: "" for what the next
// start may mend by itself.
std::string problem_of(Sent how)
{
    switch (how) {
        case Sent::TOO_LARGE:   return kit_text::str("backup/too_large");
        case Sent::FULL:        return kit_text::str("backup/full");
        case Sent::CLOSED:      return kit_text::str("backup/closed");
        case Sent::SIGNED_OUT:  return kit_text::str("account/closed");
        case Sent::NOT_ALLOWED: return kit_text::str("account/not_allowed");
        default:                return "";
    }
}

void tell(Sent how)
{
    const std::string problem = problem_of(how);
    if (how == Sent::OK) notices::resolved(NOTICE);
    if (problem.empty()) return;
    notices::set(NOTICE, notices::Level::Action, "playguard/notices/server_backup"_i18n, problem,
                 notices::open_label("playguard/tabs/history"_i18n), []() { notice_sources::open_tab(ui::tab::history, "hs_server_backups"); },
                 app_backup::name(how));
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
    s_sending = true;
    ui::in_background("Backup of the day", [server = *server, app = app_of(nullptr)]() {
        const std::optional<Sent> sent = app_backup_flow::send_if_due(server, app);
        s_sending = false;
        if (!sent) return;
        klog::info("backup", "of the day: {}", app_backup::name(*sent));
        if (ui::quitting()) return;
        aurore::sync([how = *sent]() {
            tell(how);
            if (how == Sent::OK) ui::refresh_shown_tab();
        });
    });
}

bool sending() { return s_sending; }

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
    notices::clear(NOTICE);   // its screen says how they stand
    app_backup_flow::open(*server, app_of(std::move(refresh)));
}

}   // namespace server_backup_flow

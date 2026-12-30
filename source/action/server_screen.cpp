// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/server_screen.hpp"

#include <aurore.hpp>
#include <optional>
#include <string>
#include <utility>

#include "action/app_backup_flow.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/maintenance_flow.hpp"
#include "action/message_links.hpp"
#include "action/notices.hpp"
#include "action/pin_lock.hpp"
#include "action/server_backup_flow.hpp"
#include "action/server_in_use.hpp"
#include "action/server_messages_flow.hpp"
#include "action/server_sharing_flow.hpp"
#include "action/servers_flow.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "view/server_card.hpp"

using namespace aurore::literals;
using lantern_kit::Server;
using server_list::State;
using settings_lines::Line;
using settings_lines::Lines;

namespace server_screen
{

namespace
{
void keep(const std::string& uid)
{
    std::string why;
    if (uid != server_in_use::load() && !server_in_use::save(uid, &why)) klog::warn("lantern", "server in use not kept: {}", why);
}

bool used(const std::string& id)
{
    const auto server = lantern_server_flow::current();
    return server && server->id == id;
}

// The server PlayGuard uses, signed in to, and nothing in the way of calling it.
bool usable(const std::string& id)
{
    const auto server = lantern_server_flow::current();
    if (!server || server->id != id || server->uid.empty()) return false;
    const State state = servers_flow::state(*server);
    return state != State::SIGNED_OUT && state != State::AWAY && !servers_flow::seen(*server).held;
}

// Whose server the family's data goes to is a parent's choice.
bool allowed()
{
    if (!pin_lock::confirm()) {
        klog::info("server", "Lantern server: refused, no PIN");
        ui::refuse(pin_lock::refusal_text());
        return false;
    }
    // Written down before the list changes: a new server does not take its place.
    if (const auto server = lantern_server_flow::current(); server && !server->uid.empty()) keep(server->uid);
    return true;
}

void signed_in(const Server& server)
{
    const auto before = lantern_server_flow::current();
    if (server_in_use::takes_over(lantern_kit::load_servers(), server_in_use::load(), server.uid)) {
        keep(server.uid);
        if (before && before->id != server.id) server_messages_flow::forget(*before);
    } else klog::info("server", "Lantern server: signed in to another of the list, the one in use stays");
    lantern_server_flow::forget_seen();
    server_messages_flow::forget(server);
}

void use(const Server& server)
{
    // Not signed in to yet: signing in first, which the line then follows.
    if (server.uid.empty())
        return servers_flow::sign_in(server, [](bool in) {
            if (in) klog::info("server", "Lantern server: signed in to the one asked for");
        });
    const auto before = lantern_server_flow::current();
    keep(server.uid);
    klog::info("server", "Lantern server: another of the list used");
    lantern_server_flow::forget_seen();
    if (before) server_messages_flow::forget(*before);
    server_sharing_flow::ask(server);
}

Lines offers(const Server& server)
{
    const std::string id = server.id;

    Line again = settings_lines::opens("pg_again", "refresh", kit_text::str("signin/retry"), {}, [id]() {
        const auto all = lantern_kit::load_servers();
        const Server* now = lantern_kit::find_server(all, id);
        if (!now) return;
        klog::info("server", "Lantern server: asked again during its maintenance");
        maintenance_flow::check(*now, [id](bool over) {
            klog::info("server", "Lantern server asked again: {}", over ? "back" : "still in maintenance");
            servers_flow::forget_seen(id);
            lantern_server_flow::forget_seen();
            servers_flow::look();
        });
    });
    again.applies = [id]() {
        const auto all = lantern_kit::load_servers();
        const Server* now = lantern_kit::find_server(all, id);
        return now && !now->uid.empty() && maintenance_flow::closed(*now);
    };

    Line messages = settings_lines::opens("pg_messages", "bell", "kit/messages/title"_i18n, message_links::detail, []() {
        klog::info("server", "Lantern server: messages asked");
        message_links::open([]() {});
    });
    messages.applies = [id]() {
        if (!usable(id)) return false;
        message_links::look([]() {});
        return message_links::shown();
    };
    messages.help = "playguard/help/server_messages";

    Line backups = settings_lines::opens("pg_backups", "lock", "playguard/server/backups"_i18n, []() {
        const int64_t last = server_backup_flow::last();
        return last > 0 ? server_card::ago(last) : "playguard/backup/tile_none"_i18n;
    }, []() {
        klog::info("server", "Lantern server: encrypted backups asked");
        server_backup_flow::open([]() {});
    });
    backups.applies = [id]() {
        if (!usable(id)) return false;
        lantern_server_flow::look([]() {});
        return server_backup_flow::shown();
    };
    backups.todo = []() { return notices::count_of({ "server_backup" }) > 0; };
    backups.help = "playguard/help/server_backups";

    return { again, messages, backups };
}
}   // namespace

void install()
{
    servers_flow::App app;
    app.offers    = offers;
    app.note      = [](const Server& server) {
        if (!usable(server.id)) return std::string();
        // Asked from the list already: a page then opens with its lines.
        lantern_server_flow::look([]() {});
        message_links::look([]() {});
        return message_links::detail();
    };
    app.in_use    = []() {
        const auto server = lantern_server_flow::current();
        return server ? server->id : std::string();
    };
    app.use       = use;
    app.allowed   = allowed;
    app.busy      = app_backup_flow::sending;   // a backup on its way still goes with the access of before
    app.signed_in = signed_in;
    app.removed   = [](const Server& server) { server_messages_flow::forget(server); };
    app.changed   = lantern_server_flow::forget_if_changed;
    servers_flow::set_app(std::move(app));
}

Line line()
{
    Line line = servers_flow::line();
    // What waits for the person comes first, then what one opens it for.
    line.value = [state = line.value, waits = line.todo]() {
        const auto server = lantern_server_flow::current();
        if ((waits && waits()) || !server || !usable(server->id)) return state();
        const std::string unread = message_links::shown() ? message_links::detail() : "";
        return unread.empty() ? state() : unread;
    };
    line.todo = [waits = line.todo]() { return (waits && waits()) || notices::count_of({ "server_backup" }) > 0; };
    return line;
}

}   // namespace server_screen

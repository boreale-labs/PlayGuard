// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/lantern_server_flow.hpp"

#include <aurore.hpp>
#include <chrono>
#include <utility>
#include <vector>

#include <aurore/cadran/util/text.hpp>

#include "action/lantern_sign_in_flow.hpp"
#include "action/server_backup_flow.hpp"
#include "action/server_messages_flow.hpp"
#include "lantern_kit/app_backups.hpp"
#include "lantern_kit/backup_choice.hpp"
#include "lantern_kit/discovery.hpp"
#include "lantern_kit/platform.hpp"
#include "lantern_kit/system.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/server_address.hpp"

#ifndef __SWITCH__
#include "sim/sim_lantern.hpp"
#endif

using namespace aurore::literals;
using lantern_kit::Server;

namespace lantern_server_flow
{

namespace
{
// A server that did not answer is asked again after this long.
constexpr auto RETRY = std::chrono::minutes(1);

Seen     s_seen;
unsigned s_turn = 0;   // an answer asked for before a change is dropped
std::chrono::steady_clock::time_point s_asked_at;

bool save(const std::vector<Server>& servers)
{
    std::string why;
    if (lantern_kit::save_servers(servers, &why)) return true;
    klog::error("lantern", "server not saved: {}", why);
    ui::error("playguard/server/save_failed"_i18n, why);
    return false;
}

void sign_in(const Server& server, bool added, std::function<void()> changed)
{
    lantern_sign_in_flow::start(server, [added, id = server.id, changed = std::move(changed)](bool signed_in) {
        // One that was never signed in to is no use: gone, as before it was tried.
        if (!signed_in && added) {
            std::vector<Server> kept = lantern_kit::load_servers();
            std::erase_if(kept, [&](const Server& s) { return s.id == id; });
            (void)save(kept);
        }
        klog::info("lantern", "server {}: {}", added ? "added" : "signed in to again", signed_in ? "signed in" : "not signed in");
        forget_seen();
        if (signed_in) server_messages_flow::forget();
        if (changed) changed();
    }, server_backup_flow::sending);   // a backup on its way still goes with the access of before
}

void add(const std::string& name, const server_address::Address& address, std::function<void()> changed)
{
    Server s;
    s.id   = lantern_kit::new_server_id();
    s.name = name;   // none: signing in gives it the one the server has
    (address.lan ? s.lan_url : s.wan_url) = address.url;
    if (save({ s })) sign_in(s, true, std::move(changed));
}

void type_address(std::function<void()> changed)
{
    ui::prompt_text("playguard/server/address_header"_i18n, "https://", 512, [changed = std::move(changed)](const std::string& typed) {
        const server_address::Address address = server_address::read(typed);
        klog::debug("lantern", "address typed: {}", address.url.empty() ? "refused" : address.lan ? "home network" : "Internet");
        if (address.url.empty()) return ui::error("playguard/server/https_only"_i18n);
        add("", address, changed);
    });
}

void pick_found(std::vector<lantern_kit::Found> found, std::function<void()> changed)
{
    if (found.empty()) return ui::info("playguard/server/find_none"_i18n);
    std::vector<std::string> labels, details, icons;
    for (const lantern_kit::Found& f : found) {
        labels.push_back(f.name.empty() ? text::short_url(f.url) : f.name);
        details.push_back(text::short_url(f.url));
        icons.emplace_back("server");
    }
    ui::pick("playguard/server/found_title"_i18n, labels, 0, [found = std::move(found), changed = std::move(changed)](int i) {
        const lantern_kit::Found& f = found[(size_t)i];
        add(f.name, { f.url, true }, changed);
    }, false, details, icons);
}

void find(std::function<void()> changed)
{
    klog::info("lantern", "servers of the network asked for");
    ui::notify("playguard/server/finding"_i18n);
    ui::in_background("Lantern servers", [changed = std::move(changed)]() {
        std::vector<lantern_kit::Found> found;
#ifndef __SWITCH__
        if (sim_lantern::available()) found = sim_lantern::found();
        else
#endif
        if (auto socket = lantern_kit::BroadcastSocket::open())
            found = lantern_kit::discover(*socket, lantern_kit::directed_broadcast().value_or(""));
        klog::info("lantern", "{} server(s) on the network", found.size());
        if (ui::quitting()) return;
        aurore::sync([found = std::move(found), changed]() { pick_found(found, changed); });
    });
}

void disconnect(const Server& server, std::function<void()> changed)
{
    ui::confirm_danger(aurore::getStr("playguard/server/forget_ask", name_of(server)), "playguard/server/forget"_i18n,
                       [server, changed = std::move(changed)]() {
                           std::string why;
                           // The yes first: whatever fails next, nothing more is sent.
                           if (!lantern_kit::save_choice({}, &why)) return ui::error("playguard/server/save_failed"_i18n, why);
                           lantern_sign_in_flow::forget(server);
                           if (!save({})) return;
                           klog::info("lantern", "server disconnected");
                           forget_seen();
                           server_messages_flow::forget();
                           if (changed) changed();
                       });
}
}   // namespace

std::optional<Server> current()
{
    const std::vector<Server> all = lantern_kit::load_servers();
    if (all.empty()) return std::nullopt;
    return all.front();
}

std::string name_of(const Server& server)
{
    return !server.name.empty() ? server.name : text::short_url(server.lan_url.empty() ? server.wan_url : server.lan_url);
}

void manage(std::function<void()> changed)
{
    if (ui::refuse_read_only()) return;
    const std::optional<Server> server = current();
    if (!server)
        return ui::pick_actions("playguard/server/title"_i18n,
                                { ui::Choice("playguard/server/find"_i18n, [changed]() { find(changed); }, "home"),
                                  ui::Choice("playguard/server/type"_i18n, [changed]() { type_address(changed); }, "pencil") },
                                "playguard/server/connect_why"_i18n);
    ui::pick_actions(name_of(*server),
                     { ui::Choice("playguard/server/sign_in_again"_i18n, [server, changed]() { sign_in(*server, false, changed); }, "key"),
                       ui::Choice("playguard/server/forget"_i18n, [server, changed]() { disconnect(*server, changed); }, "trash", "", "",
                                  ui::Choice::Tone::DANGER) },
                     text::short_url(server->lan_url.empty() ? server->wan_url : server->lan_url));
}

void sign_in_again(std::function<void()> changed)
{
    if (ui::refuse_read_only()) return;
    if (const std::optional<Server> server = current()) sign_in(*server, false, std::move(changed));
}

const Seen& seen() { return s_seen; }

void forget_seen()
{
    s_seen = {};
    s_turn++;
}

void look(std::function<void()> changed)
{
    const auto now = std::chrono::steady_clock::now();
    if (s_seen.answer == Answer::ASKING || s_seen.answer == Answer::READ || s_seen.answer == Answer::SIGNED_OUT) return;
    if (s_seen.answer == Answer::SILENT && now - s_asked_at < RETRY) return;
    const std::optional<Server> server = current();
    if (!server || server->uid.empty()) return;
    s_seen     = { Answer::ASKING, app_backup::Offer::NONE };
    s_asked_at = now;
    ui::in_background("Lantern server", [server = *server, turn = s_turn, changed = std::move(changed)]() {
        Seen got{ Answer::SILENT, app_backup::Offer::NONE };
        if (const lantern_kit::SignInWorld world = lantern_kit::make_world(); world.problem.empty()) {
            auto to = lantern_kit::connect(server, *world.env, *world.store);
            if (to.status == lantern_kit::Status::Ok) got = { Answer::READ, lantern_kit::offer_of(*to.client) };
            else if (to.status != lantern_kit::Status::Failed) got.answer = Answer::SIGNED_OUT;
        } else klog::warn("lantern", "no connection to a server: {}", world.problem);
        klog::info("lantern", "server: {}, app backups {}",
                   got.answer == Answer::READ ? "read" : got.answer == Answer::SILENT ? "no answer" : "signed out", app_backup::name(got.offer));
        if (ui::quitting()) return;
        aurore::sync([got, turn, changed]() {
            if (turn != s_turn) return;
            s_seen = got;
            if (changed) changed();
        });
    });
}

}   // namespace lantern_server_flow

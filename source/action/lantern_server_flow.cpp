// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/lantern_server_flow.hpp"

#include <aurore.hpp>
#include <chrono>
#include <utility>
#include <vector>

#include <aurore/cadran/util/text.hpp>

#include "action/app_backup_flow.hpp"
#include "action/lantern_sign_in_flow.hpp"
#include "action/maintenance_flow.hpp"
#include "action/notices.hpp"
#include "action/server_in_use.hpp"
#include "action/servers_flow.hpp"
#include "kit_text.hpp"
#include "lantern_kit/backup_choice.hpp"
#include "lantern_kit/backup_offer.hpp"
#include "lantern_kit/platform.hpp"
#include "lantern_kit/session.hpp"
#include "lantern_kit/sign_in_attempt.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;
using lantern_kit::Server;

namespace lantern_server_flow
{

namespace
{
// A server that did not answer is asked again after this long.
constexpr auto RETRY = std::chrono::minutes(1);
constexpr auto SUSPENDED_RETRY = std::chrono::minutes(10);

Seen     s_seen;
unsigned s_turn = 0;   // an answer asked for before a change is dropped
std::chrono::steady_clock::time_point s_asked_at;
std::string s_asked_key;   // key_of() the server asked

const char* name(Answer a)   // for the journal
{
    switch (a) {
        case Answer::READ:        return "read";
        case Answer::SIGNED_OUT:  return "signed out";
        case Answer::SUSPENDED:   return "access suspended";
        case Answer::MAINTENANCE: return "in maintenance";
        case Answer::AWAY:        return "not called, what it requires was refused";
        default:                  return "no answer";
    }
}

// What of a server makes an answer of before no longer its own.
std::string key_of(const std::optional<Server>& s)
{
    return s ? s->id + " " + s->uid + " " + s->lan_url + " " + s->wan_url + " " + std::to_string((int)s->connection) : "";
}
}   // namespace

void share_servers()
{
    server_in_use::keep_own();
    // PlayGuard keeps nothing by a server's id: the renamed ones are not used.
    (void)lantern_sign_in_flow::share_servers();
}

std::optional<Server> current()
{
    return server_in_use::pick(lantern_kit::load_servers(), server_in_use::load(), lantern_kit::load_choice().server);
}

std::string name_of(const Server& server)
{
    return !server.name.empty() ? server.name : text::short_url(server.lan_url.empty() ? server.wan_url : server.lan_url);
}

void sign_in_again(std::function<void()> changed)
{
    if (const std::optional<Server> server = current())
        servers_flow::sign_in(*server, [changed = std::move(changed)](bool) {
            if (changed) changed();
        });
}

const Seen& seen() { return s_seen; }

void forget_seen()
{
    s_seen = {};
    s_turn++;
}

void forget_if_changed()
{
    if (s_seen.answer != Answer::NOT_ASKED && key_of(current()) != s_asked_key) forget_seen();
}

void watch_maintenance(std::function<void(const lantern_kit::Server&)> see)
{
    maintenance_flow::App app;
    app.servers = []() {
        const std::optional<Server> server = current();
        return server && !server->uid.empty() ? std::vector<Server>{ *server } : std::vector<Server>{};
    };
    app.see_label = notices::open_label(kit_text::str("servers/title"));
    app.see       = [see = std::move(see)](const Server& server) { see(server); };
    maintenance_flow::start(std::move(app));
}

// A screen's own call to the server (its messages, its backups) may have learned of a
// maintenance: told now, not at the main screen's next minute.
static void tell_maintenance()
{
    static std::string s_told;
    const std::optional<Server> server = current();
    std::string        note = server ? maintenance_flow::sentence_and_words(*server) : "";
    if (note == s_told) return;
    klog::debug("lantern", "maintenance: {}", note.empty() ? "none any more" : "said since the last look");
    s_told = std::move(note);
    maintenance_flow::tick();
}

void look(std::function<void()> changed)
{
    tell_maintenance();
    const auto now = std::chrono::steady_clock::now();
    if (s_seen.answer == Answer::ASKING) return;
    const std::optional<Server> server = current();
    if (!server || server->uid.empty()) return;
    // Agreed to, or refused, since the last answer: asked again at once.
    if (s_seen.answer != Answer::NOT_ASKED && lantern_kit::stays_away(server->uid) != (s_seen.answer == Answer::AWAY)) {
        klog::debug("lantern", "what this app may call changed: asked again");
        forget_seen();
    }
    if (s_seen.answer == Answer::READ || s_seen.answer == Answer::AWAY || s_seen.answer == Answer::SIGNED_OUT) return;
    if (s_seen.answer == Answer::SILENT && now - s_asked_at < RETRY) return;
    // Lifted on the server's side: looked at again, without insisting.
    if (s_seen.answer == Answer::SUSPENDED && now - s_asked_at < SUSPENDED_RETRY) return;
    // maintenance_flow asks when the server said to; this one waits for it.
    if (s_seen.answer == Answer::MAINTENANCE && maintenance_flow::closed(*server))
        return klog::verbose("lantern", "server in maintenance: what it offers is asked afterwards");
    s_seen      = { Answer::ASKING, app_backup::Offer::NONE };
    s_asked_at  = now;
    s_asked_key = key_of(server);
    ui::in_background("Lantern server", [server = *server, turn = s_turn, changed = std::move(changed)]() {
        Seen got{ Answer::SILENT };
        if (const lantern_kit::SignInWorld world = lantern_kit::make_world(); world.problem.empty()) {
            auto to = lantern_kit::connect(server, *world.env, *world.store);
            if (to.status == lantern_kit::Status::Ok) {
                got.answer = Answer::READ;
                got.offer  = lantern_kit::offer_of(*to.client);
            }
            else if (to.away) got.answer = Answer::AWAY;
            else if (to.suspended) got.answer = Answer::SUSPENDED;
            else if (to.status != lantern_kit::Status::Failed) got.answer = Answer::SIGNED_OUT;
            else if (to.closed) got.answer = Answer::MAINTENANCE;
        } else klog::warn("lantern", "no connection to a server: {}", world.problem);
        klog::info("lantern", "server: {}, app backups {}", name(got.answer), app_backup::name(got.offer));
        if (ui::quitting()) return;
        aurore::sync([got, turn, changed]() {
            if (turn != s_turn) return;
            s_seen = got;
            maintenance_flow::tick();   // what the answer said of one is told now
            if (changed) changed();
        });
    });
}

}   // namespace lantern_server_flow

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/lantern_server_flow.hpp"

#include <aurore.hpp>
#include <chrono>
#include <utility>
#include <vector>

#include <aurore/cadran/util/text.hpp>

#include "action/app_backup_flow.hpp"
#include "action/lantern_find_flow.hpp"
#include "action/lantern_sign_in_flow.hpp"
#include "action/server_in_use.hpp"
#include "action/maintenance_flow.hpp"
#include "action/notices.hpp"
#include "action/server_messages_flow.hpp"
#include "action/server_sharing_flow.hpp"
#include "lantern_kit/backup_choice.hpp"
#include "lantern_kit/backup_offer.hpp"
#include "lantern_kit/platform.hpp"
#include "lantern_kit/session.hpp"
#include "lantern_kit/sign_in_attempt.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/server_address.hpp"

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

const char* name(Answer a)   // for the journal
{
    switch (a) {
        case Answer::READ:        return "read";
        case Answer::SIGNED_OUT:  return "signed out";
        case Answer::MAINTENANCE: return "in maintenance";
        case Answer::AWAY:        return "not called, what it requires was refused";
        default:                  return "no answer";
    }
}

bool save(const std::vector<Server>& servers)
{
    std::string why;
    if (lantern_kit::save_servers(servers, &why)) return true;
    klog::error("lantern", "server not saved: {}", why);
    ui::error("playguard/server/save_failed"_i18n, why);
    return false;
}

void use(const std::string& uid)
{
    std::string why;
    if (!server_in_use::save(uid, &why)) klog::warn("lantern", "server in use not kept: {}", why);
}

// The server of this id off the list, the other apps' servers kept.
bool drop(const std::string& id)
{
    std::vector<Server> kept = lantern_kit::load_servers();
    std::erase_if(kept, [&](const Server& s) { return s.id == id; });
    return save(kept);
}

void sign_in(const Server& server, bool added, std::function<void()> changed)
{
    lantern_sign_in_flow::start(server, [added, id = server.id, changed = std::move(changed)](bool signed_in) {
        // One that was never signed in to is no use: gone, as before it was tried.
        if (!signed_in && added) (void)drop(id);
        klog::info("lantern", "server {}: {}", added ? "added" : "signed in to again", signed_in ? "signed in" : "not signed in");
        forget_seen();
        // As it is now: its uid is new.
        std::optional<Server> fresh;
        if (signed_in) {
            const std::vector<Server> all = lantern_kit::load_servers();
            if (const Server* now = lantern_kit::find_server(all, id)) {
                fresh = *now;
                use(now->uid);
            }
        }
        if (fresh) server_messages_flow::forget(*fresh);
        if (changed) changed();
        if (fresh) server_sharing_flow::ask(*fresh);
    }, app_backup_flow::sending);   // a backup on its way still goes with the access of before
}

void add(const std::string& name, const server_address::Address& address, std::function<void()> changed)
{
    Server s;
    s.id   = lantern_kit::new_server_id();
    s.name = name;   // none: signing in gives it the one the server has
    (address.lan ? s.lan_url : s.wan_url) = address.url;
    std::vector<Server> all = lantern_kit::load_servers();
    all.push_back(s);
    if (save(all)) sign_in(s, true, std::move(changed));
}

void type_address(std::function<void()> changed)
{
    lantern_find_flow::type("", [changed = std::move(changed)](const server_address::Address& address) { add("", address, changed); });
}

void find(std::function<void()> changed)
{
    lantern_find_flow::find([changed = std::move(changed)](const lantern_find_flow::Picked& server) { add(server.name, { server.url, true }, changed); });
}

// PlayGuard talks to another server of the shared list from now on.
void switch_to(const Server& from, const Server& to, const std::function<void()>& changed)
{
    use(to.uid);
    klog::info("lantern", "another server of the list used{}", to.uid.empty() ? ", not signed in to" : "");
    forget_seen();
    server_messages_flow::forget(from);
    if (to.uid.empty()) return sign_in(to, false, changed);
    if (changed) changed();
    server_sharing_flow::ask(to);
}

void pick_server(const Server& current_server, std::function<void()> changed)
{
    std::vector<ui::Choice> choices;
    for (const Server& s : lantern_kit::load_servers())
        if (s.id != current_server.id)
            choices.emplace_back(name_of(s), [current_server, s, changed]() { switch_to(current_server, s, changed); }, "home");
    ui::pick_actions("playguard/server/other"_i18n, choices);
}

void disconnect(const Server& server, std::function<void()> changed)
{
    ui::confirm_danger(aurore::getStr("playguard/server/forget_ask", name_of(server)) + "\n\n" + lantern_sign_in_flow::removal_note(),
                       "playguard/server/forget"_i18n,
                       [server, changed = std::move(changed)]() {
                           lantern_sign_in_flow::leave(server, [server, changed](bool left) {
                               if (left && drop(server.id)) klog::info("lantern", "server disconnected");
                               forget_seen();
                               server_messages_flow::forget(server);
                               if (changed) changed();
                           });
                       });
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

void manage(std::function<void()> changed)
{
    if (ui::refuse_read_only()) return;
    const std::optional<Server> server = current();
    if (!server)
        return ui::pick_actions("playguard/server/title"_i18n,
                                { ui::Choice("playguard/server/find"_i18n, [changed]() { find(changed); }, "home"),
                                  ui::Choice("playguard/server/type"_i18n, [changed]() { type_address(changed); }, "pencil") },
                                "playguard/server/connect_why"_i18n);
    std::vector<ui::Choice> choices{ ui::Choice("playguard/server/sign_in_again"_i18n, [server, changed]() { sign_in(*server, false, changed); }, "key") };
    if (lantern_kit::load_servers().size() > 1)
        choices.emplace_back("playguard/server/other"_i18n, [server, changed]() { pick_server(*server, changed); }, "home");
    choices.emplace_back("playguard/server/forget"_i18n, [server, changed]() { disconnect(*server, changed); }, "trash", "", "", ui::Choice::Tone::DANGER);
    ui::pick_actions(name_of(*server), choices, text::short_url(server->lan_url.empty() ? server->wan_url : server->lan_url));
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

void watch_maintenance(std::function<void()> see)
{
    maintenance_flow::App app;
    app.servers = []() {
        const std::optional<Server> server = current();
        return server && !server->uid.empty() ? std::vector<Server>{ *server } : std::vector<Server>{};
    };
    app.see_label = notices::open_label("playguard/server/title"_i18n);
    app.see       = [see = std::move(see)](const Server&) { see(); };
    maintenance_flow::start(std::move(app));
}

bool in_maintenance()
{
    const std::optional<Server> server = current();
    return server && maintenance_flow::closed(*server);
}

std::string maintenance_note()
{
    const std::optional<Server> server = current();
    return server ? maintenance_flow::sentence_and_words(*server) : "";
}

void try_again(std::function<void()> changed)
{
    if (const std::optional<Server> server = current())
        maintenance_flow::check(*server, [changed = std::move(changed)](bool over) {
            klog::info("lantern", "server asked again: {}", over ? "back" : "still in maintenance");
            if (changed) changed();
        });
}

// A screen's own call to the server (its messages, its backups) may have learned of a
// maintenance: told now, not at the main screen's next minute.
static void tell_maintenance()
{
    static std::string s_told;
    std::string        note = maintenance_note();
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
    // One that holds this app may be agreed to from another of its screens.
    const bool stale_hold = s_seen.held && now - s_asked_at >= RETRY;
    if ((s_seen.answer == Answer::READ && !stale_hold) || s_seen.answer == Answer::AWAY || s_seen.answer == Answer::SIGNED_OUT) return;
    if (s_seen.answer == Answer::SILENT && now - s_asked_at < RETRY) return;
    // maintenance_flow asks when the server said to; this one waits for it.
    if (s_seen.answer == Answer::MAINTENANCE && maintenance_flow::closed(*server))
        return klog::verbose("lantern", "server in maintenance: what it offers is asked afterwards");
    // What there is to stop stays named meanwhile.
    s_seen     = { Answer::ASKING, app_backup::Offer::NONE, s_seen.sharing, s_seen.held, s_seen.owes };
    s_asked_at = now;
    ui::in_background("Lantern server", [server = *server, turn = s_turn, changed = std::move(changed)]() {
        Seen got{ Answer::SILENT };
        if (const lantern_kit::SignInWorld world = lantern_kit::make_world(); world.problem.empty()) {
            auto to = lantern_kit::connect(server, *world.env, *world.store);
            if (to.status == lantern_kit::Status::Ok) {
                got.answer = Answer::READ;
                got.offer  = lantern_kit::offer_of(*to.client);
            }
            else if (to.away) got.answer = Answer::AWAY;
            else if (to.status != lantern_kit::Status::Failed) got.answer = Answer::SIGNED_OUT;
            else if (to.closed) got.answer = Answer::MAINTENANCE;
        } else klog::warn("lantern", "no connection to a server: {}", world.problem);
        if (got.answer != Answer::SIGNED_OUT) {
            const server_sharing_flow::Standing standing = server_sharing_flow::standing(server);
            got.sharing = standing.offer;
            got.held    = standing.held;
            got.owes    = standing.owes;
            // What was stopped elsewhere is found by this very read.
            if (standing.away) got.answer = Answer::AWAY;
        }
        klog::info("lantern", "server: {}, app backups {}, sharing {}, held {}",
                   name(got.answer), app_backup::name(got.offer),
                   sharing::name(got.sharing), got.held);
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

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/message_links.hpp"

#include <algorithm>
#include <array>
#include <aurore.hpp>
#include <cstdlib>
#include <optional>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/hooks.hpp>

#include "action/game_icons.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/server_messages_flow.hpp"
#include "action/server_sharing_flow.hpp"
#include "activity/about_screens.hpp"
#include "activity/game_activity.hpp"
#include "app.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/message_settings.hpp"
#include "util/title_id.h"

using namespace aurore::literals;
using lantern_kit::Server;
using rich_message::Button;

namespace message_links
{

namespace
{
// The game of a button, as the play data has it; nothing when it was never
// played here: its screen would have nothing to say.
const GameStat* game_of(const PlayStats& stats, const Button& b)
{
    if (b.platform != "switch") return nullptr;
    const u64 id = std::strtoull(b.target.c_str(), nullptr, 16);
    for (u32 i = 0; id != 0 && i < stats.count; i++)
        if (stats.games[i].app_id == id) return &stats.games[i];
    return nullptr;
}

bool can(const Server&, const Button& b)
{
    // PlayGuard downloads nothing, and has no page for a homebrew, a request
    // or the server's account.
    if (b.kind == Button::Kind::OPEN_SCREEN) return b.screen == Button::Screen::UPDATES;
    const auto stats = b.kind == Button::Kind::OPEN_TITLE ? play_data::latest() : nullptr;
    return stats && game_of(*stats, b);
}

void press(const Server&, const Button& b)
{
    if (b.kind == Button::Kind::OPEN_SCREEN) return about_screens::open_updates();
    const auto      stats = play_data::latest();
    const GameStat* game = stats ? game_of(*stats, b) : nullptr;
    if (!game) return;
    std::vector<unsigned char> icon;
    if (const auto bytes = game_icons::bytes(game->app_id)) icon = *bytes;
    aurore::Application::pushActivity(new GameActivity(*game, stats, std::move(icon), "", play_data::history()));
}

void after_pin(const std::function<void()>& then)
{
    if (pin_lock::confirm()) return then();
    klog::info("messages", "refused: no PIN");
    ui::refuse(pin_lock::refusal_text());
}

// The game a message speaks of, as this app names it. One never played here that the server
// left without a name stays unnamed: its id would say nothing to anybody.
std::string name_of(const Server&, const std::string& about)
{
    u64 id = 0;
    if (about.size() != TITLE_ID_TEXT_LEN || !title_id_parse(about.c_str(), &id)) return about;
    const auto stats = play_data::latest();
    for (u32 i = 0; stats && i < stats->count; i++)
        if (stats->games[i].app_id == id) return play_data::game_name(stats->games[i]);
    klog::debug("messages", "one speaks of a game never played here");
    return "";
}

// Not over a screen of the parental controls: the PIN, the limits, what games
// are allowed. Nor while the console shows something else.
bool may_show()
{
    if (!app::in_focus()) return false;
    const auto&       ask = ui::hooks::get().shown_screen;
    const std::string screen = ask ? ask() : "";
    constexpr std::array PARENTAL{ "tab/play_timer", "tab/restrictions", "tab/protection" };
    return std::ranges::none_of(PARENTAL, [&](const char* s) { return screen == s; });
}

// messages.json had PlayGuard's own id of the server in its development builds
// of 2026-12-23, where it now has the one every app knows it by. To remove once
// PlayGuard 1.5.0 is out.
void take_over_settings()
{
    const std::optional<Server> server = lantern_server_flow::current();
    if (!server || server->uid.empty() || server->uid == server->id) return;
    const std::string path = message_settings::file();
    if (!message_settings::read(path).servers.contains(server->id)) return;
    std::string why;
    const bool  done = message_settings::update(path, [&](message_settings::Settings& settings) {
        auto mine = settings.servers.extract(server->id);
        if (mine.empty()) return;
        mine.key() = server->uid;
        settings.servers.insert(std::move(mine));   // the newer ones stay, if any
    }, &why);
    if (done) klog::info("messages", "the settings of the server's messages are under its uid now");
    else klog::warn("messages", "the settings of the server's messages stay under their earlier key: {}", why);
}
}   // namespace

void start()
{
    take_over_settings();
    server_messages_flow::App app;
    app.servers = []() {
        // One that waits for an agreement, or whose terms were refused, too: the
        // conversation says so and leads to the agreement, without calling it.
        const std::optional<Server> server = lantern_server_flow::current();
        return server ? std::vector<Server>{ *server } : std::vector<Server>{};
    };
    app.name_of        = name_of;
    app.can            = can;
    app.press          = press;
    app.guard          = after_pin;
    app.may_show       = may_show;
    app.stop_targeting = [](const Server&) { server_sharing_flow::open(); };
    app.sign_in_again  = [](const Server&, std::function<void()> done) { lantern_server_flow::sign_in_again(std::move(done)); };
    server_messages_flow::start(std::move(app));
}

bool shown()
{
    const std::optional<Server> server = lantern_server_flow::current();
    return server && server_messages_flow::shown(*server);
}

std::string detail()
{
    const std::optional<Server> server = lantern_server_flow::current();
    if (!server) return "";
    if (server_messages_flow::again(*server)) return "playguard/server/signed_out"_i18n;
    const int count = server_messages_flow::unread(*server);
    return count > 0 ? kit_text::str("messages/unread", count) : "";
}

void look(std::function<void()> changed)
{
    if (const std::optional<Server> server = lantern_server_flow::current()) server_messages_flow::look(*server, std::move(changed));
}

void open(std::function<void()> changed)
{
    if (const std::optional<Server> server = lantern_server_flow::current()) server_messages_flow::open(*server, std::move(changed));
}

}   // namespace message_links

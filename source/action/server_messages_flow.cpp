// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/server_messages_flow.hpp"

#include <algorithm>
#include <array>
#include <aurore.hpp>
#include <chrono>
#include <cstdlib>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/hooks.hpp>
#include <aurore/cadran/util/text.hpp>

#include "action/game_icons.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/message_flow.hpp"
#include "action/notice_sources.hpp"
#include "action/notices.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "activity/game_activity.hpp"
#include "activity/message_settings_activity.hpp"
#include "activity/server_messages_activity.hpp"
#include "activity/tab_screen_activity.hpp"
#include "app.hpp"
#include "core/platform.h"
#include "core/sysinfo.h"
#include "kit_text.hpp"
#include "lantern_kit/platform.hpp"
#include "lantern_kit/sign_in_attempt.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/seen_messages.hpp"
#include "util/server_messages.hpp"

using namespace aurore::literals;
using lantern_kit::Server;
using rich_message::Button;
using server_space::Got;
using Clock = std::chrono::steady_clock;

namespace server_messages_flow
{

namespace
{
constexpr const char* NOTICE = "server_messages";
constexpr const char* AGAIN = "server_messages_again";
constexpr auto        LOOK_EVERY = std::chrono::minutes(5);
constexpr auto        RETRY = std::chrono::minutes(1);   // History's look, after no answer
constexpr int         CONVERSATION_EVERY = 45;           // seconds, while it is the screen in use
// Two toasts of the kit's are a minute apart, the second one put off by
// itself, over whatever is there then: what comes sooner waits here.
constexpr auto        SHOW_EVERY = std::chrono::seconds(90);

// An image read with the messages that ask for it, so that a poster opens at
// once: over the screen that was looked at, not one opened meanwhile.
struct Images
{
    std::mutex                                                         lock;
    std::optional<std::pair<std::string, std::vector<uint8_t>>> ready;
};

struct State
{
    bool                               offered = false;   // the server has messages for this console
    bool                               again = false;     // and would, once signed in to again
    bool                               asked = false;     // signed in to again, its answer awaited: the line stays
    std::vector<server_space::Message> messages;          // the newest, sanitized
    std::optional<bool>                views;             // the account's agreement; absent: not asked
    std::shared_ptr<server_messages::Shelf> shelf = std::make_shared<server_messages::Shelf>();
    std::shared_ptr<Images>            images = std::make_shared<Images>();
};

State                            s_state;
unsigned                         s_turn = 0;     // a look asked for before a change is dropped
bool                             s_asking = false;
bool                             s_answered = false;
std::optional<Clock::time_point> s_looked, s_shown_at;
bool                             s_started = false;
bool                             s_waiting = false;   // messages came that show() was not given yet
std::vector<std::function<void()>> s_changed;         // whom the look under way answers
std::mutex                       s_seen_lock;         // seen_messages' file

// Runs `call` with the server as servers.json has it now and a world of its
// own; `none` when there is no way to it. Blocks, off the UI thread.
template <class T, class Call>
T with_server(T none, Call call)
{
    const std::optional<Server> server = lantern_server_flow::current();
    if (!server) return none;
    const lantern_kit::SignInWorld world = lantern_kit::make_world();
    if (!world.problem.empty()) {
        klog::warn("messages", "no connection to a server: {}", world.problem);
        return none;
    }
    return call(server_messages::With{ *server, *world.env, *world.store });
}

// ------------------------------------------------------------ what was seen

// Changes what is kept to be said; the ids left there. Off the UI thread.
std::vector<std::string> keep_seen(const std::string& uid, const std::function<bool(seen_messages::Kept&)>& change)
{
    const std::lock_guard hold(s_seen_lock);
    seen_messages::Kept   kept = seen_messages::load(uid);
    std::string           why;
    if (change(kept) && !seen_messages::save(kept, &why)) klog::warn("messages", "what was seen is not kept: {}", why);
    return kept.ids;
}

void say_seen(const std::string& uid, const std::vector<std::string>& ids)
{
    if (ids.empty()) return;
    using server_messages::Told;
    const Told told = with_server(Told::NOT_YET, [&](const server_messages::With& with) { return server_messages::say_seen(with, ids); });
    if (told == Told::NOT_YET) return klog::debug("messages", "{} seen message(s) to say later", ids.size());
    (void)keep_seen(uid, [&](seen_messages::Kept& k) { return told == Told::YES ? seen_messages::said(k, ids) : seen_messages::agree(k, false); });
}

// ------------------------------------------------------------ what a message may do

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

bool can(const Button& b)
{
    // PlayGuard downloads nothing, and has no page for a homebrew, a request
    // or the server's account.
    if (b.kind == Button::Kind::OPEN_SCREEN) return b.screen == Button::Screen::UPDATES;
    const auto stats = b.kind == Button::Kind::OPEN_TITLE ? play_data::latest() : nullptr;
    return stats && game_of(*stats, b);
}

void press(const Button& b)
{
    if (b.kind == Button::Kind::OPEN_SCREEN) return TabScreenActivity::open(ui::tab::about);
    const auto      stats = play_data::latest();
    const GameStat* game = stats ? game_of(*stats, b) : nullptr;
    if (!game) return;
    std::vector<unsigned char> icon;
    if (const auto bytes = game_icons::bytes(game->app_id)) icon = *bytes;
    aurore::Application::pushActivity(new GameActivity(*game, stats, std::move(icon), "", play_data::history()));
}

bool pin_given(const char* what)
{
    if (pin_lock::confirm()) return true;
    klog::info("messages", "{} refused: no PIN", what);
    ui::refuse(pin_lock::refusal_text());
    return false;
}

void open_settings(const Server& server)
{
    if (!pin_given("the settings")) return;
    MessageSettingsActivity::Service service;
    service.server = server.id;
    service.name   = lantern_server_flow::name_of(server);
    service.views  = s_state.views;
    service.share_views = [uid = server.uid](bool on, std::string* why) {
        const bool done = with_server(false, [&](const server_messages::With& with) { return server_messages::share_views(with, on, why); });
        if (!done) return false;
        (void)keep_seen(uid, [on](seen_messages::Kept& k) { return seen_messages::agree(k, on); });
        aurore::sync([on, turn = s_turn]() {
            if (turn == s_turn) s_state.views = on;
        });
        return true;
    };
    aurore::Application::pushActivity(new MessageSettingsActivity(std::move(service)));
}

message_view::Host host_of(const Server& server)
{
    message_view::Host h;
    h.server = server.id;
    h.image  = [shelf = s_state.shelf, images = s_state.images](const rich_message::Image& which) -> std::optional<std::vector<uint8_t>> {
        {
            const std::lock_guard hold(images->lock);
            if (images->ready && images->ready->first == which.id) return images->ready->second;
        }
        return with_server(std::optional<std::vector<uint8_t>>(),
                           [&](const server_messages::With& with) { return server_messages::image(with, *shelf, which); });
    };
    h.can    = can;
    h.press  = press;
    h.answer = [](const std::string& id, const std::string& choice, std::string* why) {
        const bool done = with_server(false, [&](const server_messages::With& with) { return server_messages::answer(with, id, choice, why); });
        if (done)
            aurore::sync([id, choice]() {
                for (server_space::Message& m : s_state.messages)
                    for (Button& b : m.parts.buttons)
                        if (m.id == id && b.kind == Button::Kind::ANSWER) b.chosen = choice;
            });
        return done;
    };
    h.guard = [](std::function<void()> then) {
        if (pin_given("a button of a message")) then();
    };
    h.seen = [uid = server.uid](const std::string& id) {
        ui::in_background("Message seen", [uid, id]() {
            say_seen(uid, keep_seen(uid, [&](seen_messages::Kept& k) { return seen_messages::saw(k, id); }));
        });
    };
    h.settings = [server]() { open_settings(server); };
    return h;
}

server_space::Server known(const Server& server)
{
    server_space::Server s;
    s.name    = lantern_server_flow::name_of(server);
    s.address = text::short_url(server.lan_url.empty() ? server.wan_url : server.lan_url);
    server_space::sanitize(&s);
    return s;
}

// ------------------------------------------------------------ what tells of them

// The main screen is there, and what it shows is no screen of the parental
// controls: the PIN, the limits, what games are allowed.
bool free_to_show()
{
    aurore::Activity* main = ui::main_screen();
    if (!main || !app::in_focus() || !ui::on_top(main)) return false;
    const auto&       ask = ui::hooks::get().shown_screen;
    const std::string screen = ask ? ask() : "";
    constexpr std::array PARENTAL{ "tab/play_timer", "tab/restrictions", "tab/security" };
    return std::ranges::none_of(PARENTAL, [&](const char* s) { return screen == s; });
}

bool playing()
{
    SysInfo sys = {};
    sysinfo_get(&sys);
    return sys.applet_mode && platform_game_open(nullptr);
}

message_flow::Source source_of(const Server& server)
{
    return { known(server), host_of(server), s_state.messages, []() { open(nullptr); } };
}

void show(bool opening)
{
    if (!s_waiting) return;
    const std::optional<Server> server = lantern_server_flow::current();
    if (!server || s_state.messages.empty()) return;
    if (!free_to_show()) return klog::debug("messages", "held back: another screen, or one of the parental controls");
    if (s_shown_at && Clock::now() - *s_shown_at < SHOW_EVERY) return;
    if (playing()) return klog::debug("messages", "held back: a game is open");
    s_waiting  = false;
    s_shown_at = Clock::now();
    message_flow::show({ source_of(*server) }, opening);
}

// The banner goes, and a toast to come; what is still to say comes with the
// next tick.
void take_back()
{
    message_flow::show({});
    s_waiting = true;
}

int unread()
{
    const std::optional<Server> server = lantern_server_flow::current();
    if (!server || !s_state.offered) return 0;
    message_flow::Source source;
    source.host.server = server->id;
    source.messages    = s_state.messages;
    return message_flow::counted(source);
}

void tell_bell()
{
    const std::optional<Server> server = lantern_server_flow::current();
    const std::string name = server ? lantern_server_flow::name_of(*server) : "";
    const int         count = unread();
    const std::string to = notices::open_label(kit_text::str("messages/title"));
    if (count > 0) {
        std::string newest;
        for (const server_space::Message& m : s_state.messages)
            if (m.unread) newest = std::max(newest, std::to_string(m.when) + " " + m.id);
        notices::set(NOTICE, notices::Level::Info, aurore::getStr("playguard/notices/server_messages", name), kit_text::str("messages/unread", count),
                     to, []() { open(nullptr); }, newest);
    } else notices::resolved(NOTICE);
    if (s_state.again)
        notices::set(AGAIN, notices::Level::Info, aurore::getStr("playguard/notices/server_messages_again", name),
                     "playguard/notices/server_messages_again_detail"_i18n, to, []() { open(nullptr); });
    else notices::resolved(AGAIN);
}

// What a read of the newest ones says, on the UI thread.
void take(server_space::Conversation conversation)
{
    server_space::sanitize(&conversation);
    const bool fresh = std::ranges::any_of(conversation.messages, [](const server_space::Message& m) {
        return m.unread && std::ranges::none_of(s_state.messages, [&](const server_space::Message& had) { return had.id == m.id; });
    });
    s_state.messages = std::move(conversation.messages);
    s_state.offered  = true;
    s_state.again    = false;
    // Given again when nothing is new too: a banner read on another console goes.
    s_waiting = true;
    klog::debug("messages", "{} known, {} on the bell, something new {}", s_state.messages.size(), unread(), fresh);
    tell_bell();
}

void ask(bool opening)
{
    const std::optional<Server> server = lantern_server_flow::current();
    if (s_asking || !server || server->uid.empty()) return;
    s_asking = true;
    s_looked = Clock::now();
    const bool pictured = opening && message_flow::settings().of(server->id).most == rich_message::Display::POSTER;
    ui::in_background("Server messages", [opening, pictured, turn = s_turn, uid = server->uid, shelf = s_state.shelf, images = s_state.images]() {
        const server_messages::Look got = with_server(server_messages::Look{}, [&](const server_messages::With& with) {
            server_messages::Look l = server_messages::look(with, *shelf);
            for (const server_space::Message& m : l.reply.conversation.messages) {
                if (!pictured || !m.unread || !m.parts.image || m.parts.display != rich_message::Display::POSTER) continue;
                if (auto bytes = server_messages::image(with, *shelf, *m.parts.image)) {
                    const std::lock_guard hold(images->lock);
                    images->ready.emplace(m.parts.image->id, std::move(*bytes));
                }
                break;
            }
            return l;
        });
        // The agreement as the server says it is; and what waited for it to answer.
        if (got.reply.got == Got::OK)
            say_seen(uid, keep_seen(uid, [&](seen_messages::Kept& k) { return seen_messages::agree(k, got.views.value_or(false)); }));
        if (ui::quitting()) return;
        aurore::sync([opening, turn, got]() {
            s_asking = false;
            const auto told = std::exchange(s_changed, {});
            if (turn == s_turn) {
                s_answered = got.reply.got != Got::UNREACHABLE && got.reply.got != Got::FAILED;
                s_state.asked = false;
                if (got.reply.got == Got::OK) {
                    s_state.views = got.views;
                    take(got.reply.conversation);
                    show(opening);
                } else if (s_answered) {   // no right to them, none there, or signed out: nothing stays on the bell
                    s_state.offered = false;
                    s_state.again   = got.again;
                    s_state.messages.clear();
                    tell_bell();
                }
            }
            for (const auto& fn : told)
                if (fn) fn();
        });
    });
}

void read_up_to(const std::string& id)
{
    const auto it = std::ranges::find(s_state.messages, id, &server_space::Message::id);
    if (it == s_state.messages.end()) return;
    for (server_space::Message& m : s_state.messages)
        if (m.when <= it->when) m.unread = false;
    take_back();
    tell_bell();
    ui::refresh_shown_tab();
}
}   // namespace

void start()
{
    s_started = true;
    ask(true);
}

void tick()
{
    if (!s_started) return;
    show(false);
    tell_bell();   // the day's summary, or the settings, count others
    if (!s_looked || Clock::now() - *s_looked >= LOOK_EVERY) ask(false);
}

bool shown() { return lantern_server_flow::current() && (s_state.offered || s_state.again || s_state.asked); }

std::string detail()
{
    if (s_state.again) return "playguard/server/signed_out"_i18n;
    const int count = unread();
    return count > 0 ? kit_text::str("messages/unread", count) : "";
}

void look(std::function<void()> changed)
{
    if (s_answered || (s_looked && !s_asking && Clock::now() - *s_looked < RETRY)) return;
    if (s_asking) {
        if (s_changed.empty()) s_changed.push_back(std::move(changed));
        return;
    }
    ask(false);
    if (s_asking) s_changed.push_back(std::move(changed));
}

void open(std::function<void()> changed)
{
    const std::optional<Server> server = lantern_server_flow::current();
    if (!server || !pin_given("the messages")) return;
    klog::info("messages", "the conversation opened");
    ServerMessagesActivity::Service service;
    service.server = known(*server);
    service.every  = CONVERSATION_EVERY;
    service.host   = host_of(*server);
    const auto none = []() {
        server_space::ConversationReply r;
        r.got = Got::UNREACHABLE;
        return r;
    };
    service.load = [none, shelf = s_state.shelf, turn = s_turn]() {
        const auto reply = with_server(none(), [&](const server_messages::With& with) { return server_messages::read(with, *shelf); });
        if (reply.got == Got::OK && !ui::quitting())
            aurore::sync([conversation = reply.conversation, turn]() {
                if (turn == s_turn) take(conversation);
            });
        return reply;
    };
    service.older = [none, shelf = s_state.shelf](const std::string& id) {
        return with_server(none(), [&](const server_messages::With& with) { return server_messages::read(with, *shelf, id); });
    };
    service.send = [](const server_space::Draft& draft) {
        server_space::SendReply r;
        r.sent = server_space::Sent::UNREACHABLE;
        return with_server(r, [&](const server_messages::With& with) { return server_messages::send(with, draft); });
    };
    service.mark_read = [turn = s_turn](const std::string& id) {
        const bool done = with_server(false, [&](const server_messages::With& with) { return server_messages::mark_read(with, id); });
        if (done && !ui::quitting())
            aurore::sync([id, turn]() {
                if (turn == s_turn) read_up_to(id);
            });
        return done;
    };
    service.remove = [turn = s_turn](const std::string& id, std::string* why) {
        const bool done = with_server(false, [&](const server_messages::With& with) { return server_messages::remove(with, id, why); });
        if (done && !ui::quitting())
            aurore::sync([id, turn]() {
                if (turn != s_turn) return;
                std::erase_if(s_state.messages, [&](const server_space::Message& m) { return m.id == id; });
                take_back();
                tell_bell();
            });
        return done;
    };
    service.sign_in_again = [changed]() { lantern_server_flow::sign_in_again(changed); };
    aurore::Application::pushActivity(new ServerMessagesActivity(std::move(service)));
}

void forget()
{
    klog::debug("messages", "all forgotten: the server or its access changed");
    s_turn++;
    const bool line = shown();
    s_state         = {};
    s_state.asked   = line;
    s_answered = false;
    s_looked.reset();
    take_back();
    tell_bell();
    ui::in_background("Seen messages", []() {
        const std::lock_guard hold(s_seen_lock);
        seen_messages::forget();
    });
}

}   // namespace server_messages_flow

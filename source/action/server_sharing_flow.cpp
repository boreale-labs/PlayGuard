// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/server_sharing_flow.hpp"

#include <atomic>
#include <aurore.hpp>
#include <chrono>
#include <format>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <lantern/lantern.hpp>

#include "action/lantern_server_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/play_journal_flow.hpp"
#include "action/sharing_flow.hpp"
#include "app.hpp"
#include "core/calendar.h"
#include "core/sys_platform.h"
#include "core/sysinfo.h"
#include "core/sysmodule_nx.h"
#include "lantern_kit/platform.hpp"
#include "lantern_kit/session.hpp"
#include "lantern_kit/sharing.hpp"
#include "ui/play_ui.hpp"
#include "util/activity_archive.hpp"
#include "util/console_telemetry.hpp"
#include "util/date.hpp"
#include "kit_text.hpp"
#include "util/klog.hpp"
#include "util/modules.hpp"
#include "util/paths.hpp"

using lantern_kit::Server;
using lantern_kit::SharingSent;
using Clock = std::chrono::steady_clock;

namespace server_sharing_flow
{

namespace
{
constexpr auto TRY_EVERY = std::chrono::hours(1);
constexpr auto READ_WITHIN = std::chrono::hours(12);

bool                             s_started = false;
bool                             s_sending = false;
std::optional<Clock::time_point> s_tried;
std::set<std::string>            s_terms_shown;   // by uid, this run (UI thread)

// What the document is filled from, noted on the UI thread for the thread that
// sends it.
std::atomic<bool> s_ready = false;    // this run's play data is read, and in the archive
std::atomic<bool> s_wanted = false;   // a document waits for it
std::mutex        s_days_lock;
std::optional<play_journal::Days> s_days;   // what the archive misses nothing of

void look_at_the_play_data()
{
    const auto stats = play_data::latest("");
    LocalTime  t;
    const TimeRule* rule = time_console_rule();
    const bool dated = stats && rule && rule->to_local(rule->ctx, stats->now, &t);
    // A history: the days of this read are in the archive.
    const bool ready = play_data::fresh("", READ_WITHIN) && !play_data::busy("") && !play_journal_flow::running() && (!dated || play_data::history(""));
    if (ready) {
        const std::lock_guard hold(s_days_lock);
        s_days = dated && activity_archive::recordable(*stats) ? play_journal_flow::covered(date::days_from_civil({ t.year, t.month, t.day })) : std::nullopt;
    }
    if (ready != s_ready) klog::debug("sharing", "play data {}", ready ? "read: a document can be made" : "being read");
    s_ready = ready;
}

console_telemetry::System system_now()
{
    console_telemetry::System out;
    SysInfo sys = {};
    sysinfo_get(&sys);
    out.model   = sys.product_model;
    out.switch2 = sys_platform_get_is_switch2();
    if (sys.hos_version) {
        char version[16] = "";
        sysinfo_version_string(sys.hos_version, version, sizeof version);
        out.version = version;
    }
    if (sys.is_atmosphere && sys.ams_valid) out.atmosphere = std::format("{}.{}.{}", sys.ams_major, sys.ams_minor, sys.ams_micro);
    const modules::Module& agent = modules::get(modules::Id::Agent);
    if (sysmodule_running(agent.tid, nullptr)) {
        out.agent         = agent.title;
        out.agent_version = modules::state(paths::sd_root(), agent).version;
    }
    return out;
}

// Off the UI thread. What the person did not agree to is taken out after it.
void fill(lantern::Telemetry* document)
{
    document->system = console_telemetry::system_of(system_now());
    std::optional<play_journal::Days> days;
    {
        const std::lock_guard hold(s_days_lock);
        days = s_days;
    }
    if (!days) return klog::info("sharing", "minutes played left out: the play log is not read whole");
    std::vector<activity_log::Row> rows;
    if (const auto out = activity_archive::load_all(paths::nand_dir() + "/activity", &rows); out.refused)
        return klog::warn("sharing", "minutes played left out: {}", out.error);
    document->play = console_telemetry::play_of(rows, *days);
    if (!document->play) return;
    klog::debug("sharing", "minutes played: {} game(s), {} to {}, {} week(s) not whole", document->play->titles.size(),
                std::string_view(document->play->first_week), std::string_view(document->play->last_week), document->play->partial.size());
}

sharing_flow::App app_of()
{
    sharing_flow::App app;
    app.homebrew = "dev.boreale.playguard";   // on every server: never changed
    app.reads    = { sharing::Item::SYSTEM, sharing::Item::PLAY, sharing::Item::SEEN };
    app.allowed  = []() {
        if (pin_lock::confirm()) return true;
        klog::info("sharing", "a yes refused: no PIN");
        ui::refuse(pin_lock::refusal_text());
        return false;
    };
    app.ready = []() {
        if (!s_ready) s_wanted = true;
        return s_ready.load();
    };
    app.fill = fill;
    return app;
}

std::optional<Server> signed_in()
{
    auto server = lantern_server_flow::current();
    if (server && server->uid.empty()) server.reset();
    return server;
}
}   // namespace

void install()
{
    sharing_flow::set_app(app_of());
}

void start(aurore::Activity* main)
{
    s_started = true;
    play_data::listen([]() { look_at_the_play_data(); });
    look_at_the_play_data();
    if (const auto server = signed_in()) sharing_flow::ask_at_start(*server, app_of(), main);
    else klog::verbose("sharing", "no server signed in to");
}

void tick()
{
    if (!s_started || s_sending) return;
    const auto server = signed_in();
    if (!server || ui::game_behind()) return;
    look_at_the_play_data();
    if (s_wanted && !s_ready) {
        if (!play_data::fresh("", READ_WITHIN) && !play_data::busy("")) play_data::fetch(nullptr);
        return;
    }
    if (!s_wanted.exchange(false) && s_tried && Clock::now() - *s_tried < TRY_EVERY) return;
    s_tried   = Clock::now();
    s_sending = true;
    ui::in_background("Sharing of the day", [server = *server, app = app_of()]() {
        const SharingSent how = sharing_flow::send_if_due(server, app);
        if (how != SharingSent::NOTHING) klog::info("sharing", "of the day: {}", lantern_kit::name(how));
        if (ui::quitting()) return;
        aurore::sync([]() { s_sending = false; });
    });
}

void ask(const Server& server)
{
    sharing_flow::ask(server, app_of());
}

void open()
{
    if (ui::refuse_read_only()) return;
    if (const auto server = signed_in()) sharing_flow::open(*server, app_of());
}

Standing standing(const Server& server)
{
    Standing out;
    if (server.uid.empty()) return out;
    const sharing_flow::App app = app_of();
    // The date only dates download speeds, which PlayGuard does not read.
    const auto today = []() { return std::chrono::year_month_day(std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())); };
    const sharing::State state = lantern_kit::Sharing(server, app.homebrew, app.reads, lantern_kit::make_world, today).load();
    out.offer = state.on.empty() ? state.offer : sharing::Offer::ASKS;   // something on: a setting to stop it
    out.held  = state.held;
    out.owes  = !sharing::owed(state).empty();
    out.away  = lantern_kit::stays_away(server.uid);
    klog::debug("sharing", "standing: held {}, owes {}, away {}", out.held, out.owes, out.away);
    // Told once by the read that sees it: said here too, not lost.
    if (state.stopped_elsewhere && !ui::quitting())
        aurore::sync([name = lantern_server_flow::name_of(server)]() {
            ui::notice("shield", ui::Check::Warn, kit_text::str("terms/stopped_elsewhere"), kit_text::str("terms/stopped_elsewhere_text", name));
        });
    return out;
}

void terms(std::function<void()> done)
{
    if (ui::refuse_read_only()) return;
    const auto server = signed_in();
    if (!server) return;
    klog::info("sharing", "what the server requires asked for");
    s_terms_shown.insert(server->uid);
    sharing_flow::held(*server, app_of(), [server = *server, done = std::move(done)]() {
        // Agreed: the document that holds what is required opens the server again.
        ui::in_background("Sharing", [server, done, app = app_of()]() {
            const SharingSent how = sharing_flow::send_if_due(server, app);
            klog::verbose("sharing", "after the question: {}", lantern_kit::name(how));
            if (ui::quitting()) return;
            aurore::sync([done]() {
                if (done) done();
            });
        });
    });
}

void terms_once(const std::string& uid, std::function<void()> done)
{
    if (uid.empty() || s_terms_shown.contains(uid) || app::read_only()) return;
    klog::info("sharing", "the server holds this app: what it requires is shown, once for this run");
    terms(std::move(done));
}

}   // namespace server_sharing_flow

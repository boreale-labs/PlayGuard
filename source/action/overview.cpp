// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "action/overview.hpp"

#include <algorithm>
#include <chrono>

#include "action/notice_sources.hpp"
#include "action/outside_watch.hpp"
#include "action/play_data.hpp"
#include "action/session_pause.hpp"
#include "action/timer_health.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;

namespace overview
{

namespace
{
TodayLog read_today_log()
{
    // Read again in the background when older than a few minutes.
    TodayLog out;
    const auto log = play_data::latest("");
    out.ok = log && log->windows_ok;
    out.played_s = out.ok ? play_data::today_total_s(*log) : 0;
    klog::verbose("overview", "today's log (ok {}, {} s played)", out.ok, (unsigned long long)out.played_s);
    if (!play_data::fresh("", std::chrono::minutes(5)) && !play_data::busy("")) {
        klog::debug("overview", "play data older than 5 minutes, read again in the background");
        play_data::fetch(nullptr);
    }
    out.played_min = (uint16_t)std::min<uint64_t>(1440, (out.played_s + 30) / 60);
    return out;
}
}   // namespace

Reading read()
{
    // The time of day, for every helper below (the outside watch, the timer
    // health, the bell), read once.
    ui::SameTime same;
    Reading r;
    // One pctl session with only what the main screen shows, and the network
    // clock's accuracy flag alone. Each reading timed on its own: the cold
    // first refresh (125 ms on the console) is not told apart otherwise.
    {
        perf::Timed t("Overview: console readings");
        pctl_overview_fetch(&r.status, &r.pt);
        r.accuracy_rc = time_network_accuracy(&r.accurate);
        sysinfo_get(&r.sys);
    }
    ui::note_unlocked(r.status.temp_unlocked_ok, r.status.temp_unlocked);
    // Paused for the parent here: the day as it is for the child.
    session_pause::shown_as_locked(&r.status, &r.pt);
    r.unlocked = r.status.temp_unlocked_ok && r.status.temp_unlocked;
    r.has_pin  = r.status.pin_length_ok && r.status.pin_length > 0;
    klog::debug("overview", "console read (restriction on {} ok {}, unlocked {}, pin {}, timer valid {} enabled {}, applet {})",
                r.status.restriction_enabled, r.status.restriction_enabled_ok, r.unlocked, r.has_pin, r.pt.valid, r.pt.enabled,
                r.sys.applet_mode);
    if (R_FAILED(r.accuracy_rc)) klog::warn("overview", "network clock accuracy unreadable, rc 0x{:x}", (unsigned)r.accuracy_rc);
    {
        perf::Timed t("Overview: today's log");
        r.log = read_today_log();
    }
    // Changes seen outside PlayGuard, and whether the console counts at all.
    {
        perf::Timed t("Overview: outside watch");
        outside_watch::observe(r.pt);
        outside_watch::observe_accounts();   // once per run; flagged in the Activity tab
        r.outside = outside_watch::notice_lines();
        r.stalled = timer_health::observe(r.pt);
    }
    {
        perf::Timed t("Overview: bell");
        // The same readings for the notification bell.
        notice_sources::note_timer_stalled(r.stalled);
        notice_sources::refresh_status(r.status, r.pt, r.sys, r.accuracy_rc, r.accurate);
    }
    if (r.stalled) klog::warn("overview", "the timer seems stalled (not counting)");
    if (!r.outside.empty()) klog::info("overview", "{} change(s) seen outside PlayGuard", r.outside.size());
    return r;
}

RingWords ring_words(const PtState& pt, const pt_logic::RingState& ring)
{
    switch (ring.kind) {
        case pt_logic::RingState::NO_PLAY:
            // A day without play: said in words, not as "0 min".
            return { "playguard/cadran/today/no_play"_i18n,
                     ring.unlocked ? "playguard/cadran/today/unlocked"_i18n : "playguard/cadran/today/today"_i18n };
        case pt_logic::RingState::ON_HOLD: return { ui::fmt_limit(ring.limit), "playguard/cadran/today/unlocked"_i18n };
        case pt_logic::RingState::FREE: return { "playguard/cadran/today/free"_i18n, "playguard/cadran/today/no_limit"_i18n };
        case pt_logic::RingState::TIME_UP: return { ui::fmt_played(0), "playguard/cadran/today/time_up"_i18n };
        case pt_logic::RingState::COUNTING:
            return { ui::fmt_time_left((uint64_t)pt.remaining_ns), "playguard/cadran/today/left"_i18n };
        case pt_logic::RingState::IDLE: return { ui::fmt_limit(ring.limit), "playguard/cadran/today/today"_i18n };
        case pt_logic::RingState::UNKNOWN: break;
    }
    return { "—", "" };
}

}   // namespace overview

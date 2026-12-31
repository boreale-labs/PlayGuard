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
#include "util/date.hpp"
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
    ui::note_restriction(r.status.restriction_enabled_ok, r.status.restriction_enabled);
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

std::string played_words(const PtState& pt, bool unlocked, const TodayLog& log)
{
    using Ring = pt_logic::RingState;
    if (!pt.fw_supported) return "playguard/play_timer/fw_too_old_short"_i18n;
    if (!pt.valid || !pt.enabled_valid) return "playguard/dashboard/gauge_unknown"_i18n;
    const Ring st = pt_logic::ring_state(pt, ui::today_weekday(), unlocked);
    klog::verbose("overview", "time played: state {} (limit {}, played {}, over {}, unlocked {})", (int)st.kind, (int)st.limit, (int)st.played,
                  (int)st.over, st.unlocked);
    switch (st.kind) {
        case Ring::NO_PLAY:
            // A day without play in words ("0 min (no play)" said it twice).
            return st.unlocked ? "playguard/cadran/today/head_unlocked_no_play"_i18n : "playguard/cadran/today/head_no_play"_i18n;
        case Ring::FREE:
            return log.ok ? aurore::getStr("playguard/dashboard/gauge_none_played", ui::fmt_duration(log.played_s))
                          : "playguard/dashboard/gauge_none"_i18n;
        case Ring::ON_HOLD:
            // The countdown may be off while unlocked: the limit is on hold.
            return aurore::getStr("playguard/cadran/today/head_unlocked", ui::fmt_limit(st.limit));
        case Ring::TIME_UP:
            if (st.over < 0 || (pt.restricted_valid && pt.restricted)) return "playguard/dashboard/gauge_reached"_i18n;
            // Past the limit, the console only warning: the time over it.
            return aurore::getStr("playguard/dashboard/gauge_over", ui::fmt_played((uint16_t)st.played), ui::fmt_limit(st.limit),
                                  ui::fmt_played((uint16_t)st.over));
        case Ring::COUNTING:
            return aurore::getStr("playguard/dashboard/gauge_known", ui::fmt_played((uint16_t)st.played), ui::fmt_limit(st.limit));
        case Ring::IDLE:
            // No game counted yet by the timer: the log's figure, marked as an
            // estimate (it counts PlayGuard opened over a game, for instance).
            return log.ok ? aurore::getStr("playguard/dashboard/gauge_log", ui::fmt_duration(log.played_s), ui::fmt_limit(st.limit))
                          : "playguard/dashboard/gauge_idle"_i18n;
        case Ring::UNKNOWN: break;
    }
    return "playguard/dashboard/gauge_unknown"_i18n;
}

Ahead ahead(const PtState& pt, bool unlocked, int extra)
{
    using Stop = pt_logic::NextStop;
    const int       today = ui::today_weekday();
    const LocalTime now   = ui::local_now();
    Ahead a;
    a.now = now.hour * 60 + now.minute;
    // Unlocked, or the timer off: nothing stops play.
    if (!unlocked && pt.fw_supported && pt.valid && pt.enabled_valid && pt.enabled) {
        const uint16_t limit = pt.day_min[today];
        a.no_limit = limit == PT_DAY_NOLIMIT;
        const int over = pt_logic::over_limit_min(pt, today);
        if (!a.no_limit && pt.remaining_valid && pt.remaining_ns > 0 && over < 0)
            a.left = (int)((uint64_t)pt.remaining_ns / 60000000000ULL);
        // The amount added to the limit (24 h at most, as add_extra_minutes
        // writes it), from the time left or the time over it.
        if (extra > 0 && !a.no_limit && pt.remaining_valid) {
            const int base  = over >= 0 ? -over : std::max(0, a.left);
            const int added = std::min(24 * 60, limit + extra) - limit;
            if (base + added > 0) {
                a.left       = base + added;
                a.with_extra = true;
            }
        }
        a.stop = pt_logic::next_stop(a.now, a.left, pt.bed[today]);
    }
    const std::string amount = ui::fmt_limit((uint16_t)extra);
    const std::string at     = date::hh_mm(a.stop.at);
    a.icon = a.stop.kind == Stop::TIME_UP ? "timer" : "moon";
    if (unlocked && pt.valid && pt.day_min[today] != PT_DAY_NOLIMIT) {
        // Nothing stops play while unlocked: the headline says the limit is
        // on hold, this line why.
        a.text = "playguard/dashboard/gauge_unlocked"_i18n;
        a.icon = "unlock";
    } else if (a.stop.kind == Stop::TIME_UP) {
        a.text = a.with_extra ? aurore::getStr("playguard/cadran/today/next_with_extra", amount, at) : aurore::getStr("playguard/cadran/today/next_time_up", at);
    } else if (a.stop.kind == Stop::BEDTIME) {
        a.text = a.with_extra ? aurore::getStr("playguard/cadran/today/next_with_extra_bed", amount, at)
                              : aurore::getStr("playguard/cadran/today/next_bedtime", at, ui::fmt_limit((uint16_t)a.stop.in));
    } else if (a.stop.kind == Stop::BEDTIME_NOW) {
        a.text = aurore::getStr("playguard/cadran/today/next_bedtime_now", at);
    }
    klog::verbose("overview", "next stop kind {} at {} (in {}), left {} min, extra {}, unlocked {}", (int)a.stop.kind, a.stop.at, a.stop.in, a.left, extra,
                  unlocked);
    return a;
}

}   // namespace overview

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/child_words.hpp"

#include "ui/play_ui.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

namespace child_words
{

Says read(const PtState& pt)
{
    // The weekday and the time of day below, read at one moment.
    ui::SameTime same;
    const int today = ui::today_weekday();
    Says says;
    // As on Today (pt_logic::ring_state), in the child's words.
    const pt_logic::RingState& st = says.ring = pt_logic::ring_state(pt, today, ui::known_unlocked());
    switch (st.kind) {
        case pt_logic::RingState::NO_PLAY:
            says.left = "playguard/cadran/today/no_play"_i18n;
            says.caption = st.unlocked ? "playguard/cadran/child/on_hold"_i18n : "playguard/cadran/today/today"_i18n;
            break;
        case pt_logic::RingState::ON_HOLD:
            says.left = ui::fmt_limit(st.limit);
            says.caption = "playguard/cadran/child/on_hold"_i18n;
            break;
        case pt_logic::RingState::FREE:
            says.left = "playguard/cadran/today/free"_i18n;
            says.caption = "playguard/cadran/today/no_limit"_i18n;
            break;
        case pt_logic::RingState::TIME_UP:
            // Suspended, or past the limit with the console only warning.
            says.left = ui::fmt_played(0);
            says.caption = aurore::getStr("playguard/cadran/child/of", ui::fmt_limit(st.limit)) + " · " + "playguard/cadran/today/time_up"_i18n;
            break;
        case pt_logic::RingState::COUNTING:
            says.left = ui::fmt_time_left(pt.remaining_ns);
            says.caption = aurore::getStr("playguard/cadran/child/of", ui::fmt_limit(st.limit));
            break;
        case pt_logic::RingState::IDLE:
            says.left = ui::fmt_limit(st.limit);
            says.caption = "playguard/cadran/today/today"_i18n;
            break;
        case pt_logic::RingState::UNKNOWN:
            break;
    }
    // When it ends, by the clock, as Today says it (not after the bedtime
    // alarm: its chip says when).
    const LocalTime now = ui::local_now();
    says.next   = pt_logic::next_stop(now.hour * 60 + now.minute, st.left, pt.bed[today]);
    says.ending = says.next.kind == pt_logic::NextStop::TIME_UP;
    // The bedtime before the time is up (or on a day without a limit, its
    // last hour): counted down to it instead.
    says.to_bed = pt_logic::counts_to_bed(says.next, st.left, st.kind == pt_logic::RingState::FREE);
    if (says.to_bed) {
        says.left    = ui::fmt_played((uint16_t)says.next.in);
        says.caption = "playguard/cadran/child/until_bed"_i18n;
    }
    says.last = (says.ending || says.to_bed) && says.next.in <= LAST_MINUTES;
    if (pt.bedtime_valid && pt.bedtime_enabled) {
        says.bed = date::hh_mm(pt.bedtime_hour, pt.bedtime_minute);
        // Only once it is near: before, nothing calls for attention.
        const int until = (pt.bedtime_hour * 60 + pt.bedtime_minute - (now.hour * 60 + now.minute) + 24 * 60) % (24 * 60);
        says.bed_soon = until <= BED_SOON;
    }
    klog::verbose("cadran_child", "child screen: '{}' ({}), next stop {} in {} min", says.left, says.caption, (int)says.next.kind, says.next.in);
    return says;
}

}   // namespace child_words

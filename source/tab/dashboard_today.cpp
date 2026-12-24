// DashboardTab — Today's time: the headline over the ring, the ring, what
// stops play next, the text size, the profile and today's limit.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "tab/dashboard_tab.hpp"

#include <algorithm>

#include <aurore/cadran/ui/cadran_kit.hpp>

#include "action/overview.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_logic.hpp"
#include "action/week_budget_flow.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/profiles.hpp"

using namespace aurore::literals;

// The time played today in words, over the ring's buttons.
void DashboardTab::show_headline(bool unlocked, const overview::TodayLog& log)
{
    ui::set_text(headline, overview::played_words(this->pt, unlocked, log));
}

void DashboardTab::show_ring(bool unlocked)
{
    const PtState& timer = this->pt;
    const int today = ui::today_weekday();
    // Larger text: the day and its limit only ("THURSDAY · 2 h"), on one line.
    if (aurore::Label::getFontScale() > 1.0f) {
        const uint16_t day_limit = timer.valid ? timer.day_min[today] : PT_DAY_NOLIMIT;
        const std::string value = !timer.valid ? "—"
                                  : day_limit == 0 && (unlocked || timer.enabled) ? "playguard/cadran/today/no_play"_i18n
                                  : day_limit == PT_DAY_NOLIMIT || !timer.enabled ? "playguard/cadran/today/free"_i18n
                                                                                  : ui::fmt_limit(day_limit);
        // The day in capitals, as the kicker; the limit as everywhere else.
        kicker->setText(aurore::getStr("playguard/cadran/today/kicker_short", cadran::upper(ui::day_name(today)), value));
    } else {
        kicker->setText(cadran::upper(aurore::getStr("playguard/cadran/today/kicker", ui::day_name_in_text(today))));
    }
    const pt_logic::RingState st = pt_logic::ring_state(timer, today, unlocked);
    const overview::RingWords words = overview::ring_words(timer, st);
    // Nothing counted yet: the track alone (the child screen's ring shows it
    // whole, as the time left).
    klog::debug("tab", "today: ring '{}' / '{}' (state {}, fraction {:.2f})", words.value, words.caption, (int)st.kind, st.fraction);
    ring->setFraction(st.kind == pt_logic::RingState::IDLE ? -1.0f : st.fraction);
    // Today's extra time, the end of today's limit.
    const uint16_t day_limit = timer.valid ? timer.day_min[today] : PT_DAY_NOLIMIT;
    const int extra = timer.valid ? pt_flow::extra_today_minutes(timer) : 0;
    ring->setExtra(!unlocked && extra > 0 && day_limit != PT_DAY_NOLIMIT && day_limit > 0 ? (float)extra / (float)day_limit : 0.0f);
    ring->setValue(words.value);
    ring->setCaption(words.caption);
}

void DashboardTab::show_next(bool unlocked)
{
    const PtState& timer = this->pt;
    // With the amount whose chip has the focus
    const overview::Ahead ahead = overview::ahead(timer, unlocked, this->preview_extra);
    const pt_logic::NextStop& n = ahead.stop;
    if (!ahead.text.empty()) {
        ui::set_text(this->next_text, ahead.text);
        this->next_icon->setIcon(ahead.icon);
    }
    // Before the time up or the bedtime alarm, the rest of the day as a line
    // in place of the words: now, then each of them that is today's. Its
    // teal says play is allowed until then: not once the day's time is
    // spent (a warning only, no play today), where the words stay.
    const bool line = n.kind == pt_logic::NextStop::TIME_UP ||
                      (n.kind == pt_logic::NextStop::BEDTIME && (ahead.no_limit || ahead.left >= 0));
    if (line) {
        const PtBedtime& bed = timer.bed[ui::today_weekday()];
        const int start = bed.hour * 60 + bed.minute, end = bed.end_hour * 60 + bed.end_minute;
        const int bed_at = bed.on && start > end && ahead.now < start ? start : -1;
        int up = ahead.left >= 0 && ahead.now + ahead.left < 24 * 60 ? ahead.now + ahead.left : -1;
        if (up >= 0 && bed_at >= 0 && up >= bed_at) up = -1;   // the alarm comes first
        // An amount focused that the alarm would cut short: the alarm says so.
        const bool bed_first = ahead.with_extra && n.kind == pt_logic::NextStop::BEDTIME;
        this->timeline->show(ahead.now, up, bed_at,
                             ahead.with_extra ? aurore::getStr("playguard/cadran/today/tl_with", ui::fmt_limit((uint16_t)this->preview_extra))
                                        : "playguard/cadran/today/tl_time_up"_i18n,
                             bed_first ? "playguard/cadran/today/tl_bed_first"_i18n : "");
    }
    ui::set_visible(this->timeline, line);
    ui::set_visible(this->next, !ahead.text.empty() && !line);
}

void DashboardTab::fit_text_size()
{
    // Larger text (on the TV): the same screen in the same height. The kicker
    // shortened to the day and its limit (show_ring()), the buttons and the
    // cards a little tighter.
    const bool larger = aurore::Label::getFontScale() > 1.0f;
    kicker->setMarginBottom(larger ? 2 : 10);
    actions->setMarginTop(larger ? 6 : 14);
    actions->setMarginBottom(larger ? 4 : 12);
    for (aurore::View* button : { stop.getView(), child.getView(), limit.getView(), profile.getView() })
        button->setHeight(larger ? 40 : 48);
    for (aurore::View* card : { bed_card.getView(), pc_card.getView(), clock_card.getView() }) {
        static_cast<aurore::Box*>(card)->setPaddingTop(larger ? 10 : 20);
        static_cast<aurore::Box*>(card)->setPaddingBottom(larger ? 10 : 20);
    }
}

void DashboardTab::show_profile()
{
    // Once there is a profile: the one in force by its name, else the list.
    const bool any = profiles::count() > 0 && this->pt.fw_supported && this->pt.valid;
    if (any) {
        const std::string current = profiles::match(week_budget_flow::as_set(this->pt).day_min);
        const std::string text = current.empty() ? "playguard/cadran/today/profiles"_i18n : current;
        if (profile->getText() != text) {
            if (current.empty()) klog::debug("tab", "today: profile button now the list, no saved profile in force");
            else klog::debug("tab", "today: profile button now '{}'", current);
            profile->setText(text);
            cadran::kit::fit_button(profile);
        }
    }
    ui::set_visible(profile.getView(), any);
}

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/play_detail_screens.hpp"

#include <format>
#include <string>

#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/play_data.hpp"
#include "action/shown_account.hpp"
#include "ui/play_ui.hpp"
#include "util/activity_summary.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;

namespace
{
std::string day_name(int wday)
{
    return aurore::getStr(std::format("cadran/days/{}", wday % 7));
}
}   // namespace

PlayDetailScreen::~PlayDetailScreen()
{
    play_data::unlisten(this->listener);
}

void PlayDetailScreen::start(const std::string& title)
{
    // Whose figures these are, when it is one account's
    const PlayAccount* who = shown_account::get();
    if (auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView()))
        frame->setTitle(who ? title + " · " + shown_account::label(who) : title);
    this->listener = play_data::listen([this]() {
        if (ui::on_top(this)) this->fill();
        else this->stale = true;
    });
    this->fill();
}

void PlayDetailScreen::onResume()
{
    aurore::Activity::onResume();
    if (!this->stale) return;
    this->stale = false;
    aurore::sync(ui::guarded(this->alive, [this]() { this->fill(); }));
}

void PlaySummaryScreen::onContentAvailable()
{
    klog::info("activity", "screen 'summary' opened");
    none->setSingleLine(false);
    period->registerClickAction([this](aurore::View*) {
        shown_account::pick_period([this]() { this->fill(); });
        return true;
    });
    pctl_play_timer_query(&this->pt);
    cadran::List(this->getContentView(), true).apply({ { "ps_period", "calendar" }, { "ps_per_day", "timer" }, { "ps_top", "gamepad" },
                                                       { "ps_days_played", "check" }, { "ps_busiest", "activity" }, { "ps_session", "history" } });
    this->start("playguard/activity/section_summary"_i18n);
    aurore::Application::giveFocus(period.getView());
}

void PlaySummaryScreen::fill()
{
    perf::Timed timed("Activity summary");   // the diagnostic report's timings
    const int p = config::get().activity_period;
    period->setDetailText(aurore::getStr(std::format("playguard/activity/periods/{}", p)));
    const auto data = shown_account::stats();
    const auto history = play_data::history(shown_account::key());
    const activity_summary::Extra extra = data ? activity_summary::make_extra(*data, history.get()) : activity_summary::Extra();
    const activity_summary::Summary sum = data ? activity_summary::summarize(*data, p, &extra) : activity_summary::Summary();

    const bool week = data && data->windows_ok;
    if (week) {
        // Every account: each day's current limit as a line (the limit is the
        // console's, not an account's). A day above it is drawn in amber.
        const bool with_limits = !shown_account::get() && this->pt.fw_supported && this->pt.valid;
        uint16_t limits[7];
        for (int k = 0; k < 7; k++) limits[k] = with_limits ? this->pt.day_min[data->day_wday[k] % 7] : PT_DAY_NOLIMIT;
        days->show(*data, with_limits ? limits : nullptr);
    }
    const bool has_average = sum.known && sum.days > 0, has_top = sum.known && sum.top_game;
    const bool has_days = sum.known && sum.days_played >= 0, has_busiest = sum.known && sum.busiest >= 0;
    const bool has_session = sum.known && sum.session_s > 0;
    if (has_average)
        per_day->setDetailText(p == activity_summary::AllTime ? ui::fmt_per_day_over(sum.per_day_s, sum.days) : ui::fmt_duration(sum.per_day_s));
    if (has_top) top->setDetailText(play_data::game_name(*sum.top_game) + " · " + ui::fmt_duration(sum.top_s));
    if (has_days) days_played->setDetailText(aurore::getStr("playguard/activity/summary/days_played_value", sum.days_played));
    if (has_busiest) busiest->setDetailText(day_name(data->day_wday[sum.busiest]) + " · " + ui::fmt_duration(sum.busiest_s));
    if (has_session) session->setDetailText(ui::fmt_duration(sum.session_s));
    // Nothing to sum up over this period: said, the period can be changed above.
    const bool empty = !has_average && !has_top && !has_days && !has_busiest && !has_session;
    none->setText(data ? aurore::getStr(std::format("playguard/activity/none/{}", p)) : "playguard/activity/loading"_i18n);
    ui::set_visible_all({
        { days.getView(), week },
        { per_day.getView(), has_average },
        { top.getView(), has_top },
        { days_played.getView(), has_days },
        { busiest.getView(), has_busiest },
        { session.getView(), has_session },
        { none.getView(), empty },
    });
}

void PlayHoursScreen::onContentAvailable()
{
    klog::info("activity", "screen 'hours' opened");
    static_cast<aurore::Label*>(this->getView("ph_legend"))->setSingleLine(false);
    cadran::List(this->getContentView(), true).apply({ { "ph_sessions", "list" }, { "ph_longest", "timer" }, { "ph_busy_hours", "activity" }, { "ph_late", "moon" } });
    this->start("playguard/activity/section_hours"_i18n);
}

void PlayHoursScreen::fill()
{
    perf::Timed timed("Activity hours");   // the diagnostic report's timings
    const auto data = shown_account::stats();
    const activity_summary::Hours h = data ? activity_summary::hours(*data) : activity_summary::Hours();
    if (data) hours->show(*data);
    if (h.sessions)
        sessions->setDetailText(aurore::getStr("playguard/activity/hours/sessions_value", (int)h.sessions, ui::fmt_duration(h.average_s)));
    if (h.longest_day >= 0) longest->setDetailText(ui::fmt_duration(h.longest_s) + " · " + day_name(data->day_wday[h.longest_day]));
    if (h.busy_from >= 0)
        busy_hours->setDetailText(aurore::getStr("playguard/activity/hours/busy_value", std::format("{:02d}:00", h.busy_from),
                                                 std::format("{:02d}:00", h.busy_from + 2)));
    late->setDetailText(ui::fmt_duration(h.late_s));
    ui::set_visible_all({
        { sessions.getView(), h.sessions > 0 },
        { longest.getView(), h.longest_day >= 0 },
        { busy_hours.getView(), h.busy_from >= 0 },
        { late.getView(), true },   // always one line to be on
    });
}

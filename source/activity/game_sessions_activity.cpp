// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/game_sessions_activity.hpp"

#include <algorithm>
#include <format>

#include <aurore/cadran/ui/cadran_kit.hpp>

#include "action/game_sessions_flow.hpp"
#include "action/homebrews.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;

namespace
{
constexpr size_t LINES_A_FRAME = 5;

bool local(uint64_t at, LocalTime* out)
{
    const TimeRule* rule = time_console_rule();
    return rule && rule->to_local(rule->ctx, at, out);
}

std::string ymd(const LocalTime& t)
{
    return std::format("{:04d}-{:02d}-{:02d}", (int)t.year, (int)t.month, (int)t.day);
}

// "Sat 12 Dec" this year, "2025-12-12" before.
std::string day_text(uint64_t at)
{
    LocalTime t;
    if (!local(at, &t)) return "?";
    const std::string day = ymd(t);
    return day.substr(0, 4) == ui::today_date().substr(0, 4) ? cadran::kit::short_date(day) : day;
}

// "Sat 12 Dec, 16:30 to 17:45"
std::string when_text(const game_sessions::Session& s)
{
    LocalTime from, to;
    if (!local(s.from, &from) || !local(s.to, &to)) return "?";
    return day_text(s.from) + " · " +
           aurore::getStr("playguard/activity/hours/busy_value", std::format("{:02d}:{:02d}", (int)from.hour, (int)from.minute),
                          std::format("{:02d}:{:02d}", (int)to.hour, (int)to.minute));
}
}   // namespace

GameSessionsActivity::GameSessionsActivity(uint64_t game, std::string shown, play_data::Key whose)
    : id(game), name(std::move(shown)), account(std::move(whose))
{
}

void GameSessionsActivity::onContentAvailable()
{
    klog::debug("sessions", "GameSessionsActivity: opened ({})", this->account.empty() ? "every account" : "one account");
    for (aurore::Label* l : { title.getView(), status.getView(), note.getView() }) l->setSingleLine(false);
    title->setText(this->account.empty() ? this->name : this->name + " · " + homebrews::account_name(this->account));
    const auto progressed = [this](int percent) { loading->setText(aurore::getStr("playguard/activity/sessions/loading", percent)); };
    progressed(0);
    game_sessions_flow::read(this->id, this->account, this->alive, progressed,
                             [this](Result rc, std::shared_ptr<const game_sessions::Sessions> found) { this->show(rc, found); });
}

void GameSessionsActivity::show(Result rc, const std::shared_ptr<const game_sessions::Sessions>& found)
{
    perf::Timed timed("Game sessions shown");   // the diagnostic report's timings
    const bool any = found && found->count;
    ui::set_visible_all({ { progress.getView(), false }, { status.getView(), !any },
                          { sessions.getView(), any }, { longest.getView(), any },
                          { weekdays_header.getView(), any }, { weekdays.getView(), any },
                          { latest_header.getView(), any }, { latest.getView(), any }, { note.getView(), any } });
    if (!found) {
        status->setText("playguard/activity/err_log"_i18n + " — " + ui::rc_text(rc));
        status->setThemeColor("textColor", "cadran/amber");
        return;
    }
    if (!any) {
        status->setText("playguard/activity/sessions/none"_i18n);
        return;
    }
    sessions->setDetailText(aurore::getStr("playguard/activity/hours/sessions_value", (int)found->count,
                                           ui::fmt_duration(found->seconds / found->count)));
    longest->setDetailText(ui::fmt_duration(found->longest.seconds) + " · " + day_text(found->longest.from));
    weekdays->show_weekdays(found->weekday_s.data(), ui::week_first());
    note->setText(aurore::getStr("playguard/activity/sessions/note", day_text(found->since)));
    this->add_latest(found, 0);
}

// A few lines a frame: all of them at once would hold one on the console.
void GameSessionsActivity::add_latest(const std::shared_ptr<const game_sessions::Sessions>& found, size_t from)
{
    const size_t end = std::min(from + LINES_A_FRAME, found->latest.size());
    for (size_t i = from; i < end; i++) {
        const game_sessions::Session& s = found->latest[i];
        auto* cell = new aurore::DetailCell();
        cell->setFocusable(false);
        cell->setText(when_text(s));
        cell->setDetailText(ui::fmt_duration(s.seconds) +
                            (this->account.empty() ? " · " + game_sessions_flow::who(s, this->id) : std::string()));
        latest->addView(cell);
    }
    if (end < found->latest.size()) aurore::sync(ui::guarded(this->alive, [this, found, end]() { this->add_latest(found, end); }));
}

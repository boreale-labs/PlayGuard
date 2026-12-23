// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/console_telemetry.hpp"

#include <algorithm>
#include <chrono>
#include <map>
#include <set>
#include <utility>

#include "util/activity_history.hpp"
#include "util/date.hpp"
#include "util/number.hpp"
#include "util/title_id.hpp"

namespace console_telemetry
{

namespace
{
constexpr int64_t WEEK = 7;

// Day 0 is a Thursday.
int64_t monday_of(int64_t day)
{
    return day - ((day + 3) % WEEK + WEEK) % WEEK;
}

lantern::String week_of(int64_t monday)
{
    return lantern::iso_week(std::chrono::year_month_day(std::chrono::sys_days(std::chrono::days(monday))));
}

// A game's own id: not a homebrew's forwarder, nor a program of the system.
bool is_game(uint64_t id)
{
    constexpr uint64_t FIRST = 0x0100000000010000ULL, PAST = 0x0200000000000000ULL, PART = 0x1FFF;
    return id >= FIRST && id < PAST && (id & PART) == 0;
}

// One figure for a day and a game, as util/activity_history: every account's
// row when there is one, else the accounts' added up.
struct Figure
{
    bool     whole = false;
    uint64_t everyone = 0, accounts = 0;
    uint64_t seconds() const { return whole ? everyone : accounts; }
};
}   // namespace

std::optional<lantern::TelemetryPlay> play_of(const std::vector<activity_log::Row>& archive, const play_journal::Days& days)
{
    if (days.from > days.through) return std::nullopt;
    const int64_t last  = monday_of(days.through);
    const int64_t first = std::max(monday_of(days.from), last - WEEK * ((int64_t)lantern::telemetry_weeks - 1));
    const int64_t from  = std::max(days.from, first);

    std::set<int64_t> partial;   // by their Monday
    if (from > first) partial.insert(first);
    if (days.through < last + WEEK - 1) partial.insert(last);

    std::map<std::pair<uint64_t, int64_t>, Figure> figures;   // game, day
    for (const activity_log::Row& r : archive) {
        int64_t day = 0;
        if (!date::day_number(r.date, &day) || day < from || day > days.through) continue;
        // It holds the place of what this console may have of that day.
        if (activity_history::is_import(r.source)) {
            partial.insert(monday_of(day));
            continue;
        }
        const uint64_t id = number::parse<uint64_t>(r.title_id, 16).value_or(0);
        if (!is_game(id)) continue;
        Figure& f = figures[{ id, day }];
        if (r.account.empty()) {
            f.whole = true;
            f.everyone += r.seconds;
        } else f.accounts += r.seconds;
    }
    std::map<uint64_t, std::map<int64_t, uint64_t>> seconds;   // game, week
    for (const auto& [key, f] : figures) seconds[key.first][monday_of(key.second)] += f.seconds();

    lantern::TelemetryPlay play;
    play.first_week = week_of(first);
    play.last_week  = week_of(last);
    for (const int64_t monday : partial) play.partial.push_back(week_of(monday));
    for (const auto& [id, weeks] : seconds) {
        lantern::TelemetryPlayTitle title;
        title.title_id = title_id::text(id);
        for (const auto& [monday, s] : weeks)
            if (const uint64_t minutes = std::min<uint64_t>(s / 60, lantern::telemetry_week_max)) title.weeks.emplace_back(week_of(monday), minutes);
        if (!title.weeks.empty()) play.titles.push_back(std::move(title));
    }
    return play;
}

lantern::TelemetrySystem system_of(const System& console)
{
    lantern::TelemetrySystem out;
    // The words of the Switch's profile (Annex A.1); any other model is not said.
    if (console.switch2) out.model = "switch-2";
    else
        switch (console.model) {
            case 1:
            case 3:  out.model = "switch"; break;
            case 4:  out.model = "switch-lite"; break;
            case 6:  out.model = "switch-oled"; break;
            default: break;
        }
    out.version = console.version;
    if (!console.atmosphere.empty()) {
        out.custom.emplace();
        out.custom->name    = "atmosphere";
        out.custom->version = console.atmosphere;
    }
    if (!console.agent.empty()) {
        lantern::TelemetryModule agent;
        agent.name    = console.agent;
        agent.version = console.agent_version;
        out.modules.emplace();
        out.modules->push_back(std::move(agent));
    }
    return out;
}

}   // namespace console_telemetry

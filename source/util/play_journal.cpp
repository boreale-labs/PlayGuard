// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/play_journal.hpp"

#include <algorithm>
#include <set>

#include "util/activity_archive.hpp"
#include "util/date.hpp"
#include "util/json_util.hpp"
#include "util/klog.hpp"

namespace play_journal
{

namespace
{
constexpr int64_t WEEK = 7;
constexpr size_t  GAMES_MAX = 64;   // of one run: one, but for a log with launches missing
}   // namespace

Mark parse(const std::string& in)
{
    Mark mark;
    nlohmann::json j;
    if (!json_util::parse(in, &j) || !j.is_object()) {
        if (!in.empty()) klog::warn("journal", "note of the last reading unreadable, read as none");
        return mark;
    }
    if (json_util::integer_or(j, "schema", 1) > SCHEMA) {
        klog::warn("journal", "note of the last reading of a newer schema, left alone");
        mark.newer = true;
        return mark;
    }
    int64_t day = 0;
    if (date::day_number(json_util::string_at(j, "through"), &day)) mark.through = day;
    if (date::day_number(json_util::string_at(j, "from"), &day)) mark.from = day;
    mark.document = std::move(j);
    return mark;
}

std::string text(const Mark& mark)
{
    nlohmann::json j = mark.document;
    j["schema"] = SCHEMA;
    if (mark.through) j["through"] = date::format(date::civil_from_days(*mark.through));
    else j.erase("through");
    if (mark.from) j["from"] = date::format(date::civil_from_days(*mark.from));
    else j.erase("from");
    return j.dump(2) + "\n";
}

std::optional<int64_t> first_day(const Mark& mark, int64_t today)
{
    if (!mark.through || !mark.from || *mark.through >= today) return 0;
    if (today - *mark.through <= WEEK) return std::nullopt;
    return *mark.through + 1;
}

std::optional<Days> covered(const Mark& mark, int64_t today)
{
    if (first_day(mark, today) || *mark.from >= today) return std::nullopt;
    return Days{ *mark.from, today - 1 };
}

Reader::Reader(Setup setup) : m(std::move(setup)), m_all(m.first == 0), m_oldest(m.today)
{
    m.first = std::max(m.first, date::days_from_civil({ activity_log::MIN_YEAR, 1, 1 }));
}

uint64_t Reader::start_of(int64_t day)
{
    const auto it = m_starts.find(day);
    if (it != m_starts.end()) return it->second;
    return m_starts[day] = m.start_of(day);
}

// The local day `at` is on; `today` for anything later, a day before `first`
// for anything earlier.
int64_t Reader::day_of(uint64_t at)
{
    if (at >= start_of(m.today)) return m.today;
    if (at < start_of(m.first)) return m.first - 1;
    // Days are 24 h but for a clock change: a guess, then a step or two.
    int64_t day = m.today - 1 - static_cast<int64_t>((start_of(m.today) - 1 - at) / 86400);
    while (at < start_of(day)) day--;
    while (at >= start_of(day + 1)) day++;
    return day;
}

void Reader::feed(const PlayLogEvent* events, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        if (!m_begun) {
            m_begun  = true;
            m_oldest = day_of(events[i].ts_user);
            if (m.cut) {
                klog::debug("journal", "the console dropped older entries: the first day it still has is left out");
                m.first = std::max(m.first, m_oldest + 1);
            }
        }
        m_run.push_back(events[i]);
        if (events[i].kind == PlayLogEv_Launch) fold_run();
    }
}

void Reader::fold_run()
{
    const auto opens = [this](const Account& a) {
        return std::any_of(m_run.begin(), m_run.end(), [&](const PlayLogEvent& e) {
            return e.kind == PlayLogEv_AccountOpen && e.uid[0] == a.uid[0] && e.uid[1] == a.uid[1];
        });
    };
    if (std::any_of(m_run.begin(), m_run.end(), [](const PlayLogEvent& e) { return e.kind == PlayLogEv_Focus; })) {
        add_days(m_run, "");
        for (const Account& a : m.accounts) {
            if (a.nickname.empty() || !opens(a)) continue;   // no nickname: it would pass for everyone
            std::vector<PlayLogEvent> theirs(m_run.size());
            theirs.resize(playlog_for_account(m_run.data(), m_run.size(), a.uid, theirs.data(), theirs.size()));
            add_days(theirs, a.nickname.substr(0, activity_log::MAX_ACCOUNT));
        }
    }
    m_run.clear();
}

void Reader::add_days(const std::vector<PlayLogEvent>& events, const std::string& account)
{
    // A stretch of play ends at an entry and lasts a day at most
    // (PLAYLOG_MAX_SESSION_S): it is on that entry's day and the one before
    // (two before, when a clock change made one of them 23 h long).
    std::set<int64_t, std::greater<>> days;
    for (const PlayLogEvent& e : events) {
        const int64_t day = day_of(e.ts_user);
        for (int64_t d = day; d >= day - 2; d--)
            if (d >= m.first && d < m.today) days.insert(d);
    }
    int64_t done = m.today;   // the days from here on are counted
    for (const int64_t last : days) {
        if (last >= done) continue;
        uint64_t starts[7];
        for (int k = 0; k < 7; k++) starts[k] = start_of(last - k);
        PlayLogTotal totals[GAMES_MAX];
        const size_t n = playlog_fold_days(events.data(), events.size(), start_of(last + 1), starts, totals, GAMES_MAX);
        for (size_t i = 0; i < n; i++)
            for (int k = 0; k < 7; k++)
                if (totals[i].day_s[k] && last - k >= m.first) m_seconds[{ last - k, totals[i].app_id, account }] += totals[i].day_s[k];
        done = last - 6;
    }
}

int64_t Reader::whole_from() const
{
    return m_all ? std::max(m.first, m_oldest) : m.first;
}

std::vector<activity_log::Row> Reader::finish(const std::function<std::string(uint64_t app_id)>& name_of)
{
    // What still has the focus is played until now.
    const PlayLogEvent now = { 0, PlayLogEv_Away, m.now, 0, { 0, 0 } };
    m_run.push_back(now);
    fold_run();

    std::vector<activity_log::Row> rows;
    rows.reserve(m_seconds.size());
    for (const auto& [key, seconds] : m_seconds) {
        const auto& [day, app_id, account] = key;
        activity_log::Row r;
        r.date     = date::format(date::civil_from_days(day));
        r.title_id = activity_archive::row_id(app_id);
        r.name    = name_of ? name_of(app_id).substr(0, activity_log::MAX_NAME) : std::string();
        r.account = account;
        r.seconds = std::min(seconds, activity_log::MAX_SECONDS);
        r.source  = activity_log::CONSOLE;
        rows.push_back(std::move(r));
    }
    klog::debug("journal", "log folded: {} rows, {} day starts asked", rows.size(), m_starts.size());
    return rows;
}

}   // namespace play_journal

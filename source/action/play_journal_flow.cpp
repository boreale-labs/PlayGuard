// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/play_journal_flow.hpp"

#include <aurore.hpp>
#include <chrono>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "action/play_data.hpp"
#include "action/title_names.hpp"
#include "core/play_journal.h"
#include "util/activity_archive.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"
#include "util/paths.hpp"
#include "util/play_journal.hpp"

namespace play_journal_flow
{

namespace
{
// How long one piece keeps Aurore's task thread from the other tasks.
constexpr std::chrono::milliseconds PIECE{ 30 };

struct Job
{
    u64     now   = 0;
    int64_t today = 0, first = 0;
    std::unique_ptr<play_journal::Reader> reader;
    int32_t from = 0, index = 0, end = 0;
    std::chrono::steady_clock::time_point started = std::chrono::steady_clock::now();
};

play_journal::Mark s_mark;
bool s_mark_read = false;
bool s_running   = false;
bool s_failed    = false;   // this run: tried again at the next start
bool s_again     = false;   // asked for while one runs

std::string mark_file()
{
    return paths::nand_dir() + "/play_journal.json";
}

play_journal::Mark& mark()
{
    if (!s_mark_read) {
        s_mark_read = true;
        std::string text;
        if (paths::read_file(mark_file(), text)) s_mark = play_journal::parse(text);
    }
    return s_mark;
}

// Off the UI thread. False when the note could not be written.
bool save(const std::string& text)
{
    std::string error;
    const bool ok = paths::ensure_dir(paths::nand_dir()) && paths::atomic_write(mark_file(), text, &error);
    if (!ok) klog::warn("journal", "note of the reading not saved: {}", error);
    return ok;
}

// From any thread: the reading is over.
void ended(bool ok)
{
    aurore::sync([ok]() {
        s_running = false;
        s_failed  = !ok;
        if (s_again) read_again();
    });
}

// Off the UI thread: the rows into the year files, then how far it went.
void keep(const std::shared_ptr<Job>& job, const std::vector<activity_log::Row>& rows)
{
    const activity_archive::Outcome out = activity_archive::record(paths::nand_dir() + "/activity", rows, activity_log::CONSOLE, true);
    klog::info("journal", "play log: {} day(s) of play added to the archive in {} file(s), of {} read", out.added, out.files, rows.size());
    if (out.refused) {
        klog::warn("journal", "archive not filled whole, tried again at the next start: {}", out.error);
        ended(false);
        aurore::sync([]() { play_data::reload_history(); });   // the years that were
        return;
    }
    aurore::sync([job, added = out.added]() {
        play_journal::Mark& m = mark();
        if (!s_again) {
            m.through = job->today - 1;
            if (const int64_t whole = job->reader->whole_from(); !job->first || whole > job->first) m.from = whole;
        }
        if (added) play_data::reload_history();
        if (m.newer || s_again) return ended(true);
        aurore::async([text = play_journal::text(m)]() {
            save(text);   // not saved: the next start reads the log again, and finds nothing to add
            ended(true);
        });
    });
}

// Back on the UI thread for the names (title_names), then off it to write.
void name_and_keep(const std::shared_ptr<Job>& job, std::vector<activity_log::Row> rows)
{
    std::map<std::string, std::string> names;
    if (const auto stats = play_data::latest(""))
        for (u32 i = 0; i < stats->count; i++) names[activity_archive::row_id(stats->games[i].app_id)] = play_data::known_name(stats->games[i]);
    for (activity_log::Row& r : rows) {
        auto it = names.find(r.title_id);
        if (it == names.end()) {   // no longer in the console's totals
            GameStat gone{};
            gone.app_id = number::parse<uint64_t>(r.title_id, 16).value_or(0);
            it = names.emplace(r.title_id, play_data::known_name(gone)).first;
        }
        r.name = it->second;
    }
    aurore::async([job, rows = std::move(rows)]() { keep(job, rows); });
}

// Off the UI thread: some entries more, then again behind the tasks waiting.
void piece(const std::shared_ptr<Job>& job)
{
    const auto until = std::chrono::steady_clock::now() + PIECE;
    PlayLogEvent events[PLAY_JOURNAL_CHUNK];
    while (job->index < job->end) {
        if (playstats_cancelled()) return;   // quitting: nothing noted, the next start does it
        size_t n = 0;
        const Result rc = play_journal_read(&job->index, job->end, events, &n);
        if (R_FAILED(rc)) {
            klog::warn("journal", "play log not read at {} of {} (0x{:08X}), tried again at the next start", job->index, job->end, (unsigned)rc);
            return ended(false);
        }
        job->reader->feed(events, n);
        if (std::chrono::steady_clock::now() >= until) {
            klog::verbose("journal", "play log: {} of {} entries read", job->index - job->from, job->end - job->from);
            aurore::async([job]() { piece(job); });
            return;
        }
    }
    auto rows = job->reader->finish({});
    klog::debug("journal", "play log: {} entries read in {} ms", job->end - job->from,
                std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - job->started).count());
    aurore::sync([job, rows = std::move(rows)]() mutable { name_and_keep(job, std::move(rows)); });
}

// Off the UI thread: what to read, and whose accounts.
void begin(const std::shared_ptr<Job>& job)
{
    play_journal::Reader::Setup setup;
    setup.now      = job->now;
    setup.today    = job->today;
    setup.first    = job->first;
    setup.start_of = [now = job->now, today = job->today](int64_t day) { return local_midnight(time_console_rule(), now, static_cast<int>(today - day)); };
    PlayAccount accounts[PLAYSTATS_MAX_ACCOUNTS];
    Result rc = 0;
    const size_t n = playstats_accounts(accounts, PLAYSTATS_MAX_ACCOUNTS, &rc);
    for (size_t i = 0; i < n; i++) setup.accounts.push_back({ { accounts[i].uid[0], accounts[i].uid[1] }, accounts[i].nickname });
    // From the day before: a game can be played across midnight.
    const u64 since = job->first ? setup.start_of(job->first - 1) : 0;
    if (R_SUCCEEDED(rc)) rc = play_journal_range(since, &job->index, &job->end, &setup.cut);
    if (R_FAILED(rc)) {
        klog::warn("journal", "play log or accounts not read (0x{:08X}), tried again at the next start", (unsigned)rc);
        return ended(false);
    }
    job->from = job->index;
    klog::info("journal", "reading the play log for the days the archive lacks: {} entries, {} account(s), {}", job->end - job->index, n,
               job->first ? "since the last reading" : "all of it");
    job->reader = std::make_unique<play_journal::Reader>(std::move(setup));
    piece(job);
}
}   // namespace

void after_read(const PlayStats& stats)
{
    if (s_running || s_failed || !activity_archive::recordable(stats)) return;
    const TimeRule* rule = time_console_rule();
    LocalTime t;
    if (!rule || !rule->to_local(rule->ctx, stats.now, &t)) return;
    const int64_t today = date::days_from_civil({ t.year, t.month, t.day });
    const auto first = play_journal::first_day(mark(), today);
    if (!first) return;
    s_running  = true;
    auto job   = std::make_shared<Job>();
    job->now   = stats.now;
    job->today = today;
    job->first = *first;
    aurore::async([job]() { begin(job); });
}

bool running() { return s_running; }

std::optional<play_journal::Days> covered(int64_t today)
{
    return s_running ? std::nullopt : play_journal::covered(mark(), today);
}

void read_again()
{
    s_again = s_running;
    if (s_running) return;
    play_journal::Mark& m = mark();
    m.through.reset();
    s_failed = false;
    // Noted first: closed before the end, the next start still does it.
    if (!m.newer) aurore::async([text = play_journal::text(m)]() { save(text); });
    if (const auto stats = play_data::latest("")) after_read(*stats);
}

}   // namespace play_journal_flow

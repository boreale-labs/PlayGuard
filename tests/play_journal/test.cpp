// Host tests for source/util/play_journal.cpp: the console's whole play log as
// days of the archive (the same figures as the week the Activity tab shows,
// whatever the pieces it is fed in), what is left out (today, a day the
// console began to drop), the archive filled without touching what it has,
// a reading cut short done again, a file that cannot be written, and the note
// of how far it went.
#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"

#include <algorithm>
#include <random>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

#include "util/activity_archive.hpp"
#include "util/date.hpp"
#include "util/paths.hpp"
#include "util/play_journal.hpp"

using activity_log::Row;
using play_journal::Reader;

namespace
{
constexpr uint64_t GAME = 0x0100AAAABBBBC000ULL, HOMEBREW = 0x050537E2542E2000ULL;
constexpr uint64_t H = 3600, DAY = 86400;
const play_journal::Account ANA = { { 11, 12 }, "Ana" }, LEO = { { 21, 22 }, "Leo" };

int64_t number(const char* date)
{
    int64_t n = 0;
    CHECK(date::day_number(date, &n));
    return n;
}
const int64_t TODAY = number("2026-12-22");

// A clock change on 2026-10-25: 25 h that day, as in Paris (days begin at
// 22:00 UTC the day before until then, at 23:00 after).
uint64_t start_of(int64_t day)
{
    return static_cast<uint64_t>(day) * DAY - (day <= number("2026-10-25") ? 2 : 1) * H;
}

Reader::Setup setup(int64_t first = 0, bool cut = false)
{
    Reader::Setup s;
    s.accounts = { ANA, LEO };
    s.today    = TODAY;
    s.now      = start_of(TODAY) + 18 * H;
    s.first    = first;
    s.cut      = cut;
    s.start_of = start_of;
    return s;
}

using Log = std::vector<PlayLogEvent>;

void put(Log& log, uint64_t app, uint8_t kind, uint64_t at, const play_journal::Account* who = nullptr)
{
    log.push_back({ app, kind, at, at - 1000000, { who ? who->uid[0] : 0, who ? who->uid[1] : 0 } });
}

// A game launched at `at`, played `seconds`, by `who` (nobody: a homebrew).
void play(Log& log, uint64_t app, uint64_t at, uint64_t seconds, const play_journal::Account* who)
{
    put(log, 0, PlayLogEv_Launch, at);
    if (who) put(log, 0, PlayLogEv_AccountOpen, at, who);
    put(log, app, PlayLogEv_Focus, at);
    put(log, app, PlayLogEv_Exit, at + seconds);
    if (who) put(log, 0, PlayLogEv_AccountClose, at + seconds, who);
}

std::vector<Row> read(const Log& log, Reader::Setup s = setup(), size_t piece = 256)
{
    Reader reader(std::move(s));
    for (size_t i = 0; i < log.size(); i += piece) reader.feed(log.data() + i, std::min(piece, log.size() - i));
    return reader.finish([](uint64_t id) { return std::string(id == GAME ? "Star Meadow" : ""); });
}

uint64_t seconds_of(const std::vector<Row>& rows, const std::string& date, uint64_t app, const std::string& account = "")
{
    uint64_t s = 0;
    for (const Row& r : rows)
        if (r.date == date && r.title_id == activity_archive::row_id(app) && r.account == account) s += r.seconds;
    return s;
}

void test_days()
{
    Log log;
    play(log, GAME, start_of(number("2023-03-05")) + 10 * H, 1800, &ANA);
    play(log, HOMEBREW, start_of(number("2025-12-31")) + 23 * H, 2 * H, nullptr);   // across the year
    play(log, GAME, start_of(number("2026-10-25")) + 24 * H, 2 * H, &LEO);           // the 25th hour, then the 26th
    play(log, GAME, start_of(TODAY - 1) + 23 * H, 2 * H, &ANA);                       // past last midnight
    play(log, GAME, start_of(TODAY) + 12 * H, H, &ANA);                               // today: not over
    const auto rows = read(log);
    CHECK(seconds_of(rows, "2023-03-05", GAME) == 1800 && seconds_of(rows, "2023-03-05", GAME, "Ana") == 1800);
    CHECK(seconds_of(rows, "2025-12-31", HOMEBREW) == H && seconds_of(rows, "2026-01-01", HOMEBREW) == H);
    CHECK(seconds_of(rows, "2026-10-25", GAME, "Leo") == H && seconds_of(rows, "2026-10-26", GAME, "Leo") == H);
    CHECK(seconds_of(rows, "2026-12-21", GAME, "Ana") == H);
    // A homebrew has everyone's rows alone: action/homebrews gives them.
    CHECK(std::none_of(rows.begin(), rows.end(), [](const Row& r) { return r.date == "2026-12-22"; }));
    CHECK(rows.size() == 2 + 2 + 4 + 2);
    for (const Row& r : rows) {
        CHECK(r.source == activity_log::CONSOLE);
        CHECK(r.name == (r.title_id == activity_archive::row_id(GAME) ? "Star Meadow" : ""));
    }
    // From a day on, as the weekly reading does.
    const auto later = read(log, setup(number("2026-10-26")));
    CHECK(later.size() == 4 && later.front().date == "2026-10-26");
    // Older entries gone: the first day may lack some.
    CHECK(read(log, setup(0, true)).size() == rows.size() - 2);
    // Nothing logged, dates that cannot be.
    CHECK(read({}).empty());
    Log odd;
    play(odd, GAME, 5 * H, H, &ANA);                         // 1970
    play(odd, GAME, start_of(TODAY + 400), H, &ANA);         // the clock was ahead
    CHECK(read(odd).empty());
    // Still played when read: up to last midnight here.
    Log open;
    put(open, 0, PlayLogEv_Launch, start_of(TODAY) - H);
    put(open, GAME, PlayLogEv_Focus, start_of(TODAY) - H);
    CHECK(seconds_of(read(open), "2026-12-21", GAME) == H);
}

// A made-up log of 60 days with sleeps, repeated and missing entries: each day
// has the figure of the Activity tab's own week that holds it.
void test_same_as_the_week()
{
    std::mt19937 rng(7);
    const auto r = [&](uint32_t n) { return rng() % n; };
    Log log;
    uint64_t at = start_of(TODAY - 60);
    while (at < start_of(TODAY)) {
        at += r(9 * H);
        const uint64_t app = GAME + (r(5) << 16);
        put(log, 0, PlayLogEv_Launch, at);
        if (r(4)) put(log, 0, PlayLogEv_AccountOpen, at + 5, r(2) ? &ANA : &LEO);
        for (uint32_t k = r(5) + 1; k; k--) {
            put(log, app, PlayLogEv_Focus, at += r(60));
            if (!r(8)) put(log, app, PlayLogEv_Focus, at += r(60));
            at += r(3 * H);
            if (r(3)) put(log, app, PlayLogEv_Unfocus, at);
            if (!r(3)) put(log, 0, PlayLogEv_Away, at += r(20));
        }
        if (r(5)) put(log, app, PlayLogEv_Exit, at += r(60));
        if (r(2)) put(log, 0, PlayLogEv_AccountClose, at, &ANA);
    }
    while (log.back().ts_user >= start_of(TODAY)) log.pop_back();
    put(log, 0, PlayLogEv_Away, start_of(TODAY));

    const auto rows = read(log);
    for (const size_t piece : { 1, 7, 1000 }) {
        const auto again = read(log, setup(), piece);
        CHECK(again.size() == rows.size());
        CHECK(std::equal(rows.begin(), rows.end(), again.begin(), [](const Row& a, const Row& b) {
            return a.date == b.date && a.title_id == b.title_id && a.account == b.account && a.seconds == b.seconds;
        }));
    }
    size_t compared = 0;
    for (const play_journal::Account& who : { play_journal::Account{}, ANA, LEO }) {
        Log theirs = log;
        if (!who.nickname.empty()) theirs.resize(playlog_for_account(log.data(), log.size(), who.uid, theirs.data(), theirs.size()));
        for (int week = 0; week < 8; week++) {
            const int64_t last = TODAY - 1 - week * 7;
            uint64_t starts[7];
            for (int k = 0; k < 7; k++) starts[k] = start_of(last - k);
            PlayLogTotal totals[32];
            const size_t n = playlog_fold_days(theirs.data(), theirs.size(), start_of(last + 1), starts, totals, 32);
            for (size_t i = 0; i < n; i++)
                for (int k = 0; k < 7; k++) {
                    const std::string day = date::format(date::civil_from_days(last - k));
                    CHECK(seconds_of(rows, day, totals[i].app_id, who.nickname) == totals[i].day_s[k]);
                    compared += totals[i].day_s[k] > 0;
                }
        }
    }
    CHECK(compared > 100);
}

void test_fill()
{
    TempDir tmp("play_journal");
    const std::string dir = tmp.path() + "/activity";
    Log log;
    play(log, GAME, start_of(number("2025-05-01")) + 10 * H, 1800, &ANA);
    play(log, GAME, start_of(number("2026-05-01")) + 10 * H, 1800, &ANA);
    play(log, GAME, start_of(number("2026-05-02")) + 10 * H, 1800, &ANA);
    const auto rows = read(log);
    CHECK(rows.size() == 6);

    // What the archive has stays: a fuller reading of its own, an import.
    Row own = rows[2], import = rows[4];
    CHECK(own.date == "2026-05-01" && import.date == "2026-05-02");
    own.seconds = 3000;
    import.seconds = 60;
    activity_archive::record(dir, { own });
    activity_archive::record(dir, { import }, "import:a.csv:2026-06-01");

    // 2025's file cannot be written (a full card): the other year is, and
    // nothing that was there is lost.
    CHECK(paths::ensure_dir(dir));
    const std::string blocker = activity_archive::file_for(dir, 2025) + ".part";
    CHECK(mkdir(blocker.c_str(), 0755) == 0);
    fs::write(blocker + "/x", "x");
    auto out = activity_archive::record(dir, rows, activity_log::CONSOLE, true);
    CHECK(out.refused == 1 && out.added == 2 && out.replaced == 0 && !out.error.empty());
    std::remove((blocker + "/x").c_str());
    rmdir(blocker.c_str());

    // Done again: only what lacked is added; once more, nothing is.
    out = activity_archive::record(dir, rows, activity_log::CONSOLE, true);
    CHECK(out.refused == 0 && out.added == 2 && out.replaced == 0 && out.files == 1);
    out = activity_archive::record(dir, rows, activity_log::CONSOLE, true);
    CHECK(out.added == 0 && out.replaced == 0 && out.files == 0);
    std::vector<Row> all;
    activity_archive::load_all(dir, &all);
    CHECK(all.size() == 6);
    CHECK(seconds_of(all, "2026-05-01", GAME) == 3000 && seconds_of(all, "2026-05-02", GAME) == 60);
    CHECK(seconds_of(all, "2026-05-01", GAME, "Ana") == 1800 && seconds_of(all, "2025-05-01", GAME) == 1800);
}

// From which day the archive then misses none.
void test_whole_from()
{
    const auto from = [](const Log& log, Reader::Setup s) {
        Reader reader(std::move(s));
        reader.feed(log.data(), log.size());
        reader.finish({});
        return reader.whole_from();
    };
    Log log;
    play(log, GAME, start_of(TODAY - 30) + 10 * H, 1800, &ANA);
    CHECK(from(log, setup()) == TODAY - 30);
    CHECK(from(log, setup(0, true)) == TODAY - 29);    // older entries dropped
    CHECK(from({}, setup()) == TODAY);                 // nothing played yet
    CHECK(from(log, setup(TODAY - 35)) == TODAY - 35);   // asked from there: nothing was played before
    CHECK(from(log, setup(TODAY - 35, true)) == TODAY - 29);
    CHECK(from({}, setup(TODAY - 35)) == TODAY - 35);
}

void test_mark()
{
    // Never read: all of it. Then a week's rest, then from the next day.
    play_journal::Mark mark = play_journal::parse("");
    CHECK(play_journal::first_day(mark, TODAY) == 0);
    mark.through = TODAY - 1;
    CHECK(play_journal::first_day(mark, TODAY) == 0);   // noted before `from` was kept
    CHECK(!play_journal::covered(mark, TODAY));
    mark.from = TODAY - 40;
    CHECK(!play_journal::first_day(mark, TODAY) && !play_journal::first_day(mark, TODAY + 6));
    CHECK(play_journal::first_day(mark, TODAY + 7) == TODAY);
    CHECK(play_journal::first_day(mark, TODAY - 1) == 0);   // the clock was ahead

    const std::string text = play_journal::text(mark);
    CHECK(text.find("\"schema\": 1") != std::string::npos && text.find("\"2026-12-21\"") != std::string::npos);
    CHECK(play_journal::parse(text).through == mark.through && play_journal::parse(text).from == mark.from);

    // What the archive misses nothing of: up to the day before, as long as
    // the console's own days reach back to the last reading.
    const auto days = play_journal::covered(mark, TODAY + 6);
    CHECK(days && days->from == TODAY - 40 && days->through == TODAY + 5);
    CHECK(!play_journal::covered(mark, TODAY + 7));   // a reading is due
    mark.from = TODAY;
    CHECK(!play_journal::covered(mark, TODAY) && play_journal::covered(mark, TODAY + 1));

    // No schema: 1. An unknown key is kept, a newer schema read as absent.
    mark = play_journal::parse(R"({"through":"2026-12-01","later":[1]})");
    CHECK(mark.through == number("2026-12-01") && !mark.newer);
    mark.through.reset();
    const std::string kept = play_journal::text(mark);
    CHECK(kept.find("\"later\"") != std::string::npos && kept.find("through") == std::string::npos);
    mark = play_journal::parse(R"({"schema":2,"through":"2026-12-01"})");
    CHECK(mark.newer && !mark.through);
    for (const char* bad : { "no json", "[]", R"({"through":"2026-02-31"})", R"({"through":5})" })
        CHECK(!play_journal::parse(bad).through);
}
}   // namespace

int main()
{
    test_days();
    test_same_as_the_week();
    test_fill();
    test_whole_from();
    test_mark();
    return CHECK_DONE("play_journal tests passed");
}

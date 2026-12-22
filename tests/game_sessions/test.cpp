// Host tests for source/util/game_sessions.cpp: one game's sessions from the
// console's play log (breaks, midnight, another account, an account chosen
// once the game runs, a homebrew given to an account, the clock changed
// between two sessions), what one account's sessions never say of the others,
// the same figures as util/playlog.h gives, whatever the pieces the log is
// fed in, and a full log that takes no more memory than its last sessions.
#include "check.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>

#include "util/game_sessions.hpp"

using game_sessions::Reader;
using game_sessions::Sessions;

namespace
{
constexpr uint64_t GAME = 0x0100AAAABBBBC000ULL, OTHER = 0x0100DDDDEEEE8000ULL;
constexpr uint64_t HOMEBREW = 0x050537E2542E2000ULL, HOMEBREW_BEFORE = 0x0505A1B2C3D4E000ULL;
constexpr uint64_t M = 60, H = 3600, DAY = 86400;
constexpr uint64_t MONDAY = 1797811200;   // 2026-12-21 00:00 UTC
constexpr uint64_t ANA[2] = { 11, 12 }, LEO[2] = { 21, 22 }, GONE[2] = { 31, 32 };
constexpr game_sessions::Who ANA_BIT = 1, LEO_BIT = 2;

using Log = std::vector<PlayLogEvent>;

void put(Log& log, uint64_t app, uint8_t kind, uint64_t at, const uint64_t* uid = nullptr)
{
    log.push_back({ app, kind, at, at - 1000000, { uid ? uid[0] : 0, uid ? uid[1] : 0 } });
}

void play(Log& log, uint64_t app, uint64_t at, uint64_t seconds, const uint64_t* uid)
{
    put(log, 0, PlayLogEv_Launch, at);
    if (uid) put(log, 0, PlayLogEv_AccountOpen, at, uid);
    put(log, app, PlayLogEv_Focus, at);
    put(log, app, PlayLogEv_Exit, at + seconds);
    if (uid) put(log, 0, PlayLogEv_AccountClose, at + seconds, uid);
}

Reader::Setup setup(int only = -1, uint64_t now = MONDAY + 2 * DAY)
{
    Reader::Setup s;
    s.titles   = { GAME };
    s.accounts = { { ANA[0], ANA[1] }, { LEO[0], LEO[1] } };
    s.only     = only;
    s.now      = now;
    s.weekday_of = [](uint64_t at) { return static_cast<int>((at / DAY + 4) % 7); };
    return s;
}

Sessions read(const Log& log, Reader::Setup s = setup(), size_t piece = 256)
{
    Reader reader(std::move(s));
    for (size_t i = 0; i < log.size(); i += piece) reader.feed(log.data() + i, std::min(piece, log.size() - i));
    return reader.finish();
}

void test_sessions()
{
    Log log;
    play(log, OTHER, MONDAY - 3 * DAY, H, &ANA[0]);
    play(log, GAME, MONDAY - DAY + 10 * H, 30 * M, ANA);
    play(log, GAME, MONDAY - DAY + 10 * H + 34 * M, 20 * M, ANA);    // 4 minutes later: the same
    play(log, GAME, MONDAY - DAY + 11 * H, 10 * M, ANA);              // 6 minutes later: another
    play(log, GAME, MONDAY - DAY + 11 * H + 11 * M, 5 * M, LEO);      // a minute later, by someone else
    play(log, GAME, MONDAY + 23 * H, 3 * H, LEO);                      // past midnight: Monday's
    const Sessions s = read(log);
    CHECK(s.count == 4 && s.latest.size() == 4);
    CHECK(s.since == MONDAY - 3 * DAY);
    CHECK(s.latest[0].from == MONDAY + 23 * H && s.latest[0].to == MONDAY + 26 * H && s.latest[0].who == LEO_BIT);
    CHECK(s.latest[1].seconds == 5 * M && s.latest[1].who == LEO_BIT);
    CHECK(s.latest[2].seconds == 10 * M && s.latest[2].who == ANA_BIT);
    CHECK(s.latest[3].seconds == 54 * M && s.latest[3].to == MONDAY - DAY + 10 * H + 54 * M);
    CHECK(s.longest.seconds == 3 * H && s.longest.from == s.latest[0].from);
    CHECK(s.seconds == 54 * M + 10 * M + 5 * M + 3 * H);
    CHECK(s.weekday_s[0] == 69 * M && s.weekday_s[1] == 3 * H && s.weekday_s[2] == 0);

    // One account's: its own, and nothing of who else played.
    const Sessions leo = read(log, setup(1));
    CHECK(leo.count == 2 && leo.seconds == 3 * H + 5 * M);
    for (const auto& one : leo.latest) CHECK(one.who == 0);
    CHECK(read(log, setup(0)).count == 2);
    // None, and an empty log.
    CHECK(read({}).count == 0 && read({}).since == 0);
    Log other;
    play(other, OTHER, MONDAY, H, ANA);
    CHECK(read(other).count == 0 && read(other).longest.seconds == 0);
}

void test_accounts()
{
    // Chosen once the game runs, then the HOME menu for two minutes.
    Log log;
    put(log, 0, PlayLogEv_Launch, MONDAY);
    put(log, GAME, PlayLogEv_Focus, MONDAY);
    put(log, GAME, PlayLogEv_Unfocus, MONDAY + 20);
    put(log, GAME, PlayLogEv_Focus, MONDAY + 30);
    put(log, 0, PlayLogEv_AccountOpen, MONDAY + 40, ANA);
    put(log, GAME, PlayLogEv_Unfocus, MONDAY + 10 * M);
    put(log, GAME, PlayLogEv_Focus, MONDAY + 12 * M);
    put(log, 0, PlayLogEv_AccountOpen, MONDAY + 13 * M, LEO);   // two players
    put(log, GAME, PlayLogEv_Exit, MONDAY + 20 * M);
    const Sessions all = read(log);
    CHECK(all.count == 2);   // Ana alone, then with Leo
    CHECK(all.latest[1].who == ANA_BIT && all.latest[1].seconds == 10 * M);
    CHECK(all.latest[0].who == (ANA_BIT | LEO_BIT) && all.latest[0].seconds == 8 * M);
    const Sessions ana = read(log, setup(0));
    CHECK(ana.count == 1 && ana.seconds == 20 * M - 40 && ana.latest[0].from == MONDAY + 40);
    CHECK(read(log, setup(1)).seconds == 7 * M);

    // An account the console has no more; none at all.
    Log gone;
    play(gone, GAME, MONDAY, H, GONE);
    play(gone, GAME, MONDAY + 5 * H, H, nullptr);
    const Sessions g = read(gone);
    CHECK(g.count == 2 && g.latest[1].who == game_sessions::UNKNOWN && g.latest[0].who == 0);
    CHECK(read(gone, setup(0)).count == 0);
}

void test_homebrew()
{
    // Two forwarders of one homebrew, no account in either.
    Log log;
    play(log, HOMEBREW_BEFORE, MONDAY - 9 * DAY, H, nullptr);
    play(log, HOMEBREW, MONDAY, 2 * H, nullptr);
    auto s = setup(1);
    s.titles = { HOMEBREW, HOMEBREW_BEFORE };
    CHECK(read(log, s).count == 0);   // Leo's own: not until it is given to him
    s.given = true;
    const Sessions given = read(log, s);
    CHECK(given.count == 2 && given.seconds == 3 * H && given.latest[0].from == MONDAY);
}

void test_clocks()
{
    // The console's clock put back a day between two sessions an hour apart,
    // then forward so that they look a minute apart.
    Log log;
    put(log, GAME, PlayLogEv_Focus, MONDAY);
    put(log, GAME, PlayLogEv_Unfocus, MONDAY + H);
    log.push_back({ GAME, PlayLogEv_Focus, MONDAY - DAY, MONDAY + 2 * H - 1000000, { 0, 0 } });
    log.push_back({ GAME, PlayLogEv_Exit, MONDAY - DAY + H, MONDAY + 3 * H - 1000000, { 0, 0 } });
    log.push_back({ GAME, PlayLogEv_Focus, MONDAY - DAY + H + M, MONDAY + 9 * H - 1000000, { 0, 0 } });
    log.push_back({ GAME, PlayLogEv_Exit, MONDAY - DAY + 2 * H + M, MONDAY + 10 * H - 1000000, { 0, 0 } });
    const Sessions s = read(log);
    CHECK(s.count == 3 && s.seconds == 3 * H);
    // Set two hours forward during a break of a minute: one session.
    Log jump;
    put(jump, GAME, PlayLogEv_Focus, MONDAY);
    put(jump, GAME, PlayLogEv_Unfocus, MONDAY + H);
    jump.push_back({ GAME, PlayLogEv_Focus, MONDAY + 3 * H + M, MONDAY + H + M - 1000000, { 0, 0 } });
    jump.push_back({ GAME, PlayLogEv_Exit, MONDAY + 4 * H + M, MONDAY + 2 * H + M - 1000000, { 0, 0 } });
    CHECK(read(jump).count == 1 && read(jump).seconds == 2 * H + M);
    // More than a day in one stretch is a broken log; a clock never set says
    // nothing of how far back the log goes.
    Log odd;
    odd.push_back({ OTHER, PlayLogEv_Focus, 5 * H, 0, { 0, 0 } });
    odd.push_back({ GAME, PlayLogEv_Focus, MONDAY - 3 * DAY, 0, { 0, 0 } });
    odd.push_back({ GAME, PlayLogEv_Exit, MONDAY - DAY, 0, { 0, 0 } });
    CHECK(read(odd).count == 0 && read(odd).since == MONDAY - 3 * DAY);
    // Still played when read.
    Log open;
    put(open, GAME, PlayLogEv_Focus, MONDAY);
    CHECK(read(open, setup(-1, MONDAY + H)).seconds == H);
}

// A made-up log with sleeps, repeated and missing entries, of `days` days.
Log made_up(uint32_t days, unsigned seed)
{
    std::mt19937 rng(seed);
    const auto r = [&](uint32_t n) { return rng() % n; };
    Log log;
    uint64_t at = MONDAY - days * DAY + 60;
    while (at < MONDAY) {
        at += r(5 * H);
        const uint64_t app = r(3) ? GAME : OTHER;
        put(log, 0, PlayLogEv_Launch, at);
        if (r(4)) put(log, 0, PlayLogEv_AccountOpen, at + 5, r(2) ? ANA : LEO);
        for (uint32_t k = r(5) + 1; k; k--) {
            put(log, app, PlayLogEv_Focus, at += 5 + r(8 * M));
            if (!r(8)) put(log, app, PlayLogEv_Focus, at += r(60));
            at += r(2 * H);
            if (r(3)) put(log, app, PlayLogEv_Unfocus, at);
            if (!r(3)) put(log, 0, PlayLogEv_Away, at += r(20));
        }
        if (r(5)) put(log, app, PlayLogEv_Exit, at += r(60));
        if (r(2)) put(log, 0, PlayLogEv_AccountClose, at, ANA);
    }
    while (!log.empty() && log.back().ts_user >= MONDAY) log.pop_back();
    put(log, 0, PlayLogEv_Away, MONDAY);
    return log;
}

// One account's sessions are those playlog.h counts in the Activity tab's
// week, when the log is the game's alone.
void test_same_as_playlog()
{
    size_t compared = 0;
    for (unsigned seed = 1; seed <= 200; seed++) {
        const Log log = made_up(6, seed);
        for (int who = 0; who < 2; who++) {
            Log theirs(log.size());
            theirs.resize(playlog_for_account(log.data(), log.size(), who ? LEO : ANA, theirs.data(), theirs.size()));
            for (PlayLogEvent& e : theirs)
                if (e.kind == PlayLogEv_Focus && e.app_id != GAME) e = { 0, PlayLogEv_Away, e.ts_user, e.ts_steady, { 0, 0 } };
            uint64_t starts[7];
            for (int k = 0; k < 7; k++) starts[k] = MONDAY - static_cast<uint64_t>(k) * DAY;
            PlayLogHours hours;
            playlog_fold_hours(theirs.data(), theirs.size(), MONDAY + 1, starts, &hours);
            for (const size_t piece : { 1, 7, 1000 }) {
                const Sessions s = read(log, setup(who, MONDAY + 1), piece);
                CHECK(s.count == hours.sessions && s.seconds == hours.session_s && s.longest.seconds == hours.longest_s);
                compared += s.count;
            }
        }
    }
    CHECK(compared > 1000);
}

// A full log: only the newest sessions are kept. Its time is printed, not
// checked (a machine's own).
void test_full_log()
{
    Log log = made_up(4000, 3);
    const auto started = std::chrono::steady_clock::now();
    const Sessions s = read(log);
    const auto took = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - started).count();
    CHECK(s.latest.size() == game_sessions::SHOWN && s.count > 5000);
    CHECK(std::is_sorted(s.latest.begin(), s.latest.end(), [](const auto& a, const auto& b) { return a.from > b.from; }));
    uint64_t days = 0;
    for (const uint64_t d : s.weekday_s) days += d;
    CHECK(days == s.seconds);
    std::printf("full log: %zu entries, %zu sessions, %lld us, %zu bytes kept\n", log.size(), s.count, (long long)took,
                sizeof(Reader) + s.latest.size() * sizeof(game_sessions::Session));
}
}   // namespace

int main()
{
    test_sessions();
    test_accounts();
    test_homebrew();
    test_clocks();
    test_same_as_playlog();
    test_full_log();
    return CHECK_DONE("game_sessions tests passed");
}

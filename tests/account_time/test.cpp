// Host tests for util/account_time.hpp: each account's play time as Remote
// access publishes it. PlayGuard's figures against the agent's, from the same
// play log and the same homebrew_owners.json: whoever publishes, Home
// Assistant must see the same time.
#include "check.h"

#include <cstring>
#include <string>
#include <vector>

#include "sync/sync_owners.h"
#include "util/account_time.hpp"
#include "util/play_owners.hpp"

enum : uint64_t { GAME = 0x0100A1B2C3D40000ULL, BREW = 0x050537E2542E2000ULL, ASKS = 0x0505A1B2C3D4E000ULL, NOBODYS = 0x052EB87E6426D000ULL };
static constexpr uint64_t H = 3600, DAY = 86400, TODAY = 100 * DAY, NOW = TODAY + 18 * H;
static const std::string LEA = "00112233445566778899AABBCCDDEEFF", TOM = "11111111111111112222222222222222";

static std::vector<PlayLogEvent> s_log;
static bool s_fails;

static uint64_t half(const std::string& uid, int k) { return std::stoull(uid.substr((size_t)k * 16, 16), nullptr, 16); }

// One launch of `app` from `at` for `len` seconds, `who` picked at its start ("": no account opened).
static void play(uint64_t app, uint64_t at, uint64_t len, const std::string& who = "")
{
    s_log.push_back({ 0, PlayLogEv_Launch, at, at, { 0, 0 } });
    s_log.push_back({ app, PlayLogEv_Focus, at, at, { 0, 0 } });
    if (!who.empty()) s_log.push_back({ 0, PlayLogEv_AccountOpen, at, at, { half(who, 0), half(who, 1) } });
    s_log.push_back({ app, PlayLogEv_Exit, at + len, at + len, { 0, 0 } });
    if (!who.empty()) s_log.push_back({ 0, PlayLogEv_AccountClose, at + len, at + len, { half(who, 0), half(who, 1) } });
}

// The console's log, folded as core/playstats.c does for both of them.
size_t playstats_days(PlayLogTotal* out, size_t max, u64* now, u8 day_wday[7], u64* playing, u64* since, u64* waiting,
                      const PlayLogOwners* owners, PlayLogAccountDays* accounts, size_t max_accounts, size_t* n_accounts, Result* rc)
{
    *now = NOW;
    *playing = *since = 0;
    if (waiting) *waiting = 0;
    std::memset(day_wday, 0, 7);
    *n_accounts = SIZE_MAX;
    *rc = s_fails ? 0x1A0C : 0;
    if (s_fails) return 0;
    uint64_t starts[7];
    for (uint64_t k = 0; k < 7; k++) starts[k] = TODAY - k * DAY;
    std::vector<PlayLogEvent> scratch(s_log.size() + 1);
    std::vector<PlayLogTotal> totals(16);
    const size_t opened = playlog_account_days(s_log.data(), s_log.size(), NOW, starts, scratch.data(), totals.data(), 16, accounts, max_accounts);
    *n_accounts = playlog_owner_days(s_log.data(), s_log.size(), NOW, starts, owners, scratch.data(), totals.data(), 16, accounts, opened, max_accounts);
    return playlog_fold_days(s_log.data(), s_log.size(), NOW, starts, out, max);
}

// What the agent makes of the file PlayGuard wrote (agent/source/main.c, read_activity).
static account_time::Rows agent(const std::string& file)
{
    PlayLogOwners owners;
    std::vector<BlJTok> tokens(1024);
    CHECK(sync_owners_parse(&owners, file.data(), file.size(), tokens.data(), 1024) == SyncOwners_Read);
    account_time::Rows rows(PLAYSTATS_MAX_ACCOUNTS);
    PlayLogTotal totals[PLAYSTATS_MAX];
    u64 now, playing, since;
    u8 wday[7];
    size_t n = 0;
    Result rc = 0;
    playstats_days(totals, PLAYSTATS_MAX, &now, wday, &playing, &since, nullptr, &owners, rows.data(), rows.size(), &n, &rc);
    rows.resize(n);
    return rows;
}

static bool same(const account_time::Rows& a, const account_time::Rows& b)
{
    return a.size() == b.size() && (a.empty() || !std::memcmp(a.data(), b.data(), a.size() * sizeof(a[0])));
}

static uint32_t of(const account_time::Rows& rows, const std::string& uid, int k)
{
    for (const PlayLogAccountDays& a : rows)
        if (a.uid[0] == half(uid, 0) && a.uid[1] == half(uid, 1)) return a.day_s[k];
    return 0;
}

static void sample_week()
{
    s_log.clear();
    play(BREW, TODAY - 3 * DAY + 9 * H, 1200);
    play(GAME, TODAY - DAY + 9 * H, 1800, LEA);
    play(BREW, TODAY - H, 2 * H);                  // over midnight
    play(GAME, TODAY + 8 * H, 900, TOM);
    play(ASKS, TODAY + 10 * H, 600, TOM);          // "Choose a user at launch"
    play(NOBODYS, TODAY + 11 * H, 700);
    play(ASKS, TODAY + 12 * H, 300);               // the same one, the setting off again
}

static void test_same_as_agent()
{
    sample_week();
    play_owners::Owners o;
    CHECK(play_owners::set(o, BREW, LEA) && play_owners::set(o, ASKS, LEA));
    CHECK(play_owners::note_since(o, "2026-10-08"));   // a key the agent does not know
    const std::string file = play_owners::text(o);
    const account_time::Days d = account_time::read(file);
    CHECK(d.known && same(d.shared, agent(file)));
    CHECK(of(d.shared, LEA, 0) == H + 300 && of(d.shared, LEA, 1) == 1800 + H && of(d.shared, LEA, 3) == 1200);
    // The launch in which Tom was picked stays his, and is nobody else's.
    CHECK(of(d.shared, TOM, 0) == 900 + 600);
    // The console's figures alone.
    CHECK(of(d.own, LEA, 0) == 0 && of(d.own, LEA, 1) == 1800 && of(d.own, TOM, 0) == 900 + 600);

    // Given to someone else, then to nobody.
    CHECK(play_owners::set(o, BREW, TOM));
    CHECK(same(account_time::read(play_owners::text(o)).shared, agent(play_owners::text(o))));
    CHECK(play_owners::set(o, BREW, "") && play_owners::set(o, ASKS, ""));
    const account_time::Days none = account_time::read(play_owners::text(o));
    CHECK(same(none.shared, none.own) && same(none.shared, agent(play_owners::text(o))));
}

static void test_not_read()
{
    sample_week();
    // A text the agent would not read counts nobody; so does none.
    for (const std::string& text : { std::string(), std::string("not json"),
                                     "{\"schema\":2,\"titles\":{\"050537E2542E2000\":{\"account\":\"" + LEA + "\"}}}",
                                     "{\"titles\":{\"050537E2542E2000\":{\"account\":\"" + LEA + "\"}}}" + std::string(0x4000, ' ') }) {
        const account_time::Days d = account_time::read(text);
        CHECK(d.known && same(d.shared, d.own));
    }
    s_fails = true;
    CHECK(!account_time::read("").known);
    s_fails = false;
}

static void test_finished_days()
{
    account_time::Days d;
    d.own.push_back({ { 1, 1 }, { 10, 20, 30, 40, 50, 60, 70 } });
    d.shared.push_back({ { 1, 1 }, { 11, 21, 31, 41, 51, 61, 71 } });
    CHECK(&account_time::finished(d, "2026-10-07", "2026-10-08") == &d.own);
    CHECK(&account_time::finished(d, "2026-10-08", "2026-10-08") == &d.shared);
    CHECK(&account_time::finished(d, "2027-01-01", "2026-10-08") == &d.shared);
    CHECK(&account_time::finished(d, "2026-10-08", "") == &d.own);

    account_time::shift(d, 0);
    CHECK(d.own[0].day_s[0] == 10);
    account_time::shift(d, 2);
    CHECK(d.own[0].day_s[0] == 0 && d.own[0].day_s[1] == 0 && d.own[0].day_s[2] == 10 && d.own[0].day_s[6] == 50);
    CHECK(d.shared[0].day_s[2] == 11);
    account_time::shift(d, 9);
    CHECK(d.own[0].day_s[6] == 0 && d.shared[0].day_s[6] == 0);
}

int main()
{
    test_same_as_agent();
    test_not_read();
    test_finished_days();
    return CHECK_DONE("account_time tests passed");
}

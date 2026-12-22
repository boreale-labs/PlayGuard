// Host tests for source/core/owned_log.c: the play log as one user account
// played it, with the homebrews given to it.
#include "check.h"
#include <stdlib.h>

#include "owned_log.h"

enum { GAME = 1, HOMEBREW = 2, OTHER = 3 };
enum { H = 3600, DAY = 86400 };

static const u64 ANA[2] = { 11, 12 }, LEO[2] = { 21, 22 };
static const u64 NOW = 100 * (u64)DAY + 18 * H;

static PlayLogEvent ev(u64 app, uint8_t kind, u64 at, const u64 uid[2])
{
    PlayLogEvent e = { app, kind, at, at + 5000, { uid ? uid[0] : 0, uid ? uid[1] : 0 } };
    return e;
}

static void starts(u64 out[14])
{
    for (int k = 0; k < 14; k++) out[k] = (u64)(100 - k) * DAY;
}

// A game played by Ana, then a homebrew, then the game played by Leo; a
// homebrew nobody owns; the homebrew again nine days ago.
static size_t sample(PlayLogEvent *e)
{
    size_t n = 0;
    const u64 old = 91 * (u64)DAY, today = 100 * (u64)DAY;
    e[n++] = ev(HOMEBREW, PlayLogEv_Launch, old + 9 * H, NULL);
    e[n++] = ev(HOMEBREW, PlayLogEv_Focus, old + 9 * H, NULL);
    e[n++] = ev(HOMEBREW, PlayLogEv_Exit, old + 9 * H + 600, NULL);
    e[n++] = ev(GAME, PlayLogEv_Launch, today + 8 * H, NULL);
    e[n++] = ev(0, PlayLogEv_AccountOpen, today + 8 * H, ANA);
    e[n++] = ev(GAME, PlayLogEv_Focus, today + 8 * H, NULL);
    e[n++] = ev(GAME, PlayLogEv_Exit, today + 8 * H + 1800, NULL);
    e[n++] = ev(HOMEBREW, PlayLogEv_Launch, today + 10 * H, NULL);
    e[n++] = ev(HOMEBREW, PlayLogEv_Focus, today + 10 * H, NULL);
    e[n++] = ev(HOMEBREW, PlayLogEv_Unfocus, today + 10 * H + 900, NULL);
    // Back from the HOME menu: focused again, with no new launch.
    e[n++] = ev(HOMEBREW, PlayLogEv_Focus, today + 10 * H + 1000, NULL);
    e[n++] = ev(HOMEBREW, PlayLogEv_Exit, today + 10 * H + 1300, NULL);
    e[n++] = ev(OTHER, PlayLogEv_Launch, today + 12 * H, NULL);
    e[n++] = ev(OTHER, PlayLogEv_Focus, today + 12 * H, NULL);
    e[n++] = ev(OTHER, PlayLogEv_Exit, today + 12 * H + 1200, NULL);
    e[n++] = ev(GAME, PlayLogEv_Launch, today + 14 * H, NULL);
    e[n++] = ev(0, PlayLogEv_AccountOpen, today + 14 * H, LEO);
    e[n++] = ev(GAME, PlayLogEv_Focus, today + 14 * H, NULL);
    e[n++] = ev(GAME, PlayLogEv_Exit, today + 14 * H + 2400, NULL);
    return n;
}

static u32 day_total(const PlayLogHours *h, int day)
{
    u32 s = 0;
    for (int k = 0; k < 24; k++) s += h->hour_s[day][k];
    return s;
}

static void test_fold(void)
{
    PlayLogEvent e[32];
    const size_t n = sample(e);
    u64 day[14];
    starts(day);
    const u64 ids[] = { HOMEBREW };
    OwnedLog log;

    // Ana with the homebrew: her game and it, its hours where they were.
    CHECK(owned_log_fold(e, n, NOW, day, ANA, ids, 1, &log));
    CHECK(day_total(&log.hours, 0) == 1800 + 900 + 300);
    CHECK(log.hours.hour_s[0][8] == 1800 && log.hours.hour_s[0][10] == 1200);
    CHECK(log.hours.hour_s[0][12] == 0 && log.hours.hour_s[0][14] == 0);   // not the other homebrew, nor Leo's game
    CHECK(log.hours.sessions == 2);
    CHECK(log.prev_week_s == 600);

    // Leo with it: his game, not Ana's.
    CHECK(owned_log_fold(e, n, NOW, day, LEO, ids, 1, &log));
    CHECK(day_total(&log.hours, 0) == 2400 + 1200 && log.hours.hour_s[0][8] == 0);

    // Nothing given: the account's own play alone.
    CHECK(owned_log_fold(e, n, NOW, day, ANA, NULL, 0, &log));
    CHECK(day_total(&log.hours, 0) == 1800 && log.prev_week_s == 0);

    // An empty log.
    CHECK(owned_log_fold(NULL, 0, NOW, day, ANA, ids, 1, &log));
    CHECK(log.hours.sessions == 0 && log.prev_week_s == 0);
}

static void test_events(void)
{
    PlayLogEvent e[32];
    const size_t n = sample(e);
    const u64 ids[] = { HOMEBREW, OTHER };
    PlayLogEvent *out = NULL;
    size_t count = 0;
    CHECK(owned_log_events(e, n, ANA, ids, 2, &out, &count));
    bool other = false;
    for (size_t i = 0; i < count; i++) other |= out[i].app_id == OTHER && out[i].kind == PlayLogEv_Focus;
    CHECK(other);
    free(out);
    CHECK(owned_log_events(e, 0, ANA, ids, 2, &out, &count));
    CHECK(!out && count == 0);
}

int main(void)
{
    test_fold();
    test_events();
    return CHECK_DONE("owned_log tests passed");
}

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "owned_log.h"

#include <stdlib.h>
#include <string.h>

static bool owned(const u64 *ids, size_t n, u64 id)
{
    for (size_t i = 0; i < n; i++)
        if (ids[i] == id) return true;
    return false;
}

bool owned_log_events(const PlayLogEvent *events, size_t n, const u64 uid[2], const u64 *ids, size_t n_ids,
                      PlayLogEvent **out, size_t *count)
{
    *out   = NULL;
    *count = 0;
    size_t opened = 0;
    for (size_t i = 0; i < n; i++)
        if (events[i].kind == PlayLogEv_Focus && owned(ids, n_ids, events[i].app_id)) opened++;
    if (n == 0) return true;
    PlayLogEvent *all = (PlayLogEvent *)malloc((n + opened) * sizeof(*all));
    if (!all) return false;
    // The next launch closes the account again (PlayLogEv_Launch), so another
    // title never inherits it.
    size_t w = 0;
    for (size_t i = 0; i < n; i++) {
        if (events[i].kind == PlayLogEv_Focus && owned(ids, n_ids, events[i].app_id)) {
            PlayLogEvent open = events[i];
            open.app_id = 0;
            open.kind   = PlayLogEv_AccountOpen;
            open.uid[0] = uid[0];
            open.uid[1] = uid[1];
            all[w++] = open;
        }
        all[w++] = events[i];
    }
    *count = playlog_for_account(all, w, uid, all, w);   // in place
    *out   = all;
    return true;
}

bool owned_log_fold(const PlayLogEvent *events, size_t n, u64 now, const u64 day_starts[14], const u64 uid[2],
                    const u64 *ids, size_t n_ids, OwnedLog *out)
{
    memset(out, 0, sizeof(*out));
    PlayLogEvent *mine = NULL;
    size_t count = 0;
    if (!owned_log_events(events, n, uid, ids, n_ids, &mine, &count)) return false;
    PlayLogTotal *totals = (PlayLogTotal *)malloc(PLAYSTATS_MAX * sizeof(*totals));
    if (!totals) {
        free(mine);
        return false;
    }
    const size_t games = playlog_fold_days(mine, count, day_starts[6], day_starts + 7, totals, PLAYSTATS_MAX);
    for (size_t i = 0; i < games; i++) out->prev_week_s += totals[i].week_s;
    playlog_fold_hours(mine, count, now, day_starts, &out->hours);
    free(totals);
    free(mine);
    return true;
}

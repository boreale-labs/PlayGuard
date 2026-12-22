// The console's side of owned_log.h: the last two weeks of the play log
// (pdm:qry), read as playstats.c reads it.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "owned_log.h"

#include <stdlib.h>

#include "core/calendar.h"
#include "core/playstats_logic.h"
#include "core/time_ops.h"

#define DAYS  14
#define DAY_S 86400u

static Result query_events(s32 index, PdmPlayEvent *events, s32 count, s32 *got)
{
    if (playstats_cancelled()) return MAKERESULT(Module_Libnx, LibnxError_ShouldNotHappen);
    return pdmqryQueryPlayEvent(index, events, count, got);
}

Result owned_log_read(const PlayAccount *account, const u64 *ids, size_t n_ids, OwnedLog *out)
{
    u64 now = 0;
    if (!time_local_now(&now, NULL) || !now) return MAKERESULT(Module_Libnx, LibnxError_NotFound);
    const TimeRule *rule = time_console_rule();
    u64 day_starts[DAYS];
    for (int k = 0; k < DAYS; k++) day_starts[k] = local_midnight(rule, now, k);

    Result rc = pdmqryInitialize();
    if (R_FAILED(rc)) return rc;
    s32 total = 0, start = 0, end = 0;
    PlayLogEvent *events = NULL;
    size_t count = 0;
    bool capped = false;
    rc = pdmqryGetAvailablePlayEventRange(&total, &start, &end);
    // A day more: a session can start before the window and end inside it.
    const u64 since = day_starts[DAYS - 1] >= DAY_S ? day_starts[DAYS - 1] - DAY_S : 0;
    if (R_SUCCEEDED(rc)) rc = playstats_collect_events(query_events, start, total, since, PLAYSTATS_EVENTS_MAX, &events, &count, &capped);
    pdmqryExit();
    if (R_SUCCEEDED(rc) && !owned_log_fold(events, count, now, day_starts, account->uid, ids, n_ids, out))
        rc = MAKERESULT(Module_Libnx, LibnxError_OutOfMemory);
    free(events);
    return rc;
}

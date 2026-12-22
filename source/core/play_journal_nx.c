// The console's side of play_journal.h (pdm:qry), read as playstats.c does.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "play_journal.h"

#include <stdlib.h>

#include "core/playstats_logic.h"

#define RC_CANCELLED MAKERESULT(Module_Libnx, LibnxError_ShouldNotHappen)

static Result query_events(s32 index, PdmPlayEvent *events, s32 count, s32 *got)
{
    if (playstats_cancelled()) return RC_CANCELLED;
    return pdmqryQueryPlayEvent(index, events, count, got);
}

Result play_journal_range(u64 since, int32_t *index, int32_t *end, bool *cut)
{
    *index = *end = 0;
    *cut = false;
    Result rc = pdmqryInitialize();
    if (R_FAILED(rc)) return rc;
    s32 total = 0, start = 0, last = 0;
    rc = pdmqryGetAvailablePlayEventRange(&total, &start, &last);
    if (R_SUCCEEDED(rc) && total > 0) {
        *index = start;
        *end   = start + total;
        if (since) {
            PdmPlayEvent *chunk = (PdmPlayEvent *)malloc(sizeof(PdmPlayEvent) * PLAYSTATS_EVENT_CHUNK);
            if (chunk) *index = playstats_first_recent_index(query_events, start, total, since, chunk);
            free(chunk);   // no memory: everything is read, the older days are left out later
        }
        *cut = start > 0 && *index == start;
    }
    pdmqryExit();
    return rc;
}

Result play_journal_read(int32_t *index, int32_t end, PlayLogEvent out[PLAY_JOURNAL_CHUNK], size_t *n)
{
    *n = 0;
    if (*index >= end) return 0;
    PdmPlayEvent *chunk = (PdmPlayEvent *)malloc(sizeof(PdmPlayEvent) * PLAY_JOURNAL_CHUNK);
    if (!chunk) return MAKERESULT(Module_Libnx, LibnxError_OutOfMemory);
    Result rc = pdmqryInitialize();
    if (R_SUCCEEDED(rc)) {
        const s32 left = end - *index;
        s32 got = 0;
        rc = query_events(*index, chunk, left < PLAY_JOURNAL_CHUNK ? left : PLAY_JOURNAL_CHUNK, &got);
        pdmqryExit();
        // Fewer than announced: not taken for the end, days would be missing.
        if (R_SUCCEEDED(rc) && got <= 0) rc = MAKERESULT(Module_Libnx, LibnxError_NotFound);
        for (s32 i = 0; R_SUCCEEDED(rc) && i < got; i++)
            if (playstats_convert(&chunk[i], &out[*n])) (*n)++;
        if (R_SUCCEEDED(rc)) *index += got;
    }
    free(chunk);
    return rc;
}

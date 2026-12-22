// play_journal — the console's whole play log, read a piece at a time, for
// util/play_journal to make days of. Read-only: pdm:qry has no command that
// writes. play_journal_nx.c asks the console; the desktop build's
// sim_playstats.c makes a log up.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once
#include "core/nx_types.h"
#include "util/playlog.h"

#ifdef __cplusplus
extern "C" {
#endif

// Entries read by one play_journal_read() at most.
#define PLAY_JOURNAL_CHUNK 256

// The entries to read, [*index, *end), for the play since `since` (user
// clock; 0: everything). *cut: the console has dropped entries older than
// *index, so the day it starts on may lack some.
Result play_journal_range(u64 since, int32_t *index, int32_t *end, bool *cut);

// Reads from *index on, up to `end` and to PLAY_JOURNAL_CHUNK entries, and
// moves *index past them. The *n that matter are written to `out`, oldest
// first. Fails when nothing could be read, or the app is quitting.
Result play_journal_read(int32_t *index, int32_t end, PlayLogEvent out[PLAY_JOURNAL_CHUNK], size_t *n);

#ifdef __cplusplus
}
#endif

// owned_log — the last days of the play log as one user account played them,
// with the titles given to it (action/homebrews). The system opens no account
// in a homebrew's forwarder, so playlog_for_account() leaves its time out; a
// title a parent gave to an account counts here as if that account had been
// open in it from the start. Gives what cannot be added up from the per-game
// figures: when the last 7 days' play happened (hours, sessions) and the
// total of the 7 days before. Read-only: nothing here changes the console.
//
// owned_log.c is pure (the host tests run it, tests/owned_log); owned_log_nx.c
// reads the log (pdm:qry), and the desktop build's sim_playstats.c makes one up.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once
#include "core/nx_types.h"
#include "core/playstats.h"
#include "util/playlog.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    PlayLogHours hours;         // the last 7 days, the account's games and its titles together
    u32          prev_week_s;   // the 7 days before those
} OwnedLog;

// The log as `uid` played it, `ids` counted as played by it: `events` with an
// account opening put before each focus of one of `ids`, then
// playlog_for_account(). *out is malloc'ed (NULL when empty; the caller frees
// it). False when there is no memory for it.
bool owned_log_events(const PlayLogEvent *events, size_t n, const u64 uid[2], const u64 *ids, size_t n_ids,
                      PlayLogEvent **out, size_t *count);

// `events` (oldest first) folded into *out. `day_starts[k]`: when the day k
// days back began, 14 of them.
bool owned_log_fold(const PlayLogEvent *events, size_t n, u64 now, const u64 day_starts[14], const u64 uid[2],
                    const u64 *ids, size_t n_ids, OwnedLog *out);

// Reads the console's log and folds it for `account`. Off the UI thread, as
// playstats_fetch_for(). *out is meaningful only on success.
Result owned_log_read(const PlayAccount *account, const u64 *ids, size_t n_ids, OwnedLog *out);

#ifdef __cplusplus
}
#endif

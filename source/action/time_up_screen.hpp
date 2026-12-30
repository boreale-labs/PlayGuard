// time_up_screen — closes the console's "time's up" screen, left up after a
// limit write when a bedtime is set (PlayGuard#867): today's bedtime goes off
// for 5 s and comes back (boreale-link sync_exec.h). Recorded first in
// sync/bedtime_off.txt, shared with the agent, so the bedtime comes back
// whatever happens in between. The wait does not block the screen. UI thread.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>

#include "sync/sync_exec.h"

namespace time_up_screen
{

// Around one of PlayGuard's own limit writes: just before it (is the console
// blocked now?), when the limits are written, and after it (once locked again,
// when the write unlocked). The screen is owed when all of that happened.
void before_write();
void limits_written();
void after_write(std::function<void()> refresh = {});

// Closes an owed screen if the console is locked now; unlocked (the pause
// while PlayGuard is open, a lock left for later), it stays owed. Call after
// locking again. `refresh` runs when the bedtime is back.
void settle(std::function<void()> refresh = {});

// The same as after_write, for a write sync_exec made (a remote order):
// `restricted` as read before it.
void close(bool restricted, const SyncOutcome& out);

// As PlayGuard exits, once locked again: a screen still owed is closed, and
// the 5 s waited for (the only time they block).
void at_exit();

// Whether the console blocks play now.
bool restricted_now();

// The parent wrote a bedtime, or removed every limit: the recorded one must
// not come back over it.
void forget();

// The record, and its writing, for sync_exec's context.
void bind(SyncExecCtx& ctx, SyncBedtime& bedtime);

// Sets a recorded bedtime again (at start, and now and then). Not while the
// 5 s are running.
void restore();

}   // namespace time_up_screen

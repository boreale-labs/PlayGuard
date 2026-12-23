// play_journal_flow — fills PlayGuard's dated archive from the console's
// whole play log (util/play_journal): after the first read of the play data,
// then once a week, in short pieces between Aurore's other tasks, so that no
// screen waits for it. Only days the archive lacks are added. How far it went
// is noted once every row is on the SD card: cut short (the app closed, the
// card full, a failed read), nothing already kept is lost and the next start
// does it again. The console's log is only read. UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <optional>

#include "util/pctl_ops_c.hpp"
#include "util/play_journal.hpp"

namespace play_journal_flow
{

// After each good read of every account's play data: starts a reading of the
// log when one is due (play_journal::first_day) and none runs.
void after_read(const PlayStats& stats);

bool running();
// The days before `today` the archive misses nothing of (play_journal::
// covered), after a good read of today; none while one runs.
std::optional<play_journal::Days> covered(int64_t today);

// An import was taken out of the archive: the console's own days it stood in
// for are read again, from the whole log.
void read_again();

}   // namespace play_journal_flow

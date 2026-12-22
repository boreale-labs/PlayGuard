// full_backup_flow — History › Full backup: everything PlayGuard knows saved
// in one file (util/full_backup), and such a file restored: read and checked
// whole, whose console made it, its accounts matched with the ones here, what
// would change, the parts to put back, the PIN, then a copy of the state
// before and the restore itself. The parental controls come last, through the
// settings backup's own list and gates (action/backup_flow).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>

namespace full_backup_flow
{

// Behind the PIN, as it holds the family's play history. `done` once it is
// on the SD card or failed, on the UI thread.
void save_now(std::function<void()> done = nullptr);

void choose_and_restore(std::function<void()> refresh);

}   // namespace full_backup_flow

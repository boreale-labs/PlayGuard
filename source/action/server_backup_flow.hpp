// server_backup_flow — PlayGuard's full backup (util/full_backup) kept
// encrypted on the parent's Lantern server: the kit's screen
// (action/app_backup_flow) given what a backup holds and how it comes back,
// and the one of the day. The server reads none of it; the PIN, the servers
// and their accesses are in no backup.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>

namespace server_backup_flow
{

// Once at start-up, before any screen: the rights PlayGuard asks a server for.
void install();
// Once the first screen is there: the backup of the day, in the background,
// when the parent agreed to it. Without a network nothing is said and the next
// start tries again; what a retry would not mend goes to the bell.
void start();

// Whether a menu names them: the server offers them, or did when the parent
// agreed and does not answer now.
bool shown();
// The one of the day is on its way (any thread).
bool    sending();
int64_t last();   // the last one sent (POSIX), 0: none

// Behind the PIN. `refresh`: after a restore.
void open(std::function<void()> refresh);

}   // namespace server_backup_flow

// server_backup_flow — PlayGuard's full backup (util/full_backup) kept
// encrypted on the parent's Lantern server: the kit's screen
// (action/app_backup_flow) given what a backup holds and how it comes back,
// and the one of the day. The server reads none of it; the PIN, the servers
// and their accesses are in no backup.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include "action/app_backup_flow.hpp"

namespace server_backup_flow
{

// Once at start-up, before any screen: the rights PlayGuard asks a server for,
// and that it has the backups as a service (SPEC.md § 5.12).
void install();
// Once the first screen is there: the backup of the day, in the background,
// when the parent agreed to it, to the server agreed to. Without a network
// nothing is said and the next start tries again; what a retry would not mend
// goes to the bell.
void start();

// What the kit's screen needs, as it is opened from a server's page (the kit
// asked for the PIN): the bell's entry goes, the screen says how they stand.
app_backup_flow::App app();

}   // namespace server_backup_flow

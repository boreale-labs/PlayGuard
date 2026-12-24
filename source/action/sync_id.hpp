// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
// sync_id — the id the console goes by on the broker, worked out in one place
// for everything PlayGuard publishes or shows: its own session, the icons'
// connection, the system document and the Home Assistant screen. It is the
// agent's rule (bl_console_id.h): made from the NAND, link.conf's when the
// NAND cannot be read. UI thread only.
#pragma once

#include "sync/sync_conf.h"

namespace sync_id
{

// `c` as sync_files::load() gave it, with the id to use as its console_id and
// the one it replaces as its former_console_id. Never to be saved: link.conf
// keeps the id it holds. The author id is read once; a read that failed is
// tried again at the next call. Returns the source ("nand", "stored", "none").
const char* resolve(SyncConf& c);

// The author id was read: another call would give the same id.
bool settled();

}   // namespace sync_id

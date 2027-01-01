// server_screen — PlayGuard's part of the Lantern servers screen every Boréale
// app has (boreale-kit's action/servers_flow): the messages and "try again" on
// a server's page, the encrypted backups among its services, which server
// PlayGuard uses, the PIN before the list changes, and the line of Connections
// that opens it.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include "util/settings_lines.hpp"

namespace server_screen
{

// Once at start-up, after lantern_server_flow::share_servers() and
// server_sharing_flow::install().
void install();
// The line of Connections: the kit's, with PlayGuard's unread messages and a
// backup that failed.
settings_lines::Line line();

}   // namespace server_screen

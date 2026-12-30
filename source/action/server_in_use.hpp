// server_in_use — which of the console's Lantern servers PlayGuard talks to.
// The list is every Boréale app's (boreale-kit's lantern_kit/shared_servers)
// and may hold several; PlayGuard shows one. Its uid is kept in
// server_in_use.json of the data folder, `{"schema":1,"server":"<uid>"}`: a
// newer file is read as none and never written over. Plain C++.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "lantern_kit/servers.hpp"

namespace server_in_use
{

constexpr int SCHEMA = 1;

std::string file();
std::string load();   // "": none kept
bool        save(const std::string& uid, std::string* why);

// The server of `kept`, else of `agreed` (the one the backups go to), else the
// first one signed in to, else the first. Nothing when the list is empty.
std::optional<lantern_kit::Server> pick(const std::vector<lantern_kit::Server>& servers, const std::string& kept, const std::string& agreed);

// Whether a server just signed in to (`signed_uid`) is the one used from now
// on: it is the one kept, or none is kept, or the kept one is on the list no
// more. Another server in use stays in use.
bool takes_over(const std::vector<lantern_kit::Server>& servers, const std::string& kept, const std::string& signed_uid);

// Before the lists are shared: the server of this app's own list, when none is
// kept yet, so that another app's servers do not take its place.
void keep_own();

}   // namespace server_in_use

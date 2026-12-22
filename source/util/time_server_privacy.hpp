// time_server_privacy — the time servers the user added by hand, out of what
// leaves the console: each becomes "<time-1>", "<time-2>"…, the same through
// a whole report, so its lines still read. They are config.json's
// custom_servers, then ntp_server when it is not one of them. The built-in
// pools (util/ntp_servers) name nobody and stay, and so does a name of one
// label ("nas"), which may be a word like any other (as PlayShelf does).
// Plain C++ (no Aurore screen): host-tested (tests/time_server_privacy).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>
#include <vector>

#include "util/privacy.hpp"

namespace time_server_privacy
{

// The values to replace, from config.json's text.
std::vector<privacy::Word> words(const std::string& config);

// Adds them to what cleans every text sent (kit util/outgoing), read from the
// card for each text. Once, at start-up, before any screen opens.
void install();

}   // namespace time_server_privacy

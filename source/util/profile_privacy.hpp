// profile_privacy — the names given to play-timer profiles ("Emma's week"),
// out of what leaves the console: each becomes "<profile-1>", "<profile-2>"…,
// the same number for the same profile in every file of a report, whether a
// line says its name or its file. The logs on the SD card keep the names.
// Names are found by where they are written (PlayGuard's own log lines, the
// scheduled profile in config.json, a path under profiles/), not looked for
// everywhere: a profile called "On" or "School" would mark every such word,
// and the marks would tell it.
// So a line that says a profile's name keeps to one of these forms:
//   module "profile" or "schedule"   the name in double quotes, alone in them
//   module "profiles"                in single quotes, or as util/profiles.cpp
//   anywhere else                    … profile '<name>' at the end ("tab"),
//                                    profile=<payload> of a remote order ("sync")
// Plain C++ (no Aurore): host-tested (tests/profile_privacy).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

namespace profile_privacy
{

// `text` with the profiles' names and files replaced. Any thread. A text
// already cleaned comes back as it is.
std::string hide(const std::string& text);

// Adds hide() to what cleans every text sent (kit util/outgoing). Once, at
// start-up, before any screen opens.
void install();

}   // namespace profile_privacy

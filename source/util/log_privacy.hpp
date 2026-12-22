// log_privacy — the logs earlier versions wrote, which "Send a report…"
// attaches: what names the console (its serial number: the PRODINFO backups
// Atmosphère keeps are named after it), an account or the network taken out
// of them (kit util/privacy). The lines are written without them now.
// Plain C++ (no Aurore): host-tested (tests/log_privacy).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <string>

namespace log_privacy
{

// privacy::hide() on the saved reports, the crash files and the session files with
// their older parts (`current`, the file being written, left alone).
// Only a file that changes is written again. Returns how many were.
size_t clean_logs(const std::string& reports, const std::string& crashes, const std::string& sessions,
                  const std::string& current);

}   // namespace log_privacy

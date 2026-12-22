// log_privacy — what the logs must not hold: the console's serial number (the
// PRODINFO backups Atmosphère keeps are named after it), the console id of the
// remote link, an account's uid and the link of a report sent online. The
// lines are written without them; hide() is the net under that, for a report
// and for the files earlier versions wrote (clean_logs()), which "Send a
// report…" attaches.
// Plain C++ (no Aurore): host-tested (tests/log_privacy).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <string>

namespace log_privacy
{

// `text` with "<serial>" for each serial number (three capitals and eleven
// digits, or what names a PRODINFO or BISKEYS backup) and "<id>" for the
// console id, an account's uid and a gist's id on the lines that say them.
// The blanked serial (XAW00000000000) and the BLANK_ and INVALID_ backups
// name nobody and stay.
std::string hide(const std::string& text);

// hide() on the saved reports, the crash files and the session files with
// their older parts (`current`, the file being written, left alone).
// Only a file that changes is written again. Returns how many were.
size_t clean_logs(const std::string& reports, const std::string& crashes, const std::string& sessions,
                  const std::string& current);

}   // namespace log_privacy

// console_reports — what other players say of a firmware on their console, shown
// on the firmware screen (activity/firmware_gate_activity). They inform only:
// the user still chooses, and nothing is unlocked by them (only the list of
// util/validated_fw lifts read-only).
// The file is console-reports.json of the branch `console-reports`, written by
// tools/console_reports.py from answers anyone can give: only counts are kept,
// no text of it is ever shown, and its size is bounded. tally() is plain C++
// (host-tested, tests/console_reports); fetch() goes to the network
// (console_reports_net.cpp).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <string>

namespace console_reports
{

constexpr int    SCHEMA    = 1;            // the file's "schema" understood here
constexpr size_t MAX_BYTES = 1024 * 1024;  // a report takes about 200 bytes

// The reports of one firmware on one console model, one account counting once.
struct Tally
{
    int changed = 0;   // "it works", and a parental control setting was changed
    int works   = 0;   // "it works", nothing changed or not said
    int partly  = 0;   // "it works, with problems"
    int fails   = 0;
    int total() const { return changed + works + partly + fails; }
};

enum class Status
{
    Found,        // tally.total() > 0
    None,         // no report: no file, none for this firmware, or a newer schema
    Unreadable,   // an answer that is not the file (damaged, too large, refused)
    Offline,      // the file could not be asked for
};

struct Answer
{
    Status status = Status::None;
    Tally  tally;
};

// The file's text, counted for `firmware` ("24.0.0") on `console` ("switch" or
// "switch2"). Unknown keys and values are skipped.
Answer tally(const std::string& body, const std::string& console, const std::string& firmware);

// Gets the file and counts it. Blocking: run it off the main thread. On the
// desktop build PLAYGUARD_SIM_REPORTS names a folder holding
// console-reports.json ("offline", or unset: no network).
Answer fetch(const std::string& console, const std::string& firmware);

}   // namespace console_reports

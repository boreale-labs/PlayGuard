// account_time — each user account's play time over the last 7 days, as
// The link to Home Assistant publishes it (action/sync_docs): the console's own figures,
// with the homebrews given to an account added to its own. Worked out by the
// code the agent runs (playstats_days, sync_owners_parse), from the same file,
// so that Home Assistant sees the same time whichever of the two publishes.
// Pure but for read(): host-tested (tests/account_time).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "core/playstats.h"

namespace account_time
{

using Rows = std::vector<PlayLogAccountDays>;

struct Days
{
    bool known = false;   // the log was read
    Rows shared;          // with the homebrews given to each account
    Rows own;             // the console's figures alone
};

// The owners in homebrew_owners.json's text, as the agent takes them: nobody
// from a text it would not read.
PlayLogOwners owners_of(const std::string& text);

// Reads the last days of the play log (pdm:qry). Off the UI thread, as
// playstats_fetch_for().
Days read(const std::string& owners_text);

// The day windows moved `days` local days on (a read kept past midnight).
void shift(Days& d, int days);

// The rows to publish for the finished day `date` ("YYYY-MM-DD"): with the
// homebrews from the day `since` on, the console's alone before it (or with no
// `since`), so that the days Home Assistant already has do not change.
const Rows& finished(const Days& d, const std::string& date, const std::string& since);

}   // namespace account_time

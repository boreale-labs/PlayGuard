// play_journal — the console's whole play log as days of the dated archive
// (util/activity_archive). Each read of the play data gives the archive the
// last six complete days only; the console's log goes back much further, and
// drops its oldest entries with time. So it is read whole once, then from
// where that stopped once a week has passed, and gives the archive the days
// it lacks: a day PlayGuard was not opened for, an account it did not show.
//
// Mark is the note of how far that went, nand/<system>/play_journal.json;
// Reader folds the log, fed in pieces, with the functions the Activity tab's
// week comes from (util/playlog.h), so a day has the same figure either way.
// Pure (no file, no console): host-tested (tests/play_journal).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include <aurore/extern/nlohmann/json.hpp>

#include "util/activity_log.hpp"
#include "util/playlog.h"

namespace play_journal
{

constexpr int SCHEMA = 1;

struct Mark
{
    // Day number (util/date) of the last day the log was read up to; none
    // when it never was.
    std::optional<int64_t> through;
    // A file of a newer schema: read as absent, never written over.
    bool newer = false;
    // The file as read: the keys this version does not know are kept.
    nlohmann::json document = nlohmann::json::object();
};
Mark        parse(const std::string& text);
std::string text(const Mark& mark);

// The first day to read the log from on `today` (day numbers), 0 all of it;
// none while the last reading is less than a week old. A mark at or past
// `today` was made with the clock ahead: all of it again.
std::optional<int64_t> first_day(const Mark& mark, int64_t today);

struct Account
{
    uint64_t    uid[2] = {};
    std::string nickname;
};

class Reader
{
  public:
    struct Setup
    {
        std::vector<Account> accounts;
        uint64_t now   = 0;   // user clock
        int64_t  today = 0;   // day number of `now`; never kept, it is not over
        int64_t  first = 0;   // days before it are left out
        // The log's older entries are gone: the day of the first one fed may
        // lack some, so it is left out.
        bool     cut   = false;
        // When a local day (its number) began, user clock.
        std::function<uint64_t(int64_t day)> start_of;
    };
    explicit Reader(Setup setup);

    // The log's entries, oldest first, in as many calls as it takes.
    void feed(const PlayLogEvent* events, size_t n);
    // After the last one: a row per day, game and account, and one with no
    // account per day and game (everyone), named by `name_of` ("" unknown).
    std::vector<activity_log::Row> finish(const std::function<std::string(uint64_t app_id)>& name_of);

  private:
    void    fold_run();
    void    add_days(const std::vector<PlayLogEvent>& events, const std::string& account);
    int64_t day_of(uint64_t at);
    uint64_t start_of(int64_t day);

    Setup m;
    bool  m_begun = false;
    // One application's run: a launch closes the accounts and ends the play
    // of the one before, so each run stands alone, and only one is held.
    std::vector<PlayLogEvent> m_run;
    std::map<int64_t, uint64_t> m_starts;
    std::map<std::tuple<int64_t, uint64_t, std::string>, uint64_t> m_seconds;   // day, game, account
};

}   // namespace play_journal

// group_activity_logic — the play time of the whole group of linked consoles,
// as Activity shows it: this console's dated history and today's read, plus
// what the agent keeps of each linked one (nand/<system>/sync/peers/<console>/,
// boreale-link's sync_group_activity.h), added up by console, by person and by
// game. A day of a console is read from one place only, so nothing is counted
// twice: rows a parent imported from a file are left out (the group counts
// what each console played itself). Also how far back another console's
// history is taken (nand/<system>/group_history.json). Pure: no console, no
// UI, no file (tests/group_activity_logic).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "sync/sync_group_activity.h"

namespace group_activity
{

// A game's key: its title id (16 lower-case hex digits), "n:<name>" when a
// row has no id, or HOMEBREW for every homebrew together.
inline const std::string HOMEBREW = "homebrew";
std::string game_key(const std::string& title_id, const std::string& name);

// One console on one date, seconds.
struct Day
{
    // Rows of every account together, and rows of one account.
    std::map<std::string, uint64_t> everyone;                                 // game
    std::map<std::pair<std::string, std::string>, uint64_t> by_account;      // account uid, game
    std::map<std::string, uint64_t> totals;                                   // account uid: its whole time

    // A game's time: the row of every account when there is one, else the
    // accounts' added up.
    std::map<std::string, uint64_t> games() const;
    // An account's time: its total when told, else its games added up.
    std::map<std::string, uint64_t> accounts() const;
    uint64_t seconds() const;   // every game
    bool empty() const { return everyone.empty() && by_account.empty() && totals.empty(); }
};

struct Range
{
    int64_t from = 0, to = 0;   // day numbers, both counted
};

struct Console
{
    std::string id;
    std::string name;    // "" for this console
    bool self = false;
    std::map<int64_t, Day> days;           // by day number (date::day_number)
    std::map<std::string, std::string> names;      // game key -> the name it came with
    std::map<std::string, std::string> accounts;   // uid -> nickname
    // Another console only: the days known for sure, the last date anything
    // of it was read, and whether it is there now (-1 not known).
    std::vector<Range> covered;
    int64_t last_news = 0;   // 0: never
    int     online = -1;

    // The account of a nickname; "nick:<name>" when the console has none of it.
    std::string uid_of(const std::string& nickname) const;
};

// A row of a year file of another console (one line). Anything else is skipped.
void add_peer_line(Console& c, const std::string& line);
// Its `names` document (names.json): games and accounts. Unreadable or newer: nothing.
void add_names(Console& c, const std::string& text);
// Its `activity` document (today.json): replaces that date, unless the date is
// held already and the document is not today's.
void add_today(Console& c, const std::string& text, int64_t today);
// Its index.json: the days covered.
void add_index(Console& c, const std::string& text);

// A figure of this console: a row of its dated history, or of today's read.
// `account`: its uid, "" every account. Sets (does not add to) that figure.
void set_self(Console& c, int64_t day, const std::string& game, const std::string& account, uint64_t seconds);

// Who is shown: everyone, or one person — the accounts (console id, uid) of it.
struct Who
{
    std::set<std::pair<std::string, std::string>> accounts;   // empty: everyone
    bool everyone() const { return accounts.empty(); }
};

struct Sum
{
    uint64_t today = 0, week = 0, period = 0;
};

struct GameLine
{
    std::string key, name;   // name "" when no console told one
    Sum sum;
    std::vector<uint64_t> by_console;   // over the period, as Result::consoles
};

struct ConsoleLine
{
    std::string id, name;
    bool self = false;
    Sum sum;
    int64_t last_news = 0;
    int     online = -1;
    int64_t since = 0;    // first day of the period it is known from, when later than the period's start; 0 none
    bool    holes = false;   // days of the period after `since` are missing
};

struct Result
{
    Sum total;
    std::vector<ConsoleLine> consoles;          // as given, the filtered one alone when `console` is set
    std::vector<std::vector<uint64_t>> week;    // [day, oldest first][console]
    std::vector<GameLine> games;                // most played over the period first
    // A person was asked for, and part of their time has no game told.
    bool games_partial = false;
};

// `console` "" for all of them. The period goes from `from` to `today` (day
// numbers), both counted.
Result aggregate(const std::vector<Console>& consoles, const std::string& console, const Who& who, int64_t from, int64_t today);

// The first day of a period as activity_summary numbers them (0 today, 1 the
// last 7 days, 2 all time, 3 the last 30, 4 this year, 5 the whole history).
int64_t period_start(int period, int64_t today);

// ---- how far back another console's history is taken (group_history.json) ----

enum class Back
{
    Recent,   // no entry: the days of the broker as they come, and the ones missed
    None,
    Days14,
    Days30,
    Days90,
    Year,
    All,
};

struct Choice
{
    Back        back = Back::Recent;
    std::string from;   // the first day kept, for a number of days
};

// What the file says for `console`. A date is read back as the closest choice.
Choice choice_of(const std::string& text, const std::string& console, int64_t today);
// The file with `console` set to `back`, its other entries and unknown keys
// kept. nullopt when a newer version wrote it: never written over.
std::optional<std::string> with_choice(const std::string& text, const std::string& console, Back back, int64_t today);
// The file without the consoles not in `kept`; nullopt when nothing changes.
std::optional<std::string> without_others(const std::string& text, const std::set<std::string>& kept);
// Whether taking `back` from now on erases days kept of the console (`first`:
// the first day held, 0 none).
bool erases(Back back, int64_t first, int64_t today);

// What the agent says of a console's history (index.json).
struct Progress
{
    enum class State { Idle, Asking, Receiving, Done, Refused } state = State::Idle;
    uint32_t got = 0, of = 0;
    uint32_t days = 0;    // held
    uint32_t bytes = 0;   // taken on the SD card
    int64_t  first = 0;   // the first day held, 0 none
};
Progress progress(const std::string& index_text);

}   // namespace group_activity

// full_backup — everything PlayGuard knows in one file a parent can keep
// elsewhere: its settings, the parental controls as they were read, the play
// history of every system with the console's totals, the homebrews' accounts,
// the names and pictures chosen, the saved profiles. The container is
// util/backup_pack; what goes in it, and how each part comes back, is here:
//
//   settings.json                    the preferences of config.json (setting_keys)
//   controls.json                    util/backup's snapshot
//   accounts.json, totals.json       the console's, for the running system
//   profiles/<stem>.json             as they are
//   systems/<system>/…               as they are: activity/<YYYY>.json,
//                                    homebrew_owners.json, game_names.json,
//                                    game_covers.json, covers/<ID>.jpg,
//                                    carried_play.json, rules.json
//
// Never in it: the PIN and how PlayGuard asks for it, the serial number, a
// Nintendo account's ID, the network, the servers and their tokens (Home
// Assistant, Lantern, GitHub).
//
// The play history comes back as the console's own rows when the console is
// the one that made the backup (its SD card was lost), so that its totals do
// not count them twice, and as an import otherwise (another console, or this
// one reset), taken away in one go like any import. A day already here always
// stays, and the time played before the dated history began becomes one
// figure per game (util/carried_play). Names, pictures, owners, profiles and
// settings: the backup's win, what it does not have stays. Files of a newer
// version are left as they are.
//
// The link between consoles (group.json) is never in it and never written by
// a restore: the others drop a console as soon as its card stops naming them,
// and old settings could overwrite the group's. The file only says that the
// console was linked, so that a restore can tell how to link again.
//
// Reads and writes the SD card, never the console: host-tested
// (tests/full_backup). Called off the UI thread, with no write pending.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <array>
#include <cstdint>
#include <ctime>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "util/backup_pack.hpp"
#include "util/date.hpp"

namespace full_backup
{

// "schema" of accounts.json, totals.json and settings.json.
constexpr int SCHEMA = 1;
constexpr const char* APP = "PlayGuard";
// The states kept before a restore: the oldest beyond that go.
constexpr size_t KEEP_BEFORE = 3;

struct Account
{
    std::string uid;        // play_data::key_of: 32 hex digits, upper case
    std::string nickname;
};

// The console's own all-time figures for a game and an account ("": every one).
struct Total
{
    std::string title_id;   // 16 hex digits, lower case
    std::string name;
    std::string account;
    uint64_t seconds = 0;
    uint32_t launches = 0;
    uint64_t first = 0, last = 0;   // POSIX, 0 unknown
};

// What only the console can say, read by the caller.
struct Console
{
    std::string id;         // sync_id's; "" unknown
    std::string system;     // paths::nand_key()
    bool switch2 = false;   // what only a Switch 1 has stays out, both ways
    std::vector<Account> accounts;
    std::vector<Total> totals;
    bool totals_ok = false;
};

// The file, for `console` as it is now. `controls`: backup::to_json, "" when
// they could not be read. `shared`: config.json's text (config::snapshot).
// `before`: the state kept before a restore. "" with a reason when it cannot
// be made. `print`: a hash of what it holds, the same as long as nothing
// changed, whenever it is made (the encrypted backup of the day is sent only
// when it differs: action/server_backup_flow).
// `parts`: the ones wanted in it (part_ids), those it had nothing to put for
// taken out on the way back; a wanted part that cannot be read, or none with
// anything in it, fails it. Null: everything, and what could not be read of
// the console is left out (the file on the SD card).
std::string make(const std::tm& now, const std::string& version, const Console& console, const std::string& controls,
                 const std::string& shared, bool before, std::string* error, std::string* print = nullptr,
                 std::vector<std::string>* parts = nullptr);

// Writes it whole in paths::full_backups_dir(), then reads it back. Its path,
// or "" and the reason.
std::string save(const std::string& bytes, const std::tm& now, bool before, std::string* error);
// Drops the oldest states kept before a restore; the parent's own backups are
// never touched. How many.
size_t prune_before(size_t keep = KEEP_BEFORE);
// File names in paths::full_backups_dir(), newest first (by name for the ones
// PlayGuard did not name).
std::vector<std::string> list();
bool is_before(const std::string& name);

struct Contents
{
    backup_pack::Pack pack;
    std::string created, system;
    Console console;              // the one that made it
    std::string controls;         // "" none
    bool settings = false;
    bool linked = false;          // it was linked to other consoles
};
backup_pack::Status open(const std::string& bytes, Contents* out);

// The ids of the parts a file of the pack belongs to, for a restore in part
// (only their files are downloaded); none: every restore takes it.
std::vector<std::string> parts_of(const std::string& file);

enum class Origin
{
    Same,      // this console, its play data still there
    Reset,     // this console, whose play data started again since
    Other,
    Unknown,   // the file or the console does not say
};
Origin origin(const Contents& from, const Console& here);

// Account of the backup -> the one here: nicknames for the history, uids for
// the homebrews. `chosen`: nickname there -> nickname here, over what the
// uids and nicknames tell.
struct Accounts
{
    std::map<std::string, std::string> names, uids;
};
Accounts match_accounts(const Contents& from, const Console& here, const std::map<std::string, std::string>& chosen = {});

// The backup's console was linked and this one is not: to be said, with how to
// link again (Connections › Linked consoles).
bool needs_relink(const Contents& from, const Console& here);

// The parts a parent picks from.
namespace part
{
constexpr const char* ACTIVITY = "activity";
constexpr const char* OWNERS   = "owners";
constexpr const char* NAMES    = "names";
constexpr const char* COVERS   = "covers";
constexpr const char* PROFILES = "profiles";
constexpr const char* RULES    = "rules";
constexpr const char* SETTINGS = "settings";
}   // namespace part

constexpr const char* CONTROLS = "controls";
// Every part, in the order they are shown. The ids are told to a server that
// asks what a backup holds: never changed.
const std::vector<std::string>& part_ids();

// What a backup file holds, part by part, for the encrypted backups' screen.
struct Held
{
    std::string id;          // a part::, or CONTROLS
    size_t count = 0;        // days played, profiles, names, pictures, owners; 0: not counted
    uint64_t bytes = 0;      // in clear
};
// Only the parts it has, in the order they are shown; nothing when `bytes` is
// no PlayGuard backup. The console's totals go with the play history, and so
// do the accounts, which also go with the homebrews' accounts.
std::vector<Held> holds(const std::string& bytes);

struct Choice
{
    Origin origin = Origin::Other;
    Accounts accounts;
    std::string source;   // the import's (activity_archive::batch_source)
    // The console's limits (Sunday first, minutes, 1440 none), for a
    // rules.json that does not exist yet; empty when they were not read.
    std::vector<uint16_t> week;
    std::string shared;   // config.json's text now, to compare the settings with
};

struct Part
{
    size_t in_backup = 0;
    size_t changes = 0;     // what a restore adds or replaces
    size_t kept = 0;        // already here, so left (activity's days)
    size_t skipped = 0;     // left out: no such account here, a file that is not one
    size_t overlap_days = 0;
    uint64_t carried_s = 0; // activity: the time put in "All time" alone
    std::string error;      // the first reason something was not written
};
using Report = std::map<std::string, Part>;   // the parts the backup has

// What a restore of `parts` does. `apply` false only counts, by the very same
// steps (the preview). SETTINGS is only counted: settings_into's text is the
// caller's to write (config is the UI thread's).
Report restore(const Contents& from, const Console& here, const Choice& choice, const std::set<std::string>& parts, bool apply);

// The preferences a backup carries, of config.json's text; and `current` with
// those of `kept` in place. `changes`: how many differ. "" when `current` or
// `kept` cannot be read.
std::string settings_from(const std::string& shared, bool switch2 = false);
std::string settings_into(const std::string& current, const std::string& kept, size_t* changes, bool switch2 = false);

}   // namespace full_backup

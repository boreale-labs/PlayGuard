// homebrews — who plays each homebrew, for the Activity screens. The console
// opens no user account in a homebrew's forwarder: its time is in every
// account's figures, in nobody's own. A parent gives it to one account here
// (util/play_owners, a file of PlayGuard's), and the screens then count it
// there (play_data::shown, util/homebrew_view), whatever it was called or
// however often its forwarder was made again. Nothing is written to the
// console, and the limits, the week's budget and the archive keep the console's
// own figures; the link to Home Assistant adds it to the account's time (util/account_time).
// UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "action/play_data.hpp"
#include "util/activity_history.hpp"
#include "util/homebrew_view.hpp"

namespace homebrews
{

// The homebrews of every account's last read, grouped by name.
const homebrew_view::Groups& groups();

// The account `id` was given to (it, or a title shown with it), "" none or
// an account the console has no more. `name`: a forwarder's not played yet,
// so that it goes with the homebrew of that name.
play_data::Key owner(uint64_t id, const std::string& name = "");
// The titles given to `account` that every account's read has (none for "").
std::set<uint64_t> owned(const play_data::Key& account);
// The same for the dated archive (activity_history::build), on any thread.
activity_history::Homebrews for_history(const play_data::Key& account);
// Brings homebrew_owners.json up to what Activity shows, for the agent, which
// reads it alone: an account deleted from the console has nothing any more,
// and a forwarder made again under the same name goes with the others.
void settle();
// homebrew_owners.json as it is now (settled), for the link to Home Assistant's time per account
// (util/account_time), "" when nobody was given one. The first call with a
// homebrew given notes `today` ("YYYY-MM-DD") as the day it counts from there.
std::string owners_text(const std::string& today);
// That day (play_owners::since).
std::string published_since();
// Every title given and its account, to tell a change.
const std::map<uint64_t, play_data::Key>& given();
// Raised by every give() and every new name (action/game_rename): what play_data::shown() made before is out of date.
unsigned version();
// The file on the SD card changed (a full backup restored): read again.
void reload();

// A homebrew to give, or given: its figures, every account together.
struct Item
{
    GameStat       stat;
    play_data::Key account;   // "" nobody
};
// Most played first; none on a console with a single account (its figures
// are every account's). Left out: a homebrew that asks for its account
// itself, as far as the accounts' reads tell.
std::vector<Item> list();
// How many of list() were given to nobody.
size_t without_account();

// `id` can be given: there are accounts to choose from, and none has figures
// of its own for it (one given already always can, to be taken back).
bool can_give(uint64_t id);

// Gives `id` and the titles shown with it to `account` ("": to nobody), and
// tells play_data's listeners. False when the file is a newer PlayGuard's:
// left as it is, and said.
bool give(uint64_t id, const play_data::Key& account, const std::string& name = "");

// The sheet that asks who plays `id` and gives it, the PIN asked as for any
// change (a child could otherwise move its own time to someone else).
void choose(uint64_t id, const std::string& name, std::function<void()> done = nullptr);
// The same sheet for a forwarder about to be made: `on(account, at_launch)`,
// `at_launch` when the console is to ask at each launch instead. Asked only
// when there is a choice: with one account, or a homebrew of this name given
// already, `on` runs at once with what is known.
void ask_for_new(const std::string& name, std::function<void(const play_data::Key& account, bool at_launch)> on);

// An account's nickname, or "Nobody in particular" for "".
std::string account_name(const play_data::Key& account);

}   // namespace homebrews

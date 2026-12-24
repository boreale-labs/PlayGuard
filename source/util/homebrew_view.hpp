// homebrew_view — what the Activity screens show of the console's play data
// (core/playstats.h) once the homebrews are put in their place: the
// forwarders of one homebrew (a new one made after the old was deleted, or by
// another app) as one line, and in one account's figures the homebrews given
// to it (util/play_owners). Only what is shown: the read itself, the archive
// on the SD card, the play timer, and the week's budget keep the console's own
// figures (the link to Home Assistant: util/account_time). Pure: host-tested
// (tests/homebrew_view).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "core/owned_log.h"
#include "util/pctl_ops_c.hpp"

namespace homebrew_view
{

// Which titles are the same homebrew: same name (the one a parent chose, else
// its own), whatever the case and the spaces around and between its words. A
// title with no name stays alone.
struct Groups
{
    std::map<uint64_t, uint64_t>    into;      // each homebrew -> the one it is shown as
    // A name, as same_name() writes it -> the same. The own name of a renamed
    // one too, unless another homebrew has it: its next forwarder has it again.
    std::map<std::string, uint64_t> by_name;

    // What `id` is shown as: itself when it is no homebrew, or alone.
    uint64_t shown_as(uint64_t id) const;
    // `id` and every title shown with it, the one it is shown as first.
    std::vector<uint64_t> members(uint64_t id) const;
};

std::string same_name(const std::string& name);

// The groups of `all` (every account's read). `is_homebrew` and `name_of` say
// what each title is, `chosen` the name a parent gave it ("" none); the most
// played of a group is the one it is shown as.
Groups group(const PlayStats& all, const std::function<bool(const GameStat&)>& is_homebrew,
             const std::function<std::string(const GameStat&)>& name_of,
             const std::function<std::string(const GameStat&)>& chosen = nullptr);

// `base` as shown, into `out` (another PlayStats: 60 KB, never on the stack).
// `owned`: the titles given to its account (none for every
// account), taken from `all`, every account's read (may be null: not read
// yet, they are then left out). `log`: the account's hours and week before
// with those titles; without it (null) both are said unread rather than
// shown short. Totals stay the console's: nothing is counted twice, since a
// title is given only when no account has a figure for it.
void show(const PlayStats& base, const PlayStats* all, const std::set<uint64_t>& owned, const OwnedLog* log,
          const Groups& groups, PlayStats& out);

}   // namespace homebrew_view

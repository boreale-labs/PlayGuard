// game_names — the names a parent gave to games and homebrews in PlayGuard:
// a game deleted since that the console no longer names, a homebrew whose
// name changed, or any other. One file per system (as the play data):
// nand/<system>/game_names.json, {"schema": 1, "titles":
// {"<16 hex>": {"name": "<chosen>", "original": "<the title's own>"}}}.
// Shown by PlayGuard alone: nothing is written to the console, and Remote
// access keeps the original. No UI, no console calls: host-tested
// (tests/game_names).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <string>

#include <aurore/extern/nlohmann/json.hpp>

namespace game_names
{

constexpr int SCHEMA = 1;
// Characters, not bytes: what fits a list's line.
constexpr size_t MAX_NAME = 64;

struct Name
{
    std::string chosen;
    std::string original;   // the title's own when it was renamed, "" unknown
};

struct Names
{
    std::map<uint64_t, Name> by_title;
    // A file of a newer schema: read as empty, never written over.
    bool newer = false;
    // No such document: read as empty, to be put aside before a write.
    bool damaged = false;
    // The file as read: the keys this version does not know are kept.
    nlohmann::json document = nlohmann::json::object();
};

// "" and a text that is no JSON give no name; an entry that is not a title ID
// with a name is left out.
Names parse(const std::string& text);
std::string text(const Names& names);

// `typed` as it is kept: no control character, one space at a time and none
// around, MAX_NAME characters at most.
std::string clean(const std::string& typed);

// The name chosen for `title`, "" none.
std::string of(const Names& names, uint64_t title);
// The one chosen for a homebrew by its own name (homebrew_view::same_name):
// its forwarder made again has another title ID. "" none.
std::string of_original(const Names& names, const std::string& own);
// The titles whose own name was one of `owns` (as same_name() writes them).
std::set<uint64_t> titles_of(const Names& names, const std::set<std::string>& owns);

// Names `title`, whose own name is `original`. False when nothing changed.
bool set(Names& names, uint64_t title, const std::string& chosen, const std::string& original);
// Back to its own name. False when it had no other.
bool clear(Names& names, uint64_t title);

}   // namespace game_names

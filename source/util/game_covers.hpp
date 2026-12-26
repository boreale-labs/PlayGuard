// game_covers — the pictures a parent chose for games and homebrews in
// PlayGuard, in place of their icons. One file per system (as the play data):
// nand/<system>/game_covers.json, {"schema": 1, "titles": {"<16 hex>":
// {"picture": "sdmc:/…", "x": 50, "original": "<the title's own name>"}}},
// and beside it one small copy of each, covers/<16 hex>.jpg, the only one the
// screens read: the picture itself can be moved or deleted. Shown by
// PlayGuard alone: nothing is written to the console, and Home Assistant keeps
// the icon. No UI, no console calls: host-tested (tests/game_covers).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

#include <aurore/extern/nlohmann/json.hpp>

namespace game_covers
{

constexpr int SCHEMA = 1;
// A copy is a 256 x 256 JPEG of a few tens of KB: a file heavier than this is
// none of PlayGuard's, and is not read.
constexpr uint64_t COPY_MAX_BYTES = 256 * 1024;

struct Cover
{
    std::string picture;    // where it was taken from ("sdmc:/…")
    int x = 50;             // its square along the longer side, 0..100
    std::string original;   // the title's own name then, "" unknown
};

struct Covers
{
    std::map<uint64_t, Cover> by_title;
    // A file of a newer schema: read as empty, never written over.
    bool newer = false;
    // No such document: read as empty, to be put aside before a write.
    bool damaged = false;
    // The file as read: the keys this version does not know are kept.
    nlohmann::json document = nlohmann::json::object();
};

// "" and a text that is no JSON give none; an entry that is not a title ID
// with a picture is left out.
Covers parse(const std::string& text);
std::string text(const Covers& covers);

// The title whose copy `title` shows: itself, else the one of the same own
// name (homebrew_view::same_name; "" asks for none), as a homebrew's
// forwarder made again has another title ID. 0: none.
uint64_t find(const Covers& covers, uint64_t title, const std::string& own = "");
// The titles whose own name was one of `owns` (as same_name() writes them).
std::set<uint64_t> titles_of(const Covers& covers, const std::set<std::string>& owns);

// A picture chosen again is a change even under the same name: its file may
// be another. False when nothing was set or cleared.
bool set(Covers& covers, uint64_t title, const Cover& cover);
bool clear(Covers& covers, uint64_t title);

// "<dir>/covers/<16 hex>.jpg", `dir` being the system's folder.
std::string copy_path(const std::string& dir, uint64_t title);
// The copy at `path`; empty when it is missing, empty or too heavy.
std::vector<uint8_t> read_copy(const std::string& path);

}   // namespace game_covers

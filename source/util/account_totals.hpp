// The console's all-time figures per account of each game, as a complete
// backup last read them (cache/account_totals.json, one per system): asking
// them takes about half a second a game, and they only move when the game's
// own total does. Plain C++ (no UI, no console) for the host tests
// (tests/account_totals). One thread at a time.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include <aurore/extern/nlohmann/json.hpp>

namespace account_totals
{

constexpr int SCHEMA = 1;

// One account's figures for a game.
struct Share
{
    std::string nickname;
    uint64_t seconds = 0;
    uint32_t launches = 0;
};

// The game's figures over every account: as long as they are the same, so is
// each account's share.
struct Stamp
{
    uint64_t seconds = 0;
    uint32_t launches = 0;
    uint64_t last = 0;   // when it was last played
};

class Store
{
  public:
    // Reads `file`. `accounts`: the console's, each with its name; what another
    // list of accounts read is dropped. Empty (not listed): nothing is given
    // nor kept. A file of a newer schema is neither used nor written over.
    Store(std::string file, const std::string& accounts);

    // What was read of `id` at the same `stamp`.
    std::optional<std::vector<Share>> get(const std::string& id, const Stamp& stamp) const;
    void put(const std::string& id, const Stamp& stamp, const std::vector<Share>& shares);
    // Writes what was put since the last save. False when it could not be.
    bool save(std::string* error = nullptr);

  private:
    std::string file;
    nlohmann::json doc;   // unknown keys are written back
    bool usable = false, changed = false;
};

}   // namespace account_totals

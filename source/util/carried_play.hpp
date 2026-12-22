// carried_play — the play time an earlier console had counted before its
// dated history began, brought here by a full backup (util/full_backup): the
// console's own statistics start again from nothing after a reset, and on a
// new console, and no day can be given to that time. One file per system,
// nand/<system>/carried_play.json: {"schema": 1, "rows": [{"title_id",
// "name", "account", "seconds", "source"}]}, a row per game and account
// ("": every account), `source` the import it came with, which takes it away
// too. It counts in "All time" only (util/activity_history). No console
// calls: host-tested (tests/carried_play).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <aurore/extern/nlohmann/json.hpp>

namespace carried_play
{

constexpr int SCHEMA = 1;

struct Row
{
    std::string title_id;   // 16 hex digits, lower case
    std::string name;       // "" unknown
    std::string account;    // the nickname, "" every account
    uint64_t    seconds = 0;
    std::string source;     // the import's (activity_archive::batch_source)
};

struct Carried
{
    std::vector<Row> rows;
    // A file of a newer schema: read as empty, never written over.
    bool newer = false;
    // The file as read: its keys this version does not know are kept.
    nlohmann::json document = nlohmann::json::object();
};

// "" and a text that is no JSON give none; a row without a title ID or a
// time is left out.
Carried parse(const std::string& text);
std::string text(const Carried& carried);

// Adds the rows of a game and account not there yet; one there stays, so the
// same backup twice changes nothing. How many were added.
size_t add(Carried& carried, const std::vector<Row>& rows);
// Takes the rows of `source` out. How many.
size_t remove(Carried& carried, const std::string& source);

// "<system's folder>/carried_play.json", read and written whole.
std::string file(const std::string& system_dir);
Carried load(const std::string& system_dir);
bool save(const std::string& system_dir, const Carried& carried, std::string* error = nullptr);

}   // namespace carried_play

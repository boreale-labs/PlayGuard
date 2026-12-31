// full_backup_flow — Backups › Full backup: everything PlayGuard knows saved
// in one file (util/full_backup), and such a file restored: read and checked
// whole, whose console made it, its accounts matched with the ones here, what
// would change, the parts to put back, the PIN, then a copy of the state
// before and the restore itself. The parental controls come last, through the
// settings backup's own list and gates (action/backup_flow).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "util/full_backup.hpp"

namespace full_backup_flow
{

// Behind the PIN, as it holds the family's play history. `done` once it is
// on the SD card or failed, on the UI thread.
void save_now(std::function<void()> done = nullptr);

void choose_and_restore(std::function<void()> refresh);

// The same backup, for a server rather than the SD card
// (action/server_backup_flow), which asked for the PIN.
// The file's bytes and what tells it from another (full_backup::make, which
// `parts` goes to): off the UI thread, which it asks. False with why.
bool make(std::string* bytes, std::string* print, std::vector<std::string>* parts, std::string* why);
// The parts a backup can hold, for a choice and for what a server is told:
// their ids, names for the middle of a sentence, and icons.
struct Kind
{
    std::string id, name, icon;
};
std::vector<Kind> kinds();
// What one holds, named in the person's language. Any thread.
struct Line
{
    std::string name;
    uint64_t bytes = 0;
};
std::vector<Line> contents(const std::string& bytes);
// One received, checked whole: null with why, in the person's language.
std::shared_ptr<const full_backup::Contents> read(const std::string& bytes, std::string* why);
// Then as from the SD card: whose, its accounts, what would change, the parts.
// `name`: what the history calls it. UI thread.
void restore(const full_backup::Contents& from, const std::string& name, std::function<void()> refresh);

}   // namespace full_backup_flow

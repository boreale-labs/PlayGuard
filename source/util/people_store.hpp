// people_store — who plays on the linked consoles, on the SD card:
//   nand/<system>/people.json   the table (boreale-link, sync_people.h,
//                               `schema` 1), written here behind the PIN, and
//                               by the agent when a linked console has a newer
//                               one;
//   nand/<system>/sync/peers/<console>/names.json
//                               a linked console's accounts, as the agent
//                               received them.
// people.json is read again before every write and rewritten over its own
// text, so the keys this version does not know stay. A newer schema is "no
// table", and never written over.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

#include "sync/sync_group.h"
#include "sync/sync_people.h"

namespace people_store
{

std::string file();                                    // nand_dir()/people.json
std::string names_file(const std::string& console);    // nand_dir()/sync/peers/<console>/names.json

struct Loaded
{
    SyncPeople  people{};   // cleared when there is no file, or an unusable one
    std::string raw;        // the file as read ("" none)
};
Loaded load();

// Writes `l.people` over the file it was read from. False, with `error`, when
// the SD card refused it or a later version wrote the file.
bool save(const Loaded& l, std::string* error = nullptr);

// A linked console's `names` document ("" none).
std::string names_text(const std::string& console);

// After a change of the group: nothing is kept of a console unlinked here, and
// the table goes with the group. A file of a newer version is left alone.
void prune(const SyncGroup& group);

}   // namespace people_store

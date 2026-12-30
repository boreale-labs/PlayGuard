// group_store — the consoles linked to this one, on the SD card:
//   nand/<system>/group.json            PlayGuard's list of members and the
//                                       group's settings (boreale-link,
//                                       sync_group.h, `schema` 1), written here
//                                       behind the PIN and read by the agent;
//   nand/<system>/sync/group_view.json  what the agent sees on the broker;
//   nand/<system>/sync/common.json      the play time the group shares today,
//                                       as the agent worked it out.
// group.json is read again before every write (the agent brings it in line
// with the other consoles while PlayGuard is closed) and rewritten over its
// own text, so the keys this version does not know stay. A newer schema is
// "no group", and never written over.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <string>

#include "sync/sync_group.h"

namespace group_store
{

std::string file();          // nand_dir()/group.json
std::string view_file();     // nand_dir()/sync/group_view.json
std::string common_file();   // nand_dir()/sync/common.json

struct Loaded
{
    SyncGroup   group{};   // cleared when there is no file, or an unusable one
    std::string raw;       // the file as read ("" none)
};
Loaded load();

// Writes `l.group` over the file it was read from; with no member left the
// file is removed (no group). False, with `error`, when the SD card refused
// it or a later version wrote the file.
bool save(const Loaded& l, std::string* error = nullptr);

// The agent's two documents, as text ("" none).
std::string view_text();
std::string common_text();

// This console has a link asked for or made: rules.json stays on for it, so
// that the agent can lower the day's limit as soon as the group has a quota,
// one set on another console included.
bool holds_rules();

// A link is confirmed (not only asked for): the group's play-time settings and
// extra time hold here.
bool shared();
// Called after every write of group.json: the agent is told to read it again.
void on_saved(std::function<void()> tell);

}   // namespace group_store

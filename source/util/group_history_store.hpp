// group_history_store — what the SD card holds of the linked consoles' play
// time, and how far back it is taken:
//   nand/<system>/group_history.json            the parent's choice per console
//                                               (boreale-link's
//                                               sync_group_activity.h), written
//                                               here behind the PIN, read by
//                                               the agent;
//   nand/<system>/sync/peers/<console>/         what the agent put away of each
//                                               linked console (read only).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <set>
#include <string>

#include "action/group_activity_logic.hpp"

namespace group_history_store
{

std::string file();                                  // nand_dir()/group_history.json
std::string peer_dir(const std::string& console);    // nand_dir()/sync/peers/<console>

// The file's text ("" none).
std::string text();
// `console` set to `back` from today on. False, with `error`, when the SD card
// refused it or a later version wrote the file.
bool choose(const std::string& console, group_activity::Back back, int64_t today, std::string* error = nullptr);
// After a change of the group: no choice is kept of a console not in `kept`.
void prune(const std::set<std::string>& kept);

// The agent's index of a linked console ("" none).
std::string index_text(const std::string& console);
// Fills `c` with what is kept of it: its names, its year files, today's and
// its index. `c.id` set. Any thread.
void read_peer(group_activity::Console& c, int64_t today);

}   // namespace group_history_store

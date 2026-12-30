// sim_group — the simulated agent's side of the linked consoles (the desktop
// build only): the other consoles of a pretend broker, and what the real
// agent does with them (boreale-link, agent/source/main.c): it reads
// group.json, brings it in line with their cards, and writes
// sync/group_view.json and sync/common.json for PlayGuard, with the agent's
// own code (sync_group, sync_time, sync_common).
//
// PLAYGUARD_SIM_GROUP lists the consoles, ';' between them, each
// "id|name|model|role[|minutes played today]":
//   seen     on the broker, in no group;
//   asks     it asks this console for a link, into its own group (2 h every day);
//   accepts  it accepts what this console asks: linked and online once asked;
//   away     the same, but offline since long: its offline buffer is set aside;
//   refuses  it refuses what this console asks;
//   ingroup  a member of the group of the console that `asks`, not linked to
//            this one yet.
// e.g. "1a2b3c4d|Lea's Switch 2|switch2|accepts|40;77aa01ff|Living room|oled|seen".
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

namespace sim_group
{

// Whether PLAYGUARD_SIM_GROUP names any console.
bool on();
// What the agent does when it reads group.json again (at its start, on a
// reload): settle, then the view and the common time.
void turn();

}   // namespace sim_group

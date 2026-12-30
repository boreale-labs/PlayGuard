// group_activity — the group's play time read for the Activity tab: the linked
// consoles and who plays (action/linked_flow), this console's figures
// (action/play_data) on the UI thread, then the dated history and what is kept
// of each linked console off it, put together by action/group_activity_logic.
// The last one read is kept; a console with no confirmed link has none.
// UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "action/group_activity_logic.hpp"

namespace group_activity
{

struct Person
{
    std::string name;
    Who who;
};

struct Data
{
    int64_t today = 0;
    std::vector<Console> consoles;   // this one first, then the linked ones
    std::vector<Person> persons;     // matched ones first, then accounts alone
    bool history_read = false;       // this console's dated history could be read
};

// Whether there is a group to show: a confirmed link (read at most every three
// seconds).
bool available();
// The last one read, nullptr before the first.
std::shared_ptr<const Data> latest();
// Reads it again unless a read runs; `done` after each, on the UI thread.
void fetch(std::function<void()> done);
// Forgotten after a change of the group.
void drop();

}   // namespace group_activity

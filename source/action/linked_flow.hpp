// linked_flow — the consoles linked to this one, as the screens use them:
// what group.json and the agent's two documents say now, and the changes a
// parent makes behind the PIN (ask for a link, accept or refuse one, unlink,
// the offline buffer, the part kept for a console that never comes online).
// The play-time settings themselves are not here: the group keeps them the
// same (boreale-link, sync_time), and what a day shares is its limit. The rules are boreale-link's
// (sync_group.h, sync_common.h) and action/linked_logic; the agent carries
// them out: it publishes this console's card, reads the others', and lowers
// the day's limit to what the group leaves. PlayGuard only writes group.json,
// keeps rules.json on for it, and asks the agent to read both again.
// UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "action/group_activity_logic.hpp"
#include "action/linked_logic.hpp"
#include "action/people_logic.hpp"

namespace linked_flow
{

// At start: every write of group.json and of rules.json asks the agent to read
// them again, so that a change reaches the linked consoles at once.
void watch();

struct Status
{
    bool agent = false;      // the Boréale agent is installed or runs: it holds the group
    bool link = false;       // the link with the broker is on
    bool online = false;     // and up now
    bool newer = false;      // group.json is a newer version's: shown, never changed
    bool view_ok = false;    // the agent wrote what it sees
    SyncGroup group{};       // group.json (cleared: none)
    std::string self;        // this console's id on the broker ("" not known yet)
    std::vector<linked_logic::Console> consoles;
    linked_logic::Common common;
    linked_logic::Today  today;
    size_t linked = 0;
    uint32_t time_rev = 0;   // the settings this console tells (0: not known)
};
Status status();
// The same, read at most every three seconds: for a menu's line, read again
// with each refresh of its tab. A change made here drops it.
const Status& recent();

// A console as a line names it: its name, else "Console ··4d".
std::string name_of(const linked_logic::Console& c);
// The same for a console id, from what the agent sees; "" when `id` is none.
std::string name_of_id(const std::string& id);
// Its model in words ("Switch 2"), "" when not known.
std::string model_of(const linked_logic::Console& c);

// The group in a few words, for a menu's line: "2 consoles · 2 h a day",
// "1 request", "" with nothing to say.
std::string summary(const Status& st, bool* todo = nullptr);
// The group's time today, for the play timer: "Shared limit: 2 h, 40 min of it
// played on another console"; "" without a quota.
std::string today_line(const Status& st);
// For the play timer, linked: "Same settings on 2 consoles · 2 h".
std::string group_line(const Status& st);
// The same in a few words, for a line's value: "2 h, 40 min of it elsewhere".
std::string today_short(const Status& st);

// Each asks what it must (read-only mode, the PIN), writes group.json, keeps
// rules.json on, records the change in the history, tells the agent and says
// the outcome; `done` runs after, whatever it was.
void ask(const linked_logic::Console& c, std::function<void()> done);
void accept(const linked_logic::Console& c, std::function<void()> done);
// Refuses a request, takes one back, or unlinks.
void leave(const linked_logic::Console& c, std::function<void()> done);
// The group's settings, each a new revision the other consoles take.
void set_offline_cap(uint16_t minutes, std::function<void()> done);
void set_reserved(uint16_t minutes, std::function<void()> done);
// Two consoles changed the settings at once (the common time says
// `conflict`): this console's are saved again, as a newer revision all take.
void save_again(std::function<void()> done);

// How far back a linked console's play time is taken (group_history.json),
// what the agent has of it, and today's day number.
struct History
{
    group_activity::Choice   choice;
    group_activity::Progress progress;
    int64_t                  today = 0;
};
History history(const std::string& console);
// Takes `back` of `c`'s play time from now on: the PIN, the file, the history
// and the toast. What it would erase is asked first by the screen.
void set_history(const linked_logic::Console& c, group_activity::Back back, std::function<void()> done);
// The choice in words: "Recent days", "From 30 Nov", "Everything"…
std::string back_words(const group_activity::Choice& c);

// Who plays on the group's consoles (boreale-link's people.json).
struct People
{
    bool shown = false;      // at least one console is linked
    bool newer = false;      // people.json is a newer version's: shown, never changed
    std::string self;
    std::map<std::string, std::string> consoles;   // the linked ones' names, by id
    std::vector<std::string> waiting;              // linked consoles whose accounts are not received yet
    people_logic::View view;
    std::vector<people_logic::Proposal> proposals;
};
People people(const Status& st);

// A change of who plays, like the group's: `change` edits the table read again
// (false: nothing to do); `said` goes to the history and the toast.
void change_people(const std::function<bool(SyncPeople&, const people_logic::NewId&)>& change, const std::string& said,
                   std::function<void()> done);

}   // namespace linked_flow

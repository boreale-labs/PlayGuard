// folders_takeover — PlayGuard's files follow it from sd:/config/playguard/
// to sd:/config/boreale/playguard/: the order of the steps (the agent put in
// place first, then the folder moved, boreale-kit's util/app_rename, then the
// agent started), and what the HOME menu shortcuts made before still need at
// the old places until they are made again. No console call: the agent is the
// caller's (action/folders_flow). Host-tested (tests/folders_takeover).
//
// Goes at the first release after PlayGuard 1.6.0 (workbench
// plans/playguard/suivi.md).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <string>
#include <vector>

#include "util/app_rename.hpp"

namespace folders_takeover
{

// Whether what the agent reads is still in `from` and not in `to` (the same
// files as boreale-link's agent_home: it waits while this is true), or `to`
// is not there at all.
bool pending(const std::string& from, const std::string& to);

// Whether `from` holds more than what a gate made before keeps there.
bool has_more(const std::string& from);

struct Agent
{
    // The old one stopped and the carried one put in place, not started.
    // False when the old one could not be stopped: nothing is moved then.
    std::function<bool()> replace;
    // After the move: started again, keeping the carried one (`moved`), or
    // the one before put back (the folder stayed where it was). Called only
    // when pending() said so: it finishes what a cut left.
    std::function<void(bool moved)> settle;
};

// The agent, then the folder (app_rename::relocate(), which keeps to the
// earlier one for this run when the card would not move it). `from` and `to`
// are relocate()'s: paths::earlier_data_dir_of and data_dir_of(APP_ID).
app_rename::Report carry(const std::string& from, const std::string& to, const Agent& agent);

// What shortcuts made before still start from the old places.
struct Old
{
    std::vector<std::string> gates;   // file names in the earlier data folder ("gate-….nro")
    bool                     nro = false;   // PlayGuard's .nro at an earlier place
    bool                     unknown = false;   // a list that cannot be read: nothing is removed
};
// From nand/<key>/forwarders.json of every system on the card.
Old still_used(const std::string& data_dir);

// Keeps in `from` what the gates still started from there need (the gate, its
// hours without access, its pause), takes their log into `to`, and removes
// those copies, and the folder once empty, when nothing starts them any more.
// Returns how many files were copied or removed.
size_t keep_gates(const std::string& from, const std::string& to, const Old& old);

// What a shortcut made before starts must be this build: the earlier .nro of
// an install by hand (the zip extracted beside it) is still the release
// before, which would start on an emptied folder. Writes `self` (the running
// .nro, at its new place) over every earlier one of ours that is not newer,
// or at the usual earlier place when none is left: started there, it hands
// over to the new one (util/app_nro take()). Returns the files written.
size_t hand_over(const std::string& sd_root, const std::string& self, const std::string& version);

// The full paths of the icons folder kept by every system (forwarders.json,
// game_covers.json and the settings backups) named where the folder is now.
// Returns the files rewritten.
size_t rewrite_icons(const std::string& data_dir);

}   // namespace folders_takeover

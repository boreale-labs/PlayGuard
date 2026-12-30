// rules_store — nand/<system>/rules.json on the SD card: read and written
// whole through util/rules_file (which keeps the keys it does not know), for
// the screens that set the play timer's local rules (the weekly budget now) and
// the orders from Home Assistant taken while PlayGuard is open. With it, the
// agent's record of the limits the rules lowered (sync/rules_state.txt).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "util/rules_file.hpp"

namespace rules_store
{

std::string file();   // nand_dir()/rules.json

// What the file holds: `valid` false when there is none or it is unusable
// (`newer` says a later version wrote it).
rules_file::Rules load();

// Writes `r` over the file it was read from. False, with `error`, when the SD
// card refused it or a later version wrote the file (never written over).
bool save(const rules_file::Rules& r, std::string* error = nullptr);

// nand/<system>/sync/rules_state.txt: the days whose limit is below the week
// the parent set because of the rules. The agent raises only those again, so a
// day PlayGuard lowers for a rule is added to it: else the day would stay low
// once the rule allows more. Minutes, 1440 or more = no limit, Sunday first.
std::string state_file();
// The console now holds `held` on the days of `set` (bit 0 = Sunday) for the
// rules `r`. False, with `error`, when it could not be written.
bool record_held(const rules_file::Rules& r, const uint16_t held[7], uint8_t set, std::string* error = nullptr);
// The days of `week` (what the console holds) that the rules lowered and
// nothing changed since, as bits.
uint8_t lowered(const uint16_t week[7]);

// Records `value` as the limit the rules themselves wrote on weekday `wd`,
// above the week the parent set (the group's extra time): the agent then
// takes it back once the day is over, even with the rules off (as it does for
// its own, sync_rules_wrote). False, with `error`, when it could not be.
bool record_raised(const rules_file::Rules& r, int wd, uint16_t value, std::string* error = nullptr);

// Called after every write of rules.json: the agent is told to read it again.
void on_saved(std::function<void()> tell);
// For a writer that does not go through save() (the pauses).
void saved();

}   // namespace rules_store

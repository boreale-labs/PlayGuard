// settings_facts — what action/settings_rules is asked with, read from the
// console, config.json and the SD card. A screen fills the part it needs and
// leaves the rest at its default, which hides nothing. UI thread.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include "action/settings_rules.hpp"
#include "util/pctl_ops_c.hpp"

namespace settings_facts
{

// The play timer as `pt` was read, "Block all games", the pauses, the advanced actions.
void timer(settings_rules::Facts& f, const PtState& pt);
// The PIN, "Protect PlayGuard" and the phone app, as `s` was read.
void controls(settings_rules::Facts& f, const PctlStatus& s);
// The link's settings.
void link(settings_rules::Facts& f, const SyncConf& conf);
// The Boréale agent, from the SD card.
void agent(settings_rules::Facts& f);

// Whether this console's model has `s` (what depends on the model alone).
bool on_this_model(settings_rules::Setting s);

}   // namespace settings_facts

// sim_lantern — a made-up Lantern server for the simulators
// (PLAYGUARD_SIM_LANTERN; always there in the web one, which has no network):
// found on the network, signed in to with a code it approves by itself, and
// keeping PlayGuard's encrypted backups, with messages when asked
// (sim_lantern_messages) and what the console shares (sim_lantern_telemetry).
// A Transport of the SDK's in the place of the real one: nothing leaves the process, and what it is sent stays
// in <data folder>/sim_lantern/ from one run to the next.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <vector>

#include "lantern_kit/discovery.hpp"

namespace sim_lantern
{

// Whether it stands for the network: set on the desktop, or in a browser.
bool available();
// In the kit's client, before its first use; nothing when it is not available.
void install();
// What answers on its network: itself, unless it is "down".
std::vector<lantern_kit::Found> found();

}   // namespace sim_lantern

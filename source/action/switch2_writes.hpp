// switch2_writes — what PlayGuard may change on a Switch 2 once read-only
// mode is turned off there (developer mode, after a confirmation): the
// parental-control settings, each write asked for by the parent. Never tried
// on that console, so what has no proven role there stays refused (unlinking,
// the clock, forwarders, removing games; the PIN and deleting everything until
// PIN_PROVEN), and nothing is written on its own.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include "util/pctl_ops_c.hpp"

namespace switch2_writes
{

// Creating the PIN (1203, pctl_set_pin_code) and deleting every parental
// control, the way back, on a Switch 2. To be set once the console probe's
// trials T40 (the PIN set and put back) and T41 (the rescue) have passed there.
constexpr bool PIN_PROVEN = false;

// PIN_PROVEN, or PLAYGUARD_SIM_SWITCH2_PIN in the simulator.
bool pin_open();

// True, after saying so, when this console is a Switch 2: for the actions
// that stay refused there. Asked after ui::refuse_read_only().
bool refuse();

// The restriction writes, as pctl_ops makes them. On a Switch 2 the value is
// read back after the write: NXM_RC_NOT_APPLIED when the console does not
// report it. Elsewhere, the write alone.
Result set_safety_level(u32 level);
Result set_rating_org(u32 org);
Result set_custom_settings(const PctlCustomSettings* s);
Result set_stereo_vision_restricted(bool restricted);

}   // namespace switch2_writes

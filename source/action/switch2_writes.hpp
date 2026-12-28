// switch2_writes — what PlayGuard may change on a Switch 2 once read-only
// mode is turned off there (developer mode, after a confirmation): the
// parental-control settings and their deletion, each write asked for by the
// parent. What has no proven role there stays refused (unlinking, the clock,
// forwarders, removing games), and nothing is written on its own. The PIN is set
// by the parent on the console's own screen.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include "util/pctl_ops_c.hpp"

namespace switch2_writes
{

// True, after saying so, when this console is a Switch 2: for the actions
// that stay refused there. Asked after ui::refuse_read_only().
bool refuse();

// The PIN screen and the restriction writes, as pctl_ops makes them. On a Switch 2 the value is
// read back after the write: NXM_RC_NOT_APPLIED when the console does not
// report it. Elsewhere, the write alone.
Result set_pin();   // NXM_RC_CANCELLED when the screen was left
Result delete_all();   // PIN and every restriction: read back with no PIN left
Result set_safety_level(u32 level);
Result set_rating_org(u32 org);
Result set_custom_settings(const PctlCustomSettings* s);
Result set_stereo_vision_restricted(bool restricted);

}   // namespace switch2_writes

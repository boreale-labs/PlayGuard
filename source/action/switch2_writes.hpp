// switch2_writes — the parental-control writes, read back on a Switch 2: the
// console there has no tested record of them beyond one probe run, so a write
// it does not report is said to have failed. What no write was proven for stays
// refused there (unlinking, the clock, removing games); Atmosphère's own
// (forwarders, the recovery module) is not offered.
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

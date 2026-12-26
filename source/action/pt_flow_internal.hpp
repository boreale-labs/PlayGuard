// pt_flow_internal — what the pt_flow*.cpp files share and nothing else
// uses: the record of an unlock, which every unlock writes first (config
// relock_pending, pt_flow_unlock.cpp), and the records of extra time and of a
// planned bonus (config extra_*, bonus_*, pt_flow_extra.cpp), which
// pt_flow_restore.cpp reads and clears.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include "action/pt_logic.hpp"

namespace pt_flow
{

// False when the record could not be saved to the SD card. Setting it waits
// for the write: it must be on the card before the unlock it is for.
bool set_relock_pending(bool on);

// After an unlock attempt that failed: drop the record only when the console
// reads back as locked (the unlock may have gone through and its lock failed).
void settle_failed_unlock();

// The unlock around a change PlayGuard makes by itself (nobody asked, no
// dialog): recorded first, so that a stop before own_relock locks again at the
// next start. Nothing to do while the timer does not count (`unlocked` false).
// A failure leaves the console locked: NXM_RC_NOT_SAVED when the record could
// not be saved, else the unlock's.
Result own_unlock(const PtState& pt, bool* unlocked);
// Locked again whatever the "lock again automatically" preference says: that
// unlock was never the user's. `unlocked`: own_unlock's.
Result own_relock(bool unlocked);

// The records of extra time today and of extra time planned for a later day,
// as config holds them; clearing one saves config.
pt_logic::ExtraRecord extra_record();
void                  clear_extra_record();
void                  set_extra_record(const pt_logic::ExtraRecord& rec);
pt_logic::BonusRecord bonus_record();
void                  clear_bonus_record();
// The parent gave the weekdays of `set` the limits `days`: a record that could
// no longer be told from them is dropped (pt_logic::same_as_given).
void                  days_given(const uint16_t days[7], uint8_t set);
// Those limits are undone, and the console goes back to `days`: the extra time
// of today that days_given dropped is in them again, so is its record.
void                  days_undone(const uint16_t days[7], uint8_t set);

}   // namespace pt_flow

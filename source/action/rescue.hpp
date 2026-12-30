// rescue — the app side of the "last chance" (core/rescue.h): at start-up it
// picks up the report the playguard-rescue sysmodule leaves after it acted on
// a RESCUE file, so PlayGuard can tell the parent what happened and let them
// finish (show / reset the PIN, delete everything). RescueActivity shows it.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <optional>
#include <string>

#include "action/component_logic.hpp"
#include "util/component.hpp"

extern "C" {
#include "core/rescue.h"
}

namespace rescue
{

// The report left on the SD card, read and then removed (it is shown once).
// None when there is no report or it is damaged (data_notice then tells the
// parent at start-up). Reading it records a "rescue" entry in the change history.
// *proof gets its proof (core/rescue.h), present only when it answers the
// challenge on the card (RESCUE_NONCE_NAME). Called at every start, which
// replaces the challenge: a report answers the one of the start before it.
std::optional<RescueReport> take(RescueProof* proof);

// Whether the console confirms `report` (rescue_report_confirmed, from a
// fresh read of 1206 and 1006). An unlock also needs `proof`, its MAC checked
// with the stored PIN and the console's secret (pctl_pin_hmac): a console a
// parent left temporarily unlocked confirms a report written by hand just as
// well, and only the sysmodule makes the proof, so a report that has one
// shows it is installed too. Anything else (no PIN left) needs the sysmodule on the SD card
// (installed()). False when a read fails.
// *old_module, when given, says why an unlock is not confirmed: the console
// agrees, but the report has no proof that checks and the module installed
// is outdated(): one from before the proof (it writes none, at every RESCUE)
// or from before the console's secret (its proof never checks).
bool confirmed(const RescueReport& report, const RescueProof& proof, bool* old_module = nullptr);

// Whether the sysmodule is on the SD card
// (atmosphere/contents/4200000000505247/exefs.nsp): while it is, anyone who
// can edit the card can unlock or wipe the parental controls at boot.
bool installed();

// The module's sheet for the Components screen (action/components_setup): where
// its releases are, the format of proof this PlayGuard checks.
component::Component component();

// Whether the module on the SD card is behind the one this build carries (or does
// not say what it is): the Components screen offers this one.
bool outdated();
// The version of the installed module (its version.txt): "" when it is not known.
std::string installed_version();

// A change of the module takes effect at the next start of the console, which runs
// the one before until then (*active: its version, "" when not known): from
// changed() until the new module has run (it removes RESCUE_RESTART_PATH at boot).
bool restart_pending(std::string* active = nullptr);
// The file and commit of that one (both "" when not known), to tell it from
// another of the same number.
component_logic::Shown active_build();
// The Components screen changed it: "installed", "updated" or "removed".
void changed(const std::string& what);

// At start-up: restart_pending(), with the file of the versions before cleaned up
// (reads the SD card: on a task of its own), then the controller's light (UI thread).
bool scan_restart();
void at_start(bool restart_needed);

}   // namespace rescue

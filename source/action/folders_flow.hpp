// folders_flow — the takeover of PlayGuard's old places at start-up, with the
// console: the agent (a sysmodule, or a kaiHEN plugin on a Switch 2) replaced
// by the carried one around the move of config/playguard
// (util/folders_takeover), then the .nro copied to switch/boreale/
// (boreale-kit's util/app_nro). Goes at the first release after PlayGuard
// 1.6.0 (workbench plans/playguard/suivi.md).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>

namespace folders_flow
{

// Before anything reads or writes the data folder. False when a file it needs
// could not be moved: stop_screen(), and nothing may be written.
[[nodiscard]] bool take_data();
// The folder could not be moved this run: the earlier one is in use.
bool waiting();
// Says it and runs until the person leaves (Aurore is started for it).
void stop_screen();
// The lines of the takeover, once the session journal is open.
void log_data();
// The .nro to switch/boreale/: true when that one was started, and this one
// must quit.
[[nodiscard]] bool take_nro();
// Once the system's folder is known: what the shortcuts made before still
// need at the old places is kept there, and the rest removed.
void tidy_old_places();
// The migration step: the icon paths kept, and the recovery module, which
// reads its request from the data folder, replaced by the carried one.
size_t finish();

}   // namespace folders_flow

// switch2_agent — Connections › Components on a Switch 2: the agent as a
// kaiHEN plugin (util/hen_plugin), installed from the copy the app carries,
// started and stopped through kaiHEN (util/hen), removed. It never starts
// with the console. It may change the console only when PlayGuard may
// (nro_state.txt: read-only unless the developer mode turned that off).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

namespace switch2_agent
{

// Its state in a few words, for the menu's line.
std::string summary();
// Its screen.
void open();
// kaiHEN's release and whose it is ("20261219.1 (Sean)"), "—" when unknown.
std::string hen_release();

}   // namespace switch2_agent

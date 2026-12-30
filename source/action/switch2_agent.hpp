// switch2_agent — Connections › Components on a Switch 2: the agent as a
// kaiHEN plugin (util/hen_plugin), installed from the copy the app carries,
// started and stopped through kaiHEN (util/hen), removed. It never starts
// with the console, and is not started under a kaiHEN older than 1.0.0: the
// screen says to update it, or to restart the console. It may change the console only when PlayGuard may
// (nro_state.txt: read-only unless the developer mode turned that off).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

namespace switch2_agent
{

// Its state in a few words, for the menu's line.
std::string summary();
// Whether kaiHEN has to be updated, or the console restarted, before it starts.
bool kaihen_todo();
// Its screen.
void open();
// Writes the words of its cards on the screen, in the console's language.
void write_card_words();
// kaiHEN's release and whose it is ("1.0.0 · unknown fork"), "—" when unknown.
std::string hen_release();

}   // namespace switch2_agent

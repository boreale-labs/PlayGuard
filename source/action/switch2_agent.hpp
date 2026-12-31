// switch2_agent — PlayGuard's part of the agent on a Switch 2, where it is a
// kaiHEN plugin: the screen is the kit's (action/agent_plugin_flow), the same
// in every app that carries the plugin. PlayGuard gives it kaiHEN's release
// and its own lines: the cards the plugin puts on the screen. It may change
// the console only when PlayGuard may (nro_state.txt: read-only unless the
// developer mode turned that off), the PIN and the history being those of
// action/components_setup.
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
// Whether the plugin is on the card.
bool installed();
void open();
// Writes the words of its cards on the screen, in the console's language.
void write_card_words();
// kaiHEN's release and whose it is ("1.0.0 · unknown fork"), "—" when unknown.
std::string hen_release();

}   // namespace switch2_agent

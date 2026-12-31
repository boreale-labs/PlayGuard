// components_setup — what PlayGuard gives boreale-kit's Components screen
// (action/component_flow): the list of what is updated apart from the app (the
// Boréale agent, the recovery module, the console probe in developer mode) and,
// for the agent, the link's hand-over, the change history, the PIN and its own
// way to make it leave and to see it answer (pg:agent). The screens, the check
// of the releases, the notices of the bell, the download and the way back are
// the kit's, the same in every Boréale app.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

namespace components_setup
{

// Hands the list over, in the current language: at start-up, and again each time
// the Connections tab is built (the language changed). Before any component_flow call.
void install();

// Where the agent is installed: the Components screen, or on a Switch 2 the
// kaiHEN plugin's screen.
void open_agent();

}   // namespace components_setup

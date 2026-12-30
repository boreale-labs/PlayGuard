// server_sharing_flow — what PlayGuard tells its Lantern server of this
// console, once a parent agreed to it: the kit's question and setting
// (action/sharing_flow) given what PlayGuard reads, the system and the minutes
// played by week (util/console_telemetry), and the messages seen. The apps and
// the homebrews are another app's to say.
//
// The PIN before a yes, never to refuse nor to stop. Nothing is sent while a
// game is open. UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include "lantern_kit/servers.hpp"

namespace aurore
{
class Activity;
}

namespace server_sharing_flow
{

// Once at start-up, before any server is called: says to the kit what this app
// reads, for a server that requires choices before it gives a code.
void install();
// Once PlayGuard is started, over its `main` screen: the question, when the
// server asks for something new.
void start(aurore::Activity* main);
// The main screen's minute, and each time it is back on top: the document of
// the day, in the background, when one is due and the play data is read.
void tick();

// Just signed in to `server`: the same question, over what is there.
void ask(const lantern_kit::Server& server);
// The setting: what is on, to change or stop.
void open();

}   // namespace server_sharing_flow

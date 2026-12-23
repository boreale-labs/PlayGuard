// server_messages_flow — the messages of PlayGuard's Lantern server
// (action/lantern_server_flow): read as the app opens and every few minutes,
// told of by the kit's message_flow (a poster, a banner on the main screen, a
// toast) and by the bell, and their conversation, from History.
//
// Nothing of them ever comes over a screen of the parental controls, a PIN
// asked for, the child's screen or a game: only over the main screen, on a tab
// that sets none of these. What is held back shows once that screen is there.
//
// UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <string>

namespace server_messages_flow
{

// The main screen's last start-up step: the first look, the only one a poster
// may come of.
void start();
// Its minute, and each time it is back on top: a look when one is due, and
// what was held back.
void tick();

// Whether History has a line for them: the server has messages, for this
// console or once it signs in again.
bool shown();
// What that line says: how many are to read, or that signing in again is needed.
std::string detail();
// Reads them if nothing was read yet; `changed` once it was.
void look(std::function<void()> changed);
// The conversation, behind the PIN. `changed`: after signing in again there.
void open(std::function<void()> changed);

// Signed in again, or another server, or none: all of it is read afresh, and
// what was seen and not said is erased.
void forget();

}   // namespace server_messages_flow

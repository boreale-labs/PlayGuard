// message_links — what the messages of a Lantern server
// (action/server_messages_flow, the kit's) need of PlayGuard: which server is
// its own, what a message's button opens, the PIN before anything of them, and
// the screens none may come over.
//
// UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <string>

namespace message_links
{

// The main screen's last start-up step: the first look.
void start();

// History's line: whether the server has messages, how many are to read or
// that signing in again is needed, and their conversation.
bool        shown();
std::string detail();
void        look(std::function<void()> changed);
void        open(std::function<void()> changed);

}   // namespace message_links

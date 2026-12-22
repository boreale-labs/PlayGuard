// game_sessions_flow — one game's sessions (util/game_sessions) read from the
// console's whole play log, off the UI thread and a piece at a time: the
// screen that asks is up meanwhile, is told how far it got, and stops the
// reading by closing. The log is only read. UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "action/play_data.hpp"
#include "util/game_sessions.hpp"

namespace game_sessions_flow
{

// Reads the sessions of `id` (and of every title a homebrew is shown for)
// played by `account`, "" everyone. With an account, nobody else's are read
// nor said; a homebrew given to it (action/homebrews) is its play.
// `on_progress` gets a percentage, `on_done` the outcome (null when `rc` says
// why); neither runs once `alive` is gone.
void read(uint64_t id, const play_data::Key& account, const std::shared_ptr<bool>& alive, std::function<void(int percent)> on_progress,
          std::function<void(Result rc, std::shared_ptr<const game_sessions::Sessions>)> on_done);

// Whose a session is, as every account's screen says it: the accounts'
// nicknames, else the one a homebrew was given to, else nobody's.
std::string who(const game_sessions::Session& session, uint64_t id);

}   // namespace game_sessions_flow

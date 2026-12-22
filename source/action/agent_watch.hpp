// agent_watch — the Boréale agent that was on the SD card and is not there any
// more, though nobody removed it from PlayGuard: extracting Atmosphère's files
// again can take it away, and the remote link then stops as soon as PlayGuard
// closes, with nothing to say why. The bell tells it (action/notices_sources).
// config.json keeps the last day it was seen (agent_seen), forgotten when it is
// removed from PlayGuard (action/components_setup). UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

namespace agent_watch
{

struct Reading
{
    std::string seen;           // the last day the agent was there, to keep ("" never)
    bool        gone = false;   // it was there on `seen`, and is not
};

// Looks at the SD card. `seen`: what was kept, `today`: "YYYY-MM-DD". The log
// says what was found once, then only when it changes.
Reading read(const std::string& seen, const std::string& today);

}   // namespace agent_watch

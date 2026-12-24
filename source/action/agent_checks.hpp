// agent_checks — what the Boréale agent looks up by itself, PlayGuard closed
// (agent.conf): newer versions, the clock against a time server. Lines of the
// Components screen, under the agent (boreale-kit's component_flow::set_more).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include "action/component_flow.hpp"

namespace agent_checks
{

// Its lines, as the SD card says now; none without the agent, which makes them.
// Every change goes through the PIN check of a console change: they let the
// agent reach the network.
component_flow::More more();

}   // namespace agent_checks

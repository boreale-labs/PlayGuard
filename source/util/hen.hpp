// hen — what PlayGuard asks kaiHEN (Switch 2) about a plugin: whether it runs,
// starting and stopping it, a session with the service it publishes. On the
// console through RO's ldr:ro session, which hbloader passes to the NRO
// (hen_nx.cpp); simulated on the desktop (source/sim/sim_hen.cpp,
// PLAYGUARD_SIM_HEN="running", "stopped" or "old").
// UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

#include "util/pctl_ops_c.hpp"

#ifdef __SWITCH__
#include <switch.h>
#endif

namespace hen
{

enum class Run
{
    Yes,
    No,
    TooOld,        // a kaiHEN that does not say (before 20261219)
    Unreachable,   // no kaiHEN session: not started from hbmenu
};
Run running(const std::string& name);

// Starts or stops /kaihen/plugins/<name>/<name>.nso. Returns once kaiHEN has
// taken the request: action_done() follows it.
Result start(const std::string& name);
Result stop(const std::string& name);
// False while kaiHEN is still at it; then *out says how it ended.
bool action_done(Result* out);

#ifdef __SWITCH__
// Whether `name` publishes a service (it runs and takes sessions), and one.
bool   published(const std::string& name);
Result open(const std::string& name, Service* out);
#endif

}   // namespace hen

// The desktop build's kaiHEN (util/hen.hpp): PLAYGUARD_SIM_HEN says what it
// answers for the agent's plugin ("running", "stopped" or "old"; unset: no
// kaiHEN). Starting and stopping change that answer.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#ifndef __SWITCH__
#include <cstring>

#include <aurore.hpp>

#include "core/sim_env.h"
#include "util/hen.hpp"

namespace hen
{

namespace
{
int s_running = -1;   // -1: not asked for yet, the variable says
}

Run running(const std::string&)
{
    const char* v = sim_env("PLAYGUARD_SIM_HEN");
    if (!v) return Run::Unreachable;
    if (!std::strcmp(v, "old")) return Run::TooOld;
    if (s_running < 0) s_running = !std::strcmp(v, "running");
    return s_running ? Run::Yes : Run::No;
}

Result start(const std::string& name)
{
    aurore::Logger::info("sim hen: start {}", name);
    s_running = 1;
    return 0;
}

Result stop(const std::string& name)
{
    aurore::Logger::info("sim hen: stop {}", name);
    s_running = 0;
    return 0;
}

bool action_done(Result* out)
{
    *out = 0;
    return true;
}

}   // namespace hen
#endif

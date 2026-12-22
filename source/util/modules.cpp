// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/modules.hpp"

namespace modules
{

const std::vector<Module>& all()
{
    static const std::vector<Module> list = {
        { { "rescue", 0x4200000000505247ULL, false, "PlayGuard rescue" }, Id::Rescue },
        { { "agent", sysmodule::AGENT_TID, true, "Boreale Link" }, Id::Agent },
    };
    return list;
}

const Module& get(Id id)
{
    for (const auto& m : all())
        if (m.id == id) return m;
    return all().front();
}

}   // namespace modules

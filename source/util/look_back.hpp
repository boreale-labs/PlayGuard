// look_back — Preferences › Seasonal decor and Appearance for a build that
// knows them only as two keys of config.json ("festive", "appearance", up to
// 1.4.0): written back as those when PlayGuard goes back to the previous
// build, out of "look_extra" where boreale-kit now keeps them
// (util/look_extra). This version, back in turn, takes them over again from
// the keys. Goes with that takeover, in the second release of PlayGuard after
// the first one that writes look_extra.
// Plain C++ for the host tests (tests/look_back).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <string>

#include <aurore/extern/nlohmann/json.hpp>

namespace look_back
{

// The two settings of `config` (the object of config.json) moved back to
// their keys; how many were in look_extra. Nothing when a newer version wrote
// look_extra, or when there is none.
size_t put(nlohmann::json& config);

// The same on `file`. Nothing for a file missing, unreadable or of a newer
// schema than `schema`; 0 as well when it could not be written (logged).
size_t file(const std::string& file, int schema);

}   // namespace look_back

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
// A file that is there but could not be read is not a file that is missing:
// reading it as "none" and writing the defaults back would erase it.
#pragma once

#include <string>

#include "util/paths.hpp"

namespace unreadable
{

// `path` (or its .tmp) is there and its content could not be read.
inline bool file(const std::string& path)
{
    std::string text;
    return paths::exists_or_pending(path) && !paths::read_file(path, text);
}

}   // namespace unreadable

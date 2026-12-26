// choices_file — reading a file of the user's choices (the names and pictures
// given to games, the homebrews given to an account) whose next change writes
// it again whole: one that is damaged, or that the card would not read, is put
// aside as "<file>.bad" first, never written over with what little was read.
// `T` is what `parse` makes of the text: `damaged` when it could make nothing
// of it, `newer` when it must be left alone. Plain C++, host-tested
// (tests/game_names).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

#include "util/klog.hpp"
#include "util/paths.hpp"

namespace choices_file
{

template <class T> T read(const std::string& path, T (*parse)(const std::string&))
{
    std::string text;
    const bool got = paths::read_file(path, text);
    T out = got ? parse(text) : T{};
    if (!out.damaged && (got || !paths::exists_or_pending(path))) return out;
    if (paths::put_aside(path)) {
        klog::warn("choices", "{} is damaged: put aside as .bad, a new one starts", path);
    } else {
        klog::error("choices", "{} is damaged and could not be put aside: left as it is", path);
        out.newer = true;   // as a newer version's: not written over
    }
    return out;
}

}   // namespace choices_file

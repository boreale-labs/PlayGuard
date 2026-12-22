// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/agent_watch.hpp"

#include <aurore.hpp>
#include <sys/stat.h>

#include "util/modules.hpp"
#include "util/paths.hpp"

namespace agent_watch
{

namespace
{
enum class Found
{
    Unread,
    Absent,   // not there, nor known to have been
    Present,
    Gone,
};
Found s_last = Found::Unread;   // what the log said last

void log_change(Found now, const std::string& seen)
{
    if (now == s_last) return;
    switch (now) {
        case Found::Gone:
            aurore::Logger::warning("agent: gone from the SD card without being removed here, last seen there on {}", seen);
            break;
        case Found::Present:
            aurore::Logger::info("agent: {} on the SD card", s_last == Found::Gone ? "is back" : "is");
            break;
        default: aurore::Logger::info("agent: not on the SD card"); break;
    }
    s_last = now;
}
}   // namespace

Reading read(const std::string& seen, const std::string& today)
{
    // Its file only: sysmodule::state() also hashes it, too much for each of the bell's readings.
    const std::string path = modules::dir(paths::sd_root(), modules::get(modules::Id::Agent)) + "/exefs.nsp";
    struct stat st;
    const bool present = stat(path.c_str(), &st) == 0;
    aurore::Logger::verbose("agent: {} {}, last seen '{}'", path, present ? "found" : "absent", seen);

    Reading out;
    out.seen = present ? today : seen;
    out.gone = !present && !seen.empty();
    log_change(present ? Found::Present : out.gone ? Found::Gone : Found::Absent, seen);
    return out;
}

}   // namespace agent_watch

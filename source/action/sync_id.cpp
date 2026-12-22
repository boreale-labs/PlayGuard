// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/sync_id.hpp"

#include <aurore.hpp>

#include "core/console_author.h"
#include "util/sync_files.hpp"

namespace sync_id
{

namespace
{
uint8_t s_author[CONSOLE_AUTHOR_SIZE];
bool s_read = false;
unsigned s_fails = 0;
}   // namespace

bool settled()
{
    return s_read;
}

const char* resolve(SyncConf& c)
{
    if (!s_read) {
        unsigned rc = 0;
        s_read = console_author_read(s_author, &rc);
        if (!s_read) {
            ++s_fails;
            if (s_fails == 1) aurore::Logger::warning("sync: the author id cannot be read (set:sys, rc 0x{:X}): the stored console id stays", rc);
            else aurore::Logger::debug("sync: the author id cannot be read (rc 0x{:X}, try {})", rc, s_fails);
        }
    }
    const char* source = sync_files::apply_console_id(c, s_read ? s_author : nullptr);
    aurore::Logger::verbose("sync: console id from {}, {}", source, c.former_console_id[0] ? "it replaces the stored one" : "no former one");
    return source;
}

}   // namespace sync_id

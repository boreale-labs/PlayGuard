// The desktop build's console_author_read: the simulated console has no
// readable author id, so its console id stays the stored one (as on a
// console whose set:sys cannot be read).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include <string.h>

#include "../core/console_author.h"

bool console_author_read(uint8_t out[CONSOLE_AUTHOR_SIZE], unsigned *rc)
{
    memset(out, 0, CONSOLE_AUTHOR_SIZE);
    if (rc) *rc = 2;
    return false;
}

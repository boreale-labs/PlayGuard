// console_author: see console_author.h.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "console_author.h"

#include <string.h>
#include <switch.h>

bool console_author_read(uint8_t out[CONSOLE_AUTHOR_SIZE], unsigned *rc)
{
    memset(out, 0, CONSOLE_AUTHOR_SIZE);
    Result r = setsysInitialize();
    if (R_SUCCEEDED(r)) {
        Uuid id;
        r = setsysGetMiiAuthorId(&id);
        setsysExit();
        if (R_SUCCEEDED(r)) memcpy(out, id.uuid, CONSOLE_AUTHOR_SIZE);
        memset(&id, 0, sizeof(id));
    }
    if (rc) *rc = (unsigned)r;
    return R_SUCCEEDED(r);
}

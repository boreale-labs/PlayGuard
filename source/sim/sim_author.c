// The desktop build's console_author_read: PLAYGUARD_SIM_AUTHOR's 32 hex
// digits, the console's NAND read as on a console; without it, the simulated
// console has no readable author id, so its console id stays the stored one
// (as on a console whose set:sys cannot be read).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include <stdlib.h>
#include <string.h>

#include "../core/console_author.h"
#include "core/sim_env.h"

bool console_author_read(uint8_t out[CONSOLE_AUTHOR_SIZE], unsigned *rc)
{
    memset(out, 0, CONSOLE_AUTHOR_SIZE);
    if (rc) *rc = 2;
    const char *hex = sim_env("PLAYGUARD_SIM_AUTHOR");
    if (!hex || strlen(hex) != 2 * CONSOLE_AUTHOR_SIZE || strspn(hex, "0123456789abcdef") != 2 * CONSOLE_AUTHOR_SIZE) return false;
    for (int i = 0; i < CONSOLE_AUTHOR_SIZE; i++) {
        const char pair[3] = { hex[i * 2], hex[i * 2 + 1], '\0' };
        out[i] = (uint8_t)strtoul(pair, NULL, 16);
    }
    if (rc) *rc = 0;
    return true;
}

// console_author — the console's author id (set:sys GetMiiAuthorId), the 16
// bytes the console made when it was set up. The app hands it to
// bl_console_id (boreale-link) to get the id the console goes by on the
// broker and in Home Assistant, the same one the agent makes; it never
// leaves the console and is not logged.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CONSOLE_AUTHOR_SIZE 16

// True with `out` filled (the 16 bytes, which bl_console_id_resolve still
// judges usable or not); false, `out` zeroed, when set:sys cannot be read.
// `rc` (may be NULL) gets the failing result code, 0 otherwise.
bool console_author_read(uint8_t out[CONSOLE_AUTHOR_SIZE], unsigned *rc);

#ifdef __cplusplus
}
#endif

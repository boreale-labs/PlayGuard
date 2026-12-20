// sysinfo_get for the host tests that link core/pure.c (through sys_platform.c)
// without the console: a blank SysInfo, which classifies as no known platform.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include <string.h>

#include "sysinfo.h"

void sysinfo_get(SysInfo *out)
{
    if (out) memset(out, 0, sizeof(*out));
}

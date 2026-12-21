// sysinfo_get() for the host suites that link core/sys_platform.c (through
// core/pure.c) but never read the console: an empty, zeroed SysInfo.
#include <string.h>

#include "sysinfo.h"

void sysinfo_get(SysInfo *out)
{
    memset(out, 0, sizeof(*out));
}

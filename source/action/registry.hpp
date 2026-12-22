// registry — PlayGuard in the Boréale homebrews' registry
// (sd:/config/boreale/apps/playguard.conf, boreale-kit's
// action/shared_bell_logic): its version, where its .nro is, and `publish=1`,
// the agent carrying PlayGuard's module.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

namespace registry
{

// Written off the UI thread, only when it changed: once per start. A file
// that is there but cannot be read (a card error), or that a newer version
// wrote, is left as it is.
void write();

}   // namespace registry

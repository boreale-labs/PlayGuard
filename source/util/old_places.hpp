// old_places — where PlayGuard was before the Boréale apps shared a folder
// (switch/playguard/, config/playguard/), as the full paths it kept in its
// data and in its HOME menu shortcuts. Read by the takeover only
// (util/folders_takeover); goes with it, at the first release after
// PlayGuard 1.6.0 (workbench plans/playguard/suivi.md).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

namespace old_places
{

constexpr const char* DATA_SDMC = "sdmc:/config/playguard/";
constexpr const char* NRO_SDMC  = "sdmc:/switch/boreale/playguard.nro";   // where it is now
// The first recovery module (sysmodule/rescue/version.json) that looks in the
// new folder.
inline constexpr const char* RESCUE_SINCE = "2.0.1";

// An .nro of PlayGuard's before (the usual place, or the root of /switch).
inline bool earlier_nro(const std::string& sdmc)
{
    return sdmc == "sdmc:/switch/playguard/playguard.nro" || sdmc == "sdmc:/switch/playguard.nro";
}

// The pictures of the icons folder, kept as full paths (a forwarder's icon, a
// game's cover), named where the folder is now. Anything else is left: a
// gate keeps its old path until its shortcut is made again.
inline std::string moved_icons(std::string text)
{
    const std::string from = "sdmc:/config/playguard/icons/", to = "sdmc:/config/boreale/playguard/icons/";
    for (size_t at = text.find(from); at != std::string::npos; at = text.find(from, at + to.size()))
        text.replace(at, from.size(), to);
    return text;
}

}   // namespace old_places

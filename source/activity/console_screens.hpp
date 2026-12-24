// console_screens — the two short screens behind Console's lines
// (boreale-kit's settings_lines):
//   * System versions: the firmware, Atmosphère, hekate and sys-patch
//     installed, each one's release notes by A;
//   * Information: whether PlayGuard was checked on this firmware, the
//     storage, the serial number, the game patches; A says more.
// What needs a look has its value in amber there, and its name in amber on
// Console's line.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

#include "util/settings_lines.hpp"

namespace console_screens
{

inline constexpr const char* ID_VERSIONS = "cn_versions";
inline constexpr const char* ID_INFO     = "cn_info";

settings_lines::Line versions_line();
settings_lines::Line info_line();

// Information from the bell, the focus on `row` ("cn_compat", "cn_storage",
// "cn_serial", "cn_patches").
void open_info(const std::string& row);

}   // namespace console_screens

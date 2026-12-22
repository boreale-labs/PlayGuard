// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/app_paths.hpp"

#include "util/paths.hpp"

namespace paths
{

std::string play_timer_dir() { return logs_dir() + "/play_timer"; }
std::string profiles_dir()   { return data_dir() + "/profiles"; }
std::string backups_dir()    { return nand_dir() + "/backups"; }
// Every system in one file, so beside nand/ and not in it.
std::string full_backups_dir() { return data_dir() + "/full_backups"; }
std::string state_file()     { return nand_dir() + "/state.json"; }

}   // namespace paths

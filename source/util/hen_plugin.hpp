// hen_plugin — the agent as a kaiHEN plugin on the SD card (Switch 2), where
// there is no Atmosphère to run it as a sysmodule: kaihen/plugins/<name>/ with
// <name>.nso, toolbox.json ("auto_start": false) and flags/manual.flag, so it
// never starts with kaiHEN. PlayGuard carries a copy in its romfs
// (tools/carry_agent.py --switch2). Starting and stopping it is util/hen.hpp.
// No UI and no console calls: host-tested (tests/hen_plugin).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

namespace hen_plugin
{

// The folder's name, which kaiHEN lists it under.
inline constexpr const char* AGENT = "boreale-link";
// The notices of what the plugin's cards on the screen are made of, when the copy has them.
inline constexpr const char* LICENSES = "sw2-notify-lib-LICENSES.md";

std::string dir(const std::string& sd_root, const std::string& name);

// The copy the app carries: <bundle_dir>/<name>.nso, toolbox.json and version.txt.
struct Bundle
{
    bool        present = false;
    std::string dir, version, sha256;
};
Bundle bundled(const std::string& bundle_dir, const std::string& name);

struct State
{
    bool        installed = false;
    std::string version;   // "" when not known (put there by hand)
    std::string sha256;    // of the .nso
};
State state(const std::string& sd_root, const std::string& name);

// Whether the carried copy differs from the one on the card.
bool differs(const State& s, const Bundle& b);

// Copies the carried plugin in (the .nso checked against its SHA-256 before it
// takes the old one's place). False with `error` set when it did not.
bool install(const std::string& sd_root, const std::string& name, const Bundle& b, std::string* error);
// Removes the plugin's whole folder.
bool remove(const std::string& sd_root, const std::string& name, std::string* error);

}   // namespace hen_plugin

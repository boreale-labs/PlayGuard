// validated_fw — the firmwares above the tested range that players' reports and
// the maintainer have validated (validated-firmware.json on main,
// docs/contributing/formats.md, "Validated firmware"). Asked for at every
// start on such a firmware and never kept: a firmware withdrawn from the list
// is read-only again at the next start. Anything in doubt (no connection, an
// answer that is not the file, a newer schema) validates nothing. listed() is
// plain C++ (host-tested, tests/validated_fw); fetch() goes to the network
// (validated_fw_net.cpp).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <string>

namespace validated_fw
{

constexpr int    SCHEMA    = 1;           // the file's "schema" understood here
constexpr size_t MAX_BYTES = 64 * 1024;   // an entry takes about 70 bytes

enum class Status
{
    Validated,    // listed for this console, and the app is recent enough
    NotListed,    // no entry: not listed, no file, or a newer schema
    AppTooOld,    // listed, from a newer PlayGuard than this one
    Unreadable,   // an answer that is not the file (damaged, too large, refused)
    Offline,      // the file could not be asked for
};

// The file's text, asked about `firmware` ("24.0.0") on `console` ("switch" or
// "switch2") by the app version `app`. Unknown keys and entries are skipped.
Status listed(const std::string& body, const std::string& console, const std::string& firmware, const std::string& app);

// Gets the file and asks it. Blocking: run it off the main thread. On the
// desktop build PLAYGUARD_SIM_REPORTS names a folder holding
// validated-firmware.json ("offline", or unset: no network).
Status fetch(const std::string& console, const std::string& firmware, const std::string& app);

// Whether this session writes because of the list (fw_gate sets it), for the
// texts that say what the firmware is.
bool in_effect();
void set_in_effect(bool on);

}   // namespace validated_fw

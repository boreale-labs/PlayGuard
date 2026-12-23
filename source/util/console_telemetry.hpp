// console_telemetry — the two sections PlayGuard writes in what a console tells
// a Lantern server (SPEC.md § 5.10), once its owner agreed to them: the system,
// and the minutes played by week from the dated archive (util/activity_archive).
//
// A week the archive does not cover is not known, never zero, so covered() must
// say which days it does (util/play_journal). Never in it: a day or an hour,
// who played, a nickname, a game's name, a homebrew, what an import gave of
// another console, the serial number, sysMMC or emuMMC. Today is left out until
// it is over: two documents of one day would otherwise tell the time between.
//
// Pure: no file, no console. Host-tested (tests/console_telemetry).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include <lantern/lantern.hpp>

#include "util/activity_log.hpp"
#include "util/play_journal.hpp"

namespace console_telemetry
{

// Twelve weeks at most, up to the day days.through; `days` as day numbers
// (util/date). Nothing when it holds no day.
std::optional<lantern::TelemetryPlay> play_of(const std::vector<activity_log::Row>& archive, const play_journal::Days& days);

struct System
{
    uint32_t    model = 0;     // setsysGetProductModel, 0 not read
    bool        switch2 = false;
    std::string version;       // "23.6.0", "" not known
    std::string atmosphere;    // "1.12.0", "" none or not known
    // The Boréale agent, when it runs: its name and its version ("" not known).
    std::string agent, agent_version;
};
lantern::TelemetrySystem system_of(const System& console);

}   // namespace console_telemetry

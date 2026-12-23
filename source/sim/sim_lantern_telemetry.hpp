// sim_lantern_telemetry — what the made-up Lantern server (sim_lantern) asks a
// console to share, and what it was told. The document, what was stopped and
// the console's id on it stay in state.json (sim_lantern_messages), where the
// smoke test reads what left PlayGuard.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>
#include <string_view>

#include <aurore/extern/nlohmann/json.hpp>

namespace sim_lantern::telemetry
{

// What it asks for: everything, whatever PlayGuard can read of it.
nlohmann::json offer();
nlohmann::json limits();

struct Answer
{
    int         status = 404;
    std::string body{};
};
// A request to /v1/telemetry…: `method` "GET", "PUT" or "DELETE", `rest` what
// follows ("/<console>/<homebrew>[/<choice>]", without the query).
Answer handle(std::string_view method, const std::string& rest, const std::string& body);

// The access that shared it is withdrawn: it goes too.
void erase(nlohmann::json* state);

}   // namespace sim_lantern::telemetry

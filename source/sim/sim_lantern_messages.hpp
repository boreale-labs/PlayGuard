// sim_lantern_messages — the messages of the made-up Lantern server
// (sim_lantern): announcements with an image, buttons and a question, a word
// to this account, and what it answers. What is read, answered, seen and
// removed stays in <data folder>/sim_lantern/state.json, with the accesses the
// server gave: the smoke test reads there what PlayGuard told it.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>
#include <string_view>

#include <aurore/extern/nlohmann/json.hpp>

namespace sim_lantern::messages
{

struct Answer
{
    int         status = 404;
    std::string body{};
    const char* type = "application/json";
};

// What its handshake says it takes, in `limits`.
nlohmann::json limits();
// A request to /v1/messages…: `method` "GET", "POST" or "DELETE", `rest` what
// follows ("/m_50/answer", without the query), `body` what it was sent.
Answer handle(std::string_view method, const std::string& rest, const std::string& body);

// state.json, and it kept.
nlohmann::json state();
void           keep(const nlohmann::json& state);

}   // namespace sim_lantern::messages

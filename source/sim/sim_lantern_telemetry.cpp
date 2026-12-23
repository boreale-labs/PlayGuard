// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "sim/sim_lantern_telemetry.hpp"

#include <algorithm>

#include "sim/sim_lantern_messages.hpp"
#include "util/json_util.hpp"

namespace sim_lantern::telemetry
{

namespace
{
using nlohmann::json;

json entry(const json& kept)
{
    const std::string at = json_util::string_at(kept, "at");
    const json&       document = kept.at("document");
    json              sections = json::array();
    for (const char* s : { "system", "apps", "homebrew", "play" })
        if (document.contains(s)) sections.push_back(s);
    return { { "schema", 1 }, { "platform", "switch" }, { "console", at.substr(0, at.find('/')) }, { "homebrew", at.substr(at.find('/') + 1) },
             { "received", "2026-12-22T19:30:00Z" }, { "size", document.dump().size() }, { "device", "PlayGuard" }, { "device_id", "d_here" },
             { "uses", document.value("uses", json::array()) }, { "sections", sections }, { "refused", document.value("refused", json::array()) },
             { "stopped", kept.value("stopped", json::array()) } };
}

json problem(int status, const char* code)
{
    return { { "schema", 1 }, { "type", "about:blank" }, { "title", "Refused" }, { "status", status }, { "code", code } };
}
}   // namespace

json offer()
{
    return { { "sections", { "system", "apps", "homebrew", "play" } },
             { "uses", { "view", "statistics", "messages", "rankings", "downloads", "history" } } };
}

json limits()
{
    return { { "telemetry_size", 1048576 }, { "telemetry_days", 180 }, { "telemetry_history_days", 365 }, { "rankings_accounts", 5 } };
}

Answer handle(std::string_view method, const std::string& rest, const std::string& body)
{
    json       state = messages::state();
    json       kept = state.value("telemetry", json::object());
    const auto keep = [&]() {
        state["telemetry"] = kept;
        messages::keep(state);
    };
    const std::string path = rest.empty() ? "" : rest.substr(1);
    if (method == "PUT") {
        json document;
        if (!json_util::parse(body, &document) || !document.is_object()) return { 400, problem(400, "bad_request").dump() };
        const std::string consent = json_util::string_at(document, "consent");
        // All of it was stopped under this agreement.
        if (json_util::string_at(kept, "gone") == consent) return { 410, problem(410, "gone").dump() };
        const bool first = !kept.contains("document");
        if (first || json_util::string_at(kept["document"], "consent") != consent) kept.erase("stopped");
        kept["document"] = document;
        kept["at"]       = path;
        kept["sent"]     = json_util::integer_or(kept, "sent") + 1;
        keep();
        return { first ? 201 : 200, entry(kept).dump() };
    }
    const std::string at = json_util::string_at(kept, "at");
    const bool        mine = kept.contains("document") && (path.empty() || path.starts_with(at));
    if (method == "GET") {
        if (path.empty()) {
            json items = json::array();
            if (mine) items.push_back(entry(kept));
            return { 200, json{ { "schema", 1 }, { "items", items }, { "total", items.size() }, { "next", nullptr } }.dump() };
        }
        return mine ? Answer{ 200, entry(kept).dump() } : Answer{ 404, problem(404, "not_found").dump() };
    }
    const std::string choice = std::ranges::count(path, '/') == 2 ? path.substr(path.rfind('/') + 1) : "";
    if (choice.empty()) {
        if (mine) {
            kept["gone"] = kept["document"]["consent"];
            kept.erase("document");
            kept.erase("stopped");
            keep();
        }
        return { 204 };
    }
    if (!mine) return { 404, problem(404, "not_found").dump() };
    kept["document"].erase(choice);
    if (!std::ranges::contains(kept["stopped"], json(choice))) kept["stopped"].push_back(choice);
    keep();
    return { 204 };
}

void erase(json* state)
{
    state->erase("telemetry");
}

}   // namespace sim_lantern::telemetry

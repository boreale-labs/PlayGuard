// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/time_server_privacy.hpp"

#include <algorithm>

#include <aurore/extern/nlohmann/json.hpp>

#include "util/ntp_servers.hpp"
#include "util/outgoing.hpp"
#include "util/paths.hpp"

namespace time_server_privacy
{

std::vector<privacy::Word> words(const std::string& config)
{
    const nlohmann::json root = nlohmann::json::parse(config, nullptr, false);
    if (!root.is_object()) return {};
    std::vector<std::string> saved;
    if (const auto list = root.find("custom_servers"); list != root.end() && list->is_array())
        for (const nlohmann::json& s : *list)
            if (s.is_string()) saved.push_back(s.get<std::string>());
    if (const auto one = root.find("ntp_server"); one != root.end() && one->is_string()) {
        const std::string host = one->get<std::string>();
        if (std::ranges::find(saved, host) == saved.end()) saved.push_back(host);
    }

    std::vector<privacy::Word> out;
    for (size_t i = 0; i < saved.size(); i++) {
        // region_of: "custom" for a host outside the built-in pools.
        if (saved[i].find_first_of(".:") == std::string::npos || ntp::region_of(saved[i]) != "custom") continue;
        out.push_back({ saved[i], "<time-" + std::to_string(i + 1) + ">" });
    }
    return out;
}

void install()
{
    // From the card, not the settings the UI thread changes: asked from a worker too.
    outgoing::add_words([]() {
        std::string config;
        return paths::read_file(paths::config_file(), config) ? words(config) : std::vector<privacy::Word>{};
    });
}

}   // namespace time_server_privacy

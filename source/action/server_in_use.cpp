// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/server_in_use.hpp"

#include <algorithm>

#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/shared_json.hpp"

namespace server_in_use
{

std::string file() { return paths::data_dir() + "/server_in_use.json"; }

std::string load()
{
    const shared_json::File f = shared_json::read(file(), SCHEMA);
    return f.there ? json_util::string_at(f.root, "server") : std::string();
}

bool save(const std::string& uid, std::string* why)
{
    shared_json::File f = shared_json::read(file(), SCHEMA);
    if (f.there && json_util::string_at(f.root, "server") == uid) return true;
    f.root["server"] = uid;
    return shared_json::write(file(), std::move(f), SCHEMA, why);
}

std::optional<lantern_kit::Server> pick(const std::vector<lantern_kit::Server>& servers, const std::string& kept, const std::string& agreed)
{
    if (servers.empty()) return std::nullopt;
    for (const std::string* uid : { &kept, &agreed }) {
        if (uid->empty()) continue;
        const auto at = std::ranges::find(servers, *uid, &lantern_kit::Server::uid);
        if (at != servers.end()) return *at;
    }
    const auto signed_in = std::ranges::find_if(servers, [](const lantern_kit::Server& s) { return !s.uid.empty(); });
    return signed_in != servers.end() ? *signed_in : servers.front();
}

// Migration: goes with the kit's share_servers(), from 2027-06 on.
void keep_own()
{
    std::string text;
    if (!load().empty() || !paths::read_file(paths::data_dir() + "/servers.json", text) || lantern_kit::servers_foreign(text)) return;
    const std::vector<lantern_kit::Server> own = lantern_kit::servers_from_json(text);
    if (own.empty() || own.front().uid.empty()) return;
    std::string why;
    if (!save(own.front().uid, &why)) klog::warn("lantern", "server in use not kept: {}", why);
}

bool takes_over(const std::vector<lantern_kit::Server>& servers, const std::string& kept, const std::string& signed_uid)
{
    if (kept.empty() || kept == signed_uid) return true;
    for (const lantern_kit::Server& s : servers)
        if (s.uid == kept) return false;
    return true;
}

}   // namespace server_in_use

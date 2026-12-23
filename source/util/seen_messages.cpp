// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/seen_messages.hpp"

#include <algorithm>
#include <cstdio>

#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"

namespace seen_messages
{

namespace
{
nlohmann::json root_of(bool* newer)
{
    std::string    text;
    nlohmann::json root;
    *newer = false;
    if (!paths::read_file(file(), text)) return nlohmann::json::object();
    if (!json_util::parse(text, &root) || !root.is_object()) {
        klog::warn("messages", "seen_messages.json is not a JSON object, read as empty");
        return nlohmann::json::object();
    }
    *newer = json_util::newer_schema(root, SCHEMA);
    if (!*newer) return root;
    klog::warn("messages", "seen_messages.json is of a newer version, left alone");
    return nlohmann::json::object();
}
}   // namespace

std::string file() { return paths::data_dir() + "/seen_messages.json"; }

Kept load(const std::string& server)
{
    bool       newer = false;
    const auto root  = root_of(&newer);
    Kept       k;
    k.server = server;
    if (json_util::string_at(root, "server") != server) return k;
    const auto agreed = root.find("agreed"), ids = root.find("ids");
    k.agreed = agreed != root.end() && agreed->is_boolean() && agreed->get<bool>();
    if (k.agreed && ids != root.end() && ids->is_array())
        for (const auto& id : *ids)
            if (id.is_string()) (void)saw(k, id.get<std::string>());
    klog::verbose("messages", "seen and not said: {}, agreed {}", k.ids.size(), k.agreed);
    return k;
}

bool save(const Kept& kept, std::string* why)
{
    bool newer = false;
    auto root  = root_of(&newer);
    if (newer) {
        *why = "seen_messages.json is of a newer version";
        return false;
    }
    root["schema"] = SCHEMA;
    root["server"] = kept.server;
    root["agreed"] = kept.agreed;
    root["ids"]    = kept.ids;
    if (!paths::ensure_dir(paths::data_dir())) {
        *why = "cannot create the data folder";
        return false;
    }
    if (!paths::atomic_write(file(), root.dump(2, ' ', false, nlohmann::json::error_handler_t::replace) + "\n", why)) {
        klog::warn("messages", "seen_messages.json not written: {}", *why);
        return false;
    }
    klog::debug("messages", "seen and not said: {} kept", kept.ids.size());
    return true;
}

bool saw(Kept& kept, const std::string& id)
{
    if (!kept.agreed || id.empty() || std::ranges::find(kept.ids, id) != kept.ids.end()) return false;
    kept.ids.push_back(id);
    if (kept.ids.size() > MAX_KEPT) kept.ids.erase(kept.ids.begin());
    return true;
}

bool agree(Kept& kept, bool agreed)
{
    const Kept before = kept;
    kept.agreed = agreed;
    if (!agreed) kept.ids.clear();
    return kept != before;
}

bool said(Kept& kept, const std::vector<std::string>& ids)
{
    return std::erase_if(kept.ids, [&](const std::string& id) { return std::ranges::find(ids, id) != ids.end(); }) > 0;
}

void forget()
{
    bool newer = false;
    (void)root_of(&newer);
    if (newer || !paths::exists_or_pending(file())) return;
    if (std::remove(file().c_str()) != 0) klog::warn("messages", "seen_messages.json not removed");
    else klog::debug("messages", "seen_messages.json removed");
}

}   // namespace seen_messages

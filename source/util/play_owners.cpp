// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/play_owners.hpp"

#include <algorithm>

#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"
#include "util/title_id.hpp"

namespace play_owners
{

namespace
{
bool is_account(const std::string& s)
{
    return s.size() == 32 && std::all_of(s.begin(), s.end(), [](char c) { return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'); });
}
}   // namespace

Owners parse(const std::string& in)
{
    Owners o;
    nlohmann::json j;
    if (!json_util::parse(in, &j) || !j.is_object()) {
        o.damaged = !in.empty();
        if (o.damaged) klog::warn("homebrew", "owners file unreadable, read as empty");
        return o;
    }
    if (json_util::integer_or(j, "schema", 1) > SCHEMA) {
        klog::warn("homebrew", "owners file of a newer schema, left alone");
        o.newer = true;
        return o;
    }
    if (const nlohmann::json* titles = json_util::object_at(j, "titles"))
        for (const auto& [id, entry] : titles->items()) {
            const auto title = id.size() == 16 ? number::parse<uint64_t>(id, 16) : std::nullopt;
            const std::string account = entry.is_object() ? json_util::string_at(entry, "account") : "";
            if (title && *title && is_account(account)) o.by_title[*title] = account;
            else klog::debug("homebrew", "owners: entry {} skipped", id);
        }
    o.document = std::move(j);
    klog::debug("homebrew", "owners read: {} title(s)", o.by_title.size());
    return o;
}

std::string text(const Owners& o)
{
    nlohmann::json j = o.document;
    j["schema"] = SCHEMA;
    nlohmann::json titles = nlohmann::json::object();
    const nlohmann::json* before = json_util::object_at(o.document, "titles");
    for (const auto& [id, account] : o.by_title) {
        const std::string key = title_id::text(id);
        const nlohmann::json* known = before ? json_util::object_at(*before, key.c_str()) : nullptr;
        titles[key] = known ? *known : nlohmann::json::object();
        titles[key]["account"] = account;
    }
    j["titles"] = std::move(titles);
    return j.dump(2) + "\n";
}

std::string of(const Owners& o, uint64_t title)
{
    const auto it = o.by_title.find(title);
    return it != o.by_title.end() ? it->second : "";
}

bool set(Owners& o, uint64_t title, const std::string& account)
{
    if (o.newer || !title || of(o, title) == account) return false;
    if (account.empty()) o.by_title.erase(title);
    else if (is_account(account)) o.by_title[title] = account;
    else return false;
    if (o.by_title.empty() && o.document.is_object()) o.document.erase("since");
    return true;
}

size_t keep_accounts(Owners& o, const std::set<std::string>& accounts)
{
    if (accounts.empty()) return 0;
    std::vector<uint64_t> gone;
    for (const auto& [title, account] : o.by_title)
        if (!accounts.count(account)) gone.push_back(title);
    for (const uint64_t title : gone) set(o, title, "");
    return gone.size();
}

size_t give_alike(Owners& o, const std::vector<uint64_t>& same)
{
    std::string account;
    for (const uint64_t title : same)
        if (account = of(o, title); !account.empty()) break;
    if (account.empty()) return 0;
    size_t given = 0;
    for (const uint64_t title : same)
        if (of(o, title).empty() && set(o, title, account)) given++;
    return given;
}

std::string since(const Owners& o)
{
    const std::string date = json_util::string_at(o.document, "since");
    return date.size() == 10 ? date : "";
}

bool note_since(Owners& o, const std::string& date)
{
    if (o.newer || o.by_title.empty() || date.size() != 10 || !since(o).empty()) return false;
    o.document["since"] = date;
    return true;
}

}   // namespace play_owners

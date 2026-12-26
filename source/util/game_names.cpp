// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/game_names.hpp"

#include <aurore/cadran/util/utf8.hpp>

#include "util/homebrew_view.hpp"
#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"
#include "util/title_id.hpp"

namespace game_names
{

Names parse(const std::string& in)
{
    Names n;
    nlohmann::json j;
    if (!json_util::parse(in, &j) || !j.is_object()) {
        n.damaged = !in.empty();
        if (n.damaged) klog::warn("names", "file of the chosen names unreadable, read as empty");
        return n;
    }
    if (json_util::newer_schema(j, SCHEMA)) {
        klog::warn("names", "file of the chosen names of a newer schema, left alone");
        n.newer = true;
        return n;
    }
    if (const nlohmann::json* titles = json_util::object_at(j, "titles"))
        for (const auto& [id, entry] : titles->items()) {
            const auto title = id.size() == 16 ? number::parse<uint64_t>(id, 16) : std::nullopt;
            const std::string chosen = entry.is_object() ? clean(json_util::string_at(entry, "name")) : "";
            if (title && *title && !chosen.empty()) n.by_title[*title] = { chosen, json_util::string_at(entry, "original") };
            else klog::debug("names", "entry {} skipped", id);
        }
    n.document = std::move(j);
    klog::debug("names", "chosen names read: {} title(s)", n.by_title.size());
    return n;
}

std::string text(const Names& n)
{
    nlohmann::json j = n.document;
    j["schema"] = SCHEMA;
    nlohmann::json titles = nlohmann::json::object();
    const nlohmann::json* before = json_util::object_at(n.document, "titles");
    for (const auto& [id, name] : n.by_title) {
        const std::string key = title_id::text(id);
        const nlohmann::json* known = before ? json_util::object_at(*before, key.c_str()) : nullptr;
        titles[key] = known ? *known : nlohmann::json::object();
        titles[key]["name"] = name.chosen;
        if (name.original.empty()) titles[key].erase("original");
        else titles[key]["original"] = name.original;
    }
    j["titles"] = std::move(titles);
    // A title's own name comes from the game: replaced, never thrown on.
    return j.dump(2, ' ', false, nlohmann::json::error_handler_t::replace) + "\n";
}

std::string clean(const std::string& typed)
{
    std::string out;
    size_t chars = 0;
    for (size_t i = 0; i < typed.size() && chars < MAX_NAME;) {
        uint32_t cp = 0;
        const size_t size = utf8::decode(typed, i, &cp);
        i += size ? size : 1;
        if (!size) continue;
        if (cp < 0x20 || (cp >= 0x7F && cp <= 0xA0)) cp = ' ';
        if (cp == ' ' && (out.empty() || out.back() == ' ')) continue;
        utf8::append(out, cp);
        chars++;
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    return out;
}

std::string of(const Names& n, uint64_t title)
{
    const auto it = n.by_title.find(title);
    return it != n.by_title.end() ? it->second.chosen : "";
}

std::string of_original(const Names& n, const std::string& own)
{
    const std::string wanted = homebrew_view::same_name(own);
    if (wanted.empty()) return "";
    for (const auto& [id, name] : n.by_title)
        if (homebrew_view::same_name(name.original) == wanted) return name.chosen;
    return "";
}

std::set<uint64_t> titles_of(const Names& n, const std::set<std::string>& owns)
{
    std::set<uint64_t> out;
    for (const auto& [id, name] : n.by_title) {
        const std::string own = homebrew_view::same_name(name.original);
        if (!own.empty() && owns.count(own)) out.insert(id);
    }
    return out;
}

bool set(Names& n, uint64_t title, const std::string& chosen, const std::string& original)
{
    const std::string name = clean(chosen);
    if (n.newer || !title || name.empty()) return false;
    const auto it = n.by_title.find(title);
    if (it != n.by_title.end() && it->second.chosen == name && it->second.original == original) return false;
    n.by_title[title] = { name, original };
    return true;
}

bool clear(Names& n, uint64_t title)
{
    return !n.newer && n.by_title.erase(title) > 0;
}

}   // namespace game_names

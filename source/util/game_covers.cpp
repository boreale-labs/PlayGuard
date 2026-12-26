// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/game_covers.hpp"

#include <sys/stat.h>

#include <algorithm>

#include "util/homebrew_view.hpp"
#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"
#include "util/paths.hpp"
#include "util/title_id.hpp"

namespace game_covers
{

Covers parse(const std::string& in)
{
    Covers c;
    nlohmann::json j;
    if (!json_util::parse(in, &j) || !j.is_object()) {
        c.damaged = !in.empty();
        if (c.damaged) klog::warn("covers", "file of the chosen pictures unreadable, read as empty");
        return c;
    }
    if (json_util::newer_schema(j, SCHEMA)) {
        klog::warn("covers", "file of the chosen pictures of a newer schema, left alone");
        c.newer = true;
        return c;
    }
    if (const nlohmann::json* titles = json_util::object_at(j, "titles"))
        for (const auto& [id, entry] : titles->items()) {
            const auto title = id.size() == 16 ? number::parse<uint64_t>(id, 16) : std::nullopt;
            const std::string picture = entry.is_object() ? json_util::string_at(entry, "picture") : "";
            if (!title || !*title || picture.empty()) {
                klog::debug("covers", "entry {} skipped", id);
                continue;
            }
            Cover cover;
            cover.picture = picture;
            int64_t x = cover.x;
            if (json_util::integer_at(entry, "x", &x)) cover.x = (int)std::clamp<int64_t>(x, 0, 100);
            cover.original = json_util::string_at(entry, "original");
            c.by_title[*title] = cover;
        }
    c.document = std::move(j);
    klog::debug("covers", "chosen pictures read: {} title(s)", c.by_title.size());
    return c;
}

std::string text(const Covers& c)
{
    nlohmann::json j = c.document;
    j["schema"] = SCHEMA;
    nlohmann::json titles = nlohmann::json::object();
    const nlohmann::json* before = json_util::object_at(c.document, "titles");
    for (const auto& [id, cover] : c.by_title) {
        const std::string key = title_id::text(id);
        const nlohmann::json* known = before ? json_util::object_at(*before, key.c_str()) : nullptr;
        nlohmann::json& entry = titles[key] = known ? *known : nlohmann::json::object();
        entry["picture"] = cover.picture;
        entry["x"] = cover.x;
        if (cover.original.empty()) entry.erase("original");
        else entry["original"] = cover.original;
    }
    j["titles"] = std::move(titles);
    // A file's or a title's name may be no UTF-8: replaced, never thrown on.
    return j.dump(2, ' ', false, nlohmann::json::error_handler_t::replace) + "\n";
}

uint64_t find(const Covers& c, uint64_t title, const std::string& own)
{
    if (c.by_title.count(title)) return title;
    const std::string wanted = homebrew_view::same_name(own);
    if (wanted.empty()) return 0;
    for (const auto& [id, cover] : c.by_title)
        if (homebrew_view::same_name(cover.original) == wanted) return id;
    return 0;
}

std::set<uint64_t> titles_of(const Covers& c, const std::set<std::string>& owns)
{
    std::set<uint64_t> out;
    for (const auto& [id, cover] : c.by_title) {
        const std::string own = homebrew_view::same_name(cover.original);
        if (!own.empty() && owns.count(own)) out.insert(id);
    }
    return out;
}

bool set(Covers& c, uint64_t title, const Cover& cover)
{
    if (c.newer || !title || cover.picture.empty()) return false;
    c.by_title[title] = cover;
    return true;
}

bool clear(Covers& c, uint64_t title)
{
    return !c.newer && c.by_title.erase(title) > 0;
}

std::string copy_path(const std::string& dir, uint64_t title)
{
    return dir + "/covers/" + title_id::text(title) + ".jpg";
}

std::vector<uint8_t> read_copy(const std::string& path)
{
    struct stat st;
    std::string bytes;
    if (stat(path.c_str(), &st) == 0 && (uint64_t)st.st_size > COPY_MAX_BYTES) {
        klog::warn("covers", "{}: {} bytes, not a copy of PlayGuard's, not read", path, (uint64_t)st.st_size);
        return {};
    }
    if (!paths::read_file(path, bytes) || bytes.empty() || bytes.size() > COPY_MAX_BYTES) {
        klog::warn("covers", "{} cannot be read, the title's own icon stands in", path);
        return {};
    }
    return std::vector<uint8_t>(bytes.begin(), bytes.end());
}

}   // namespace game_covers

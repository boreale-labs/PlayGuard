// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/atlas_covers.hpp"

#include <sys/stat.h>

#include <algorithm>

#include <aurore/extern/nlohmann/json.hpp>

#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"
#include "util/paths.hpp"

namespace atlas_covers
{

Book parse(const std::string& text)
{
    Book book;
    nlohmann::json j;
    if (!json_util::parse(text, &j) || !j.is_object()) {
        klog::warn("atlas", "covers file unreadable ({} bytes), read as empty", text.size());
        return book;
    }
    if (json_util::newer_schema(j, SCHEMA)) {
        klog::warn("atlas", "covers file of a newer schema, left alone");
        book.newer = true;
        return book;
    }
    const nlohmann::json* games = json_util::object_at(j, "games");
    if (json_util::integer_or(j, "schema") != SCHEMA || !games) {
        klog::warn("atlas", "covers file without its schema or its games, read as empty");
        return book;
    }
    size_t skipped = 0;
    for (const auto& [id, name] : games->items()) {
        if (book.games.size() >= MAX_GAMES) break;
        const auto title = id.size() == 16 ? number::parse<uint64_t>(id, 16) : std::nullopt;
        if (!title || !*title || !name.is_string() || !plain_name(name.get_ref<const std::string&>())) {
            skipped++;
            continue;
        }
        book.games[*title] = name.get<std::string>();
    }
    book.day = json_util::string_at(j, "generated");
    klog::debug("atlas", "covers file read: {} game(s), {} skipped, made {}", book.games.size(), skipped, book.day);
    return book;
}

std::string name_of(const Book& book, uint64_t title)
{
    const auto it = book.games.find(title);
    return it == book.games.end() ? "" : it->second;
}

bool plain_name(const std::string& name)
{
    return name.size() >= 6 && name.size() <= 40 &&
           std::all_of(name.begin(), name.end(), [](char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); });
}

std::string picture_url(const std::string& name)
{
    if (!plain_name(name)) return "";
    const std::string px = std::to_string(PICTURE_PX);
    return "https://wsrv.nl/?url=https%3A%2F%2Fimages.igdb.com%2Figdb%2Fimage%2Fupload%2Ft_cover_big%2F" + name + ".jpg&w=" + px +
           "&h=" + px + "&fit=cover&output=jpg&q=75";
}

std::string picture_path(const std::string& dir, const std::string& name)
{
    return dir + "/" + name + ".jpg";
}

std::vector<uint8_t> read_picture(const std::string& path)
{
    struct stat st;
    std::string bytes;
    if (path.empty() || stat(path.c_str(), &st) != 0) return {};
    if ((uint64_t)st.st_size > PICTURE_MAX_BYTES || !paths::read_file(path, bytes) || bytes.empty()) {
        klog::warn("atlas", "{} cannot be used ({} bytes)", path, (uint64_t)st.st_size);
        return {};
    }
    return std::vector<uint8_t>(bytes.begin(), bytes.end());
}

bool stale(long age_s)
{
    return age_s < 0 || age_s >= BOOK_KEEP_S;
}

}   // namespace atlas_covers

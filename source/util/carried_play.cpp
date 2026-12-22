// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/carried_play.hpp"

#include <algorithm>

#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"

namespace carried_play
{

namespace
{
bool id_ok(const std::string& id)
{
    return id.size() == 16 && id.find_first_not_of("0123456789abcdef") == std::string::npos;
}

bool same(const Row& a, const Row& b)
{
    return a.title_id == b.title_id && a.account == b.account;
}
}   // namespace

Carried parse(const std::string& text)
{
    Carried c;
    nlohmann::json j;
    if (text.empty() || !json_util::parse(text, &j) || !j.is_object()) return c;
    if (json_util::newer_schema(j, SCHEMA)) {
        klog::info("carried", "carried_play.json is of a newer schema: read as empty");
        c.newer = true;
        return c;
    }
    if (const nlohmann::json* rows = json_util::array_at(j, "rows"))
        for (const nlohmann::json& r : *rows) {
            if (!r.is_object()) continue;
            Row row{ json_util::string_at(r, "title_id"), json_util::string_at(r, "name"), json_util::string_at(r, "account"), 0,
                     json_util::string_at(r, "source") };
            const int64_t seconds = json_util::integer_or(r, "seconds", 0);
            if (!id_ok(row.title_id) || seconds <= 0) continue;
            row.seconds = (uint64_t)seconds;
            c.rows.push_back(std::move(row));
        }
    c.document = std::move(j);
    return c;
}

std::string text(const Carried& c)
{
    nlohmann::json j = c.document;
    j["schema"] = SCHEMA;
    nlohmann::json rows = nlohmann::json::array();
    for (const Row& r : c.rows)
        rows.push_back({ { "title_id", r.title_id }, { "name", r.name }, { "account", r.account }, { "seconds", r.seconds },
                         { "source", r.source } });
    j["rows"] = rows;
    return j.dump(2, ' ', false, nlohmann::json::error_handler_t::replace) + "\n";
}

size_t add(Carried& c, const std::vector<Row>& rows)
{
    size_t added = 0;
    for (const Row& r : rows) {
        if (!id_ok(r.title_id) || r.seconds == 0) continue;
        if (std::any_of(c.rows.begin(), c.rows.end(), [&](const Row& there) { return same(there, r); })) continue;
        c.rows.push_back(r);
        added++;
    }
    return added;
}

size_t remove(Carried& c, const std::string& source)
{
    return std::erase_if(c.rows, [&](const Row& r) { return r.source == source; });
}

std::string file(const std::string& system_dir) { return system_dir + "/carried_play.json"; }

Carried load(const std::string& system_dir)
{
    std::string text;
    if (!paths::read_file(file(system_dir), text)) return {};
    return parse(text);
}

bool save(const std::string& system_dir, const Carried& c, std::string* error)
{
    if (c.newer) {
        if (error) *error = "carried_play.json is a newer version's";
        return false;
    }
    return paths::ensure_dir(system_dir) && paths::atomic_write(file(system_dir), text(c), error);
}

}   // namespace carried_play

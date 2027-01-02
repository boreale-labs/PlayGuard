// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/account_totals.hpp"

#include <utility>

#include "util/paths.hpp"

namespace account_totals
{

using nlohmann::json;

namespace
{
bool number(const json& o, const char* key, uint64_t value)
{
    const auto it = o.find(key);
    return it != o.end() && it->is_number_unsigned() && it->get<uint64_t>() == value;
}
}   // namespace

Store::Store(std::string path, const std::string& accounts) : file(std::move(path))
{
    if (accounts.empty()) return;
    std::string text;
    if (paths::read_file(file, text)) doc = json::parse(text, nullptr, false);
    if (!doc.is_object()) doc = json::object();
    const auto schema = doc.find("schema");
    if (schema != doc.end() && (!schema->is_number_integer() || schema->get<int64_t>() > SCHEMA)) return;
    usable = true;
    const auto held = doc.find("accounts");
    if (held == doc.end() || *held != json(accounts)) doc["games"] = json::object();
    if (!doc["games"].is_object()) doc["games"] = json::object();
    doc["schema"] = SCHEMA;
    doc["accounts"] = accounts;
}

std::optional<std::vector<Share>> Store::get(const std::string& id, const Stamp& stamp) const
{
    if (!usable) return std::nullopt;
    const json& games = doc.at("games");
    const auto game = games.find(id);
    if (game == games.end() || !game->is_object()) return std::nullopt;
    if (!number(*game, "seconds", stamp.seconds) || !number(*game, "launches", stamp.launches) || !number(*game, "last", stamp.last))
        return std::nullopt;
    const auto by = game->find("by");
    if (by == game->end() || !by->is_array()) return std::nullopt;
    std::vector<Share> out;
    for (const json& s : *by) {
        if (!s.is_object()) return std::nullopt;
        const auto name = s.find("account"), seconds = s.find("seconds"), launches = s.find("launches");
        if (name == s.end() || !name->is_string() || seconds == s.end() || !seconds->is_number_unsigned() || launches == s.end() ||
            !launches->is_number_unsigned())
            return std::nullopt;
        out.push_back({ name->get<std::string>(), seconds->get<uint64_t>(), launches->get<uint32_t>() });
    }
    return out;
}

void Store::put(const std::string& id, const Stamp& stamp, const std::vector<Share>& shares)
{
    if (!usable) return;
    json& game = doc["games"][id];
    if (!game.is_object()) game = json::object();
    game["seconds"] = stamp.seconds;
    game["launches"] = stamp.launches;
    game["last"] = stamp.last;
    json by = json::array();
    for (const Share& s : shares) by.push_back({ { "account", s.nickname }, { "seconds", s.seconds }, { "launches", s.launches } });
    game["by"] = std::move(by);
    changed = true;
}

bool Store::save(std::string* error)
{
    if (!usable || !changed) return true;
    const std::string text = doc.dump(-1, ' ', false, json::error_handler_t::replace);
    const size_t slash = file.find_last_of('/');
    if (slash != std::string::npos && !paths::ensure_dir(file.substr(0, slash))) return false;
    if (!paths::atomic_write(file, text, error)) return false;
    changed = false;
    return true;
}

}   // namespace account_totals

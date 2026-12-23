// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/look_back.hpp"

#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/look_extra.hpp"
#include "util/paths.hpp"

namespace look_back
{

size_t put(nlohmann::json& config)
{
    const nlohmann::json* section = json_util::object_at(config, "look_extra");
    const nlohmann::json* values  = section ? json_util::object_at(*section, "values") : nullptr;
    const size_t moved = values ? values->count("kit/festive") + values->count("kit/appearance") : 0;
    if (!moved) return 0;   // both at their default, or put back already
    ui::Prefs look;
    look_extra::read(config, look);
    if (look.extra_locked) return 0;
    const bool        festive    = look_extra::festive(look);
    const std::string appearance = look_extra::appearance(look);
    look.extra.erase("kit/festive");
    look.extra.erase("kit/appearance");
    look_extra::write(config, look);
    config["festive"]    = festive;
    config["appearance"] = appearance == "boreale" ? "aurore" : appearance;   // the name those builds know
    return moved;
}

size_t file(const std::string& file, int schema)
{
    std::string    text, error;
    nlohmann::json config;
    if (!paths::read_file(file, text) || !json_util::parse(text, &config) || !config.is_object()) return 0;
    if (json_util::newer_schema(config, schema)) return 0;
    const size_t moved = put(config);
    if (!moved) return 0;
    if (paths::atomic_write(file, config.dump(2, ' ', false, nlohmann::json::error_handler_t::replace) + "\n", &error))
        return moved;
    klog::warn("config", "the look's settings not put back for the previous build: {}", error);
    return 0;
}

}   // namespace look_back

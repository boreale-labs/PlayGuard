// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/validated_fw.hpp"

#include <aurore/extern/nlohmann/json.hpp>

#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/update.hpp"

namespace validated_fw
{

namespace
{
bool s_in_effect = false;
}   // namespace

Status listed(const std::string& body, const std::string& console, const std::string& firmware, const std::string& app)
{
    if (body.size() > MAX_BYTES) {
        klog::error("validated_fw", "the file is {} bytes, more than {}: not read", body.size(), MAX_BYTES);
        return Status::Unreadable;
    }
    nlohmann::json j;
    if (!json_util::parse(body, &j) || !j.is_object()) {
        klog::error("validated_fw", "{} bytes that are not the list", body.size());
        return Status::Unreadable;
    }
    if (json_util::newer_schema(j, SCHEMA)) {
        klog::info("validated_fw", "schema {} is newer than {}: nothing validated", json_util::integer_or(j, "schema", 1), SCHEMA);
        return Status::NotListed;
    }
    const nlohmann::json* list = json_util::array_at(j, "validated");
    // Writes hang on it: a file that does not say its schema is not the list.
    if (json_util::integer_or(j, "schema", 0) != SCHEMA || !list) {
        klog::error("validated_fw", "no schema {} or no list of firmwares", SCHEMA);
        return Status::Unreadable;
    }
    Status out = Status::NotListed;
    for (const auto& e : *list) {
        if (!e.is_object() || json_util::string_at(e, "console") != console || json_util::string_at(e, "firmware") != firmware) {
            klog::verbose("validated_fw", "an entry for another firmware or console");
            continue;
        }
        const std::string min_app = json_util::string_at(e, "min_app");
        int v[3];
        if (!update::parse_version(min_app, v)) {
            klog::warn("validated_fw", "an entry for {} {} without a version: skipped", console, firmware);
            continue;
        }
        if (update::compare_versions(app, min_app) < 0) {
            klog::info("validated_fw", "firmware {} is validated from PlayGuard {}, this is {}", firmware, min_app, app);
            out = Status::AppTooOld;
            continue;
        }
        klog::debug("validated_fw", "firmware {} on {} is listed, from PlayGuard {}", firmware, console, min_app);
        return Status::Validated;
    }
    klog::debug("validated_fw", "{} entries read, none applies to {} {}", list->size(), console, firmware);
    return out;
}

bool in_effect() { return s_in_effect; }
void set_in_effect(bool on) { s_in_effect = on; }

}   // namespace validated_fw

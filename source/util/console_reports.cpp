// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/console_reports.hpp"

#include <aurore/extern/nlohmann/json.hpp>

#include "util/json_util.hpp"
#include "util/klog.hpp"

namespace console_reports
{

Answer tally(const std::string& body, const std::string& console, const std::string& firmware)
{
    Answer out;
    if (body.size() > MAX_BYTES) {
        klog::error("reports", "the file is {} bytes, more than {}: not read", body.size(), MAX_BYTES);
        out.status = Status::Unreadable;
        return out;
    }
    nlohmann::json j;
    if (!json_util::parse(body, &j) || !j.is_object()) {
        klog::error("reports", "{} bytes that are not the reports file", body.size());
        out.status = Status::Unreadable;
        return out;
    }
    if (json_util::newer_schema(j, SCHEMA)) {
        klog::info("reports", "schema {} is newer than {}: read as absent", json_util::integer_or(j, "schema", 1), SCHEMA);
        return out;
    }
    const nlohmann::json* reports = json_util::array_at(j, "reports");
    if (!reports) {
        klog::error("reports", "the file has no list of reports");
        out.status = Status::Unreadable;
        return out;
    }
    if (!json_util::flag_at(j, "open")) {
        klog::debug("reports", "reports are not open yet");
        return out;
    }
    size_t others = 0, unknown = 0;
    for (const auto& r : *reports) {
        if (!r.is_object() || json_util::string_at(r, "console") != console ||
            json_util::string_at(r, "firmware") != firmware) {
            others++;
            continue;
        }
        const std::string result = json_util::string_at(r, "result");
        const bool changed = json_util::string_at(r, "tried") == "changed";
        if (result == "fails") out.tally.fails++;
        else if (result == "partly") out.tally.partly++;
        else if (result == "works") (changed ? out.tally.changed : out.tally.works)++;
        else {
            unknown++;
            klog::verbose("reports", "a report with an unknown result is left aside");
            continue;
        }
        klog::verbose("reports", "counted one report: {}, changed {}", result, changed);
    }
    klog::debug("reports", "{} reports read for {} {}: {} of others, {} left aside", reports->size(), console, firmware, others,
                unknown);
    out.status = out.tally.total() > 0 ? Status::Found : Status::None;
    return out;
}

}   // namespace console_reports

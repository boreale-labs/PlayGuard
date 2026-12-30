// The network half of console_reports.hpp (the rest stays plain C++ for the host tests).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#ifndef __SWITCH__
#include "sim/sim_net.hpp"
#endif
#include "util/console_reports.hpp"
#include "util/http.hpp"
#include "util/http_cache.hpp"
#include "util/klog.hpp"

namespace console_reports
{

namespace
{
#ifdef __SWITCH__
constexpr const char* URL =
    "https://raw.githubusercontent.com/boreale-labs/PlayGuard/console-reports/console-reports.json";
#endif
}   // namespace

Answer fetch(const std::string& console, const std::string& firmware)
{
    Answer out;
    std::string body;
    klog::debug("reports", "asking for the reports of {} {}", console, firmware);
#ifndef __SWITCH__
    std::string error;
    // A smoke test never depends on the network.
    if (!sim_net::get(sim_net::value("PLAYGUARD_SIM_REPORTS"), "console-reports.json", &body, &error)) {
        klog::warn("reports", "not fetched: {}", error);
        out.status = Status::Offline;
        return out;
    }
#else
    auto got = http_cache::get(URL, MAX_BYTES, 10);
    if (!got) {
        const long status = got.error().status;
        klog::warn("reports", "not fetched (HTTP {}): {}", status, got.error().error);
        // No answer at all: no connection. 404: no file yet. Anything else
        // answered something that is not the file (too large included).
        out.status = status == 0 ? Status::Offline : status == 404 ? Status::None : Status::Unreadable;
        return out;
    }
    body = std::move(got->body);
#endif
    out = tally(body, console, firmware);
    klog::info("reports", "firmware {} on {}: {} changed a setting, {} work, {} with problems, {} fail", firmware, console,
               out.tally.changed, out.tally.works, out.tally.partly, out.tally.fails);
    return out;
}

}   // namespace console_reports

// The network half of validated_fw.hpp (the rest stays plain C++ for the host tests).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#ifndef __SWITCH__
#include "sim/sim_net.hpp"
#endif
#include "util/http.hpp"
#include "util/klog.hpp"
#include "util/validated_fw.hpp"

namespace validated_fw
{

namespace
{
#ifdef __SWITCH__
constexpr const char* URL = "https://raw.githubusercontent.com/boreale-labs/PlayGuard/main/validated-firmware.json";
// The start waits for it: short, and read-only when it does not come.
constexpr long TIMEOUT_S = 5;
#endif
}   // namespace

Status fetch(const std::string& console, const std::string& firmware, const std::string& app)
{
    std::string body;
    klog::debug("validated_fw", "asking whether {} {} is validated", console, firmware);
#ifndef __SWITCH__
    std::string error;
    // A smoke test never depends on the network.
    if (!sim_net::get(sim_net::value("PLAYGUARD_SIM_REPORTS"), "validated-firmware.json", &body, &error)) {
        klog::warn("validated_fw", "not fetched: {}", error);
        return Status::Offline;
    }
#else
    // Never from the HTTP cache: nothing of the list is kept on the console.
    auto got = http::get(URL, MAX_BYTES, TIMEOUT_S);
    if (!got) {
        const long status = got.error().status;
        klog::warn("validated_fw", "not fetched (HTTP {}): {}", status, got.error().error);
        return status == 0 ? Status::Offline : status == 404 ? Status::NotListed : Status::Unreadable;
    }
    body = std::move(got->body);
#endif
    const Status out = listed(body, console, firmware, app);
    klog::info("validated_fw", "firmware {} on {}: status {}", firmware, console, (int)out);
    return out;
}

}   // namespace validated_fw

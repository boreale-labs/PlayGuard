// The network half of atlas_covers.hpp (the rest stays plain C++ for the host tests).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#ifndef __SWITCH__
#include "sim/sim_net.hpp"
#endif
#include "util/atlas_covers.hpp"
#include "util/http.hpp"
#include "util/klog.hpp"

namespace atlas_covers
{

namespace
{
#ifdef __SWITCH__
constexpr const char* BOOK_URL = "https://cdn.jsdelivr.net/gh/boreale-labs/Atlas@data/platforms/switch/covers.json";
#endif

// `url` on the console, the file `sim` of the simulated network off it.
Answer fetch([[maybe_unused]] const std::string& url, [[maybe_unused]] const std::string& sim, size_t max_bytes, long timeout_s,
             std::string* body, std::string* error)
{
#ifndef __SWITCH__
    (void)timeout_s;
    // A smoke test never depends on the network.
    if (!sim_net::get(sim_net::value("PLAYGUARD_SIM_ATLAS"), sim, body, error)) return Answer::Failed;
    return body->size() <= max_bytes ? Answer::Ok : Answer::None;
#else
    auto got = http::get(url, max_bytes, timeout_s);
    if (!got) {
        const long status = got.error().status;
        if (error) *error = got.error().error;
        // "Too many requests" and a server's own failure pass; any other refusal is its answer.
        return status >= 400 && status < 500 && status != 429 ? Answer::None : Answer::Failed;
    }
    *body = std::move(got->body);
    return Answer::Ok;
#endif
}
}   // namespace

Answer fetch_book(std::string* body, std::string* error)
{
#ifdef __SWITCH__
    const std::string url = BOOK_URL;
#else
    const std::string url;
#endif
    return fetch(url, "covers.json", BOOK_MAX_BYTES, 30, body, error);
}

Answer fetch_picture(const std::string& name, std::string* body, std::string* error)
{
    const std::string url = picture_url(name);
    if (url.empty()) return Answer::None;
    klog::verbose("atlas", "cover {} asked", name);
    return fetch(url, name + ".jpg", PICTURE_MAX_BYTES, 15, body, error);
}

}   // namespace atlas_covers

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/account_time.hpp"

#include <algorithm>

#include "sync/sync_owners.h"
#include "util/klog.hpp"

namespace account_time
{

namespace
{
// The agent's own room (its g_text and OWNERS_TOKENS): past it, it counts nobody.
constexpr size_t TEXT_MAX = 0x4000;
constexpr int    TOKENS   = 1024;

bool read_rows(const PlayLogOwners* owners, Rows& out)
{
    std::vector<PlayLogTotal> totals(PLAYSTATS_MAX);
    out.assign(PLAYSTATS_MAX_ACCOUNTS, PlayLogAccountDays{});
    u64 now = 0, playing = 0, since = 0;
    u8 wday[7];
    size_t n = 0;
    Result rc = 0;
    playstats_days(totals.data(), totals.size(), &now, wday, &playing, &since, nullptr, owners, out.data(), out.size(), &n, &rc);
    const bool ok = R_SUCCEEDED(rc) && n <= out.size();   // SIZE_MAX: no memory for it
    if (!ok) klog::warn("play", "time per account not read (0x{:08X})", (unsigned)rc);
    out.resize(ok ? n : 0);
    return ok;
}
}   // namespace

PlayLogOwners owners_of(const std::string& text)
{
    PlayLogOwners o{};
    if (text.empty()) return o;
    std::vector<BlJTok> tokens(TOKENS);
    const SyncOwnersStatus st = text.size() >= TEXT_MAX ? SyncOwners_TooLong : sync_owners_parse(&o, text.data(), text.size(), tokens.data(), TOKENS);
    if (st != SyncOwners_Read) klog::warn("play", "owners of the homebrews not taken ({}): no homebrew counted for an account", (int)st);
    else if (o.skipped) klog::warn("play", "{} owner(s) of a homebrew left out", (unsigned)o.skipped);
    return o;
}

Days read(const std::string& owners_text)
{
    Days d;
    const PlayLogOwners owners = owners_of(owners_text);
    d.known = read_rows(nullptr, d.own);
    if (!d.known) return d;
    if (!owners.n) d.shared = d.own;
    else d.known = read_rows(&owners, d.shared);
    klog::debug("play", "time per account: {} in the log, {} with {} homebrew(s) given to {}", d.own.size(), d.shared.size(),
                (unsigned)owners.n, (unsigned)owners.n_accounts);
    return d;
}

void shift(Days& d, int days)
{
    if (days <= 0) return;
    const size_t by = std::min<size_t>((size_t)days, 7);
    for (Rows* rows : { &d.shared, &d.own })
        for (PlayLogAccountDays& a : *rows) {
            std::copy_backward(a.day_s, a.day_s + 7 - by, a.day_s + 7);
            std::fill(a.day_s, a.day_s + by, 0u);
        }
}

const Rows& finished(const Days& d, const std::string& date, const std::string& since)
{
    return !since.empty() && date >= since ? d.shared : d.own;
}

}   // namespace account_time

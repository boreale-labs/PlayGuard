// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/game_sessions_flow.hpp"

#include <aurore.hpp>
#include <chrono>
#include <vector>

#include "action/homebrews.hpp"
#include "core/play_journal.h"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

namespace game_sessions_flow
{

namespace
{
int weekday_of(uint64_t at)
{
    const TimeRule* rule = time_console_rule();
    LocalTime t;
    return rule && rule->to_local(rule->ctx, at, &t) ? t.wday : -1;
}

// Off the UI thread. `told` hears the percentage when it moves; false from it
// ends the reading (the screen is gone, or the app is quitting).
Result read_log(game_sessions::Reader& reader, const std::function<bool(int)>& told)
{
    const auto started = std::chrono::steady_clock::now();
    int32_t index = 0, end = 0;
    bool cut  = false;
    Result rc = play_journal_range(0, &index, &end, &cut);
    if (R_FAILED(rc)) return rc;
    const int32_t from = index;
    PlayLogEvent events[PLAY_JOURNAL_CHUNK];
    while (index < end) {
        if (!told(static_cast<int>(static_cast<int64_t>(index - from) * 100 / (end - from)))) {
            klog::debug("sessions", "reading stopped at {} of {}: no longer wanted", index - from, end - from);
            return 0;
        }
        size_t n = 0;
        rc = play_journal_read(&index, end, events, &n);
        if (R_FAILED(rc)) return rc;
        reader.feed(events, n);
    }
    klog::debug("sessions", "play log: {} entries read in {} ms{}", end - from,
                std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - started).count(),
                cut ? ", the console dropped older ones" : "");
    return 0;
}
}   // namespace

void read(uint64_t id, const play_data::Key& account, const std::shared_ptr<bool>& alive, std::function<void(int percent)> on_progress,
          std::function<void(Result rc, std::shared_ptr<const game_sessions::Sessions>)> on_done)
{
    game_sessions::Reader::Setup setup;
    for (const uint64_t title : homebrews::groups().members(id)) setup.titles.insert(title);
    const auto& accounts = play_data::accounts();
    for (size_t i = 0; i < accounts.size(); i++) {
        setup.accounts.push_back({ accounts[i].uid[0], accounts[i].uid[1] });
        if (!account.empty() && play_data::key_of(&accounts[i]) == account) setup.only = static_cast<int>(i);
    }
    if (!account.empty() && setup.only < 0) {   // never everyone's in its place
        klog::warn("sessions", "account to read the sessions of not found");
        on_done(0, std::make_shared<const game_sessions::Sessions>());
        return;
    }
    setup.given      = !account.empty() && homebrews::owner(id) == account;
    setup.weekday_of = weekday_of;
    time_local_now(&setup.now, nullptr);
    klog::debug("sessions", "reading the sessions of {:016X}: {} title(s), {}{}", id, setup.titles.size(),
                account.empty() ? "every account" : "one account", setup.given ? ", given to it" : "");

    std::weak_ptr<bool> weak = alive;
    ui::in_background("game sessions", [setup = std::move(setup), weak, on_progress, on_done]() mutable {
        game_sessions::Reader reader(std::move(setup));
        int last        = -1;
        const Result rc = read_log(reader, [&](int percent) {
            if (weak.expired() || ui::quitting()) return false;
            if (percent != last) aurore::sync(ui::guarded(weak, [on_progress, percent]() { on_progress(percent); }));
            last = percent;
            return true;
        });
        if (weak.expired() || ui::quitting()) return;
        if (R_FAILED(rc)) klog::warn("sessions", "play log not read (0x{:08X})", static_cast<unsigned>(rc));
        auto found = R_SUCCEEDED(rc) ? std::make_shared<const game_sessions::Sessions>(reader.finish()) : nullptr;
        aurore::sync(ui::guarded(weak, [on_done, rc, found]() { on_done(rc, found); }));
    });
}

std::string who(const game_sessions::Session& session, uint64_t id)
{
    const auto& accounts = play_data::accounts();
    std::string names;
    for (size_t i = 0; i < accounts.size() && i < 31; i++)
        if (session.who & (1u << i)) names += (names.empty() ? "" : ", ") + std::string(accounts[i].nickname[0] ? accounts[i].nickname : "?");
    if (!names.empty()) return names;
    if (const play_data::Key given = homebrews::owner(id); !given.empty())
        return aurore::getStr("playguard/activity/homebrew/given", homebrews::account_name(given));
    return "playguard/activity/account_nobody"_i18n;
}

}   // namespace game_sessions_flow

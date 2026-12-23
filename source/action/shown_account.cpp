// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/shown_account.hpp"

#include <aurore.hpp>

#include "ui/play_ui.hpp"
#include "util/activity_summary.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

namespace shown_account
{

namespace
{
int  s_index   = -1;
bool s_started = false;
}   // namespace

void start()
{
    if (s_started) return;
    s_started = true;
    const auto& cfg = config::get();
    s_index = activity_summary::start_account(cfg.activity_account, cfg.activity_account_last, keys());
    klog::debug("tab", "activity: starts on account {} (setting: {})", s_index,
                cfg.activity_account == "last" ? "the last one" : cfg.activity_account.empty() ? "every account" : "one account");
}

const PlayAccount* get()
{
    const auto& list = play_data::accounts();
    return s_index >= 0 && s_index < (int)list.size() ? &list[(size_t)s_index] : nullptr;
}

int index()
{
    return get() ? s_index : -1;
}

play_data::Key key()
{
    return play_data::key_of(get());
}

std::shared_ptr<const PlayStats> stats()
{
    return play_data::shown(key());
}

void choose(int index)
{
    klog::info("tab", "activity: account shown {} -> {}", s_index, index);
    s_index = index;
    // The next run starts there, when Activity starts on the last one shown.
    auto& cfg = config::get();
    const std::string chosen = key();
    if (cfg.activity_account_last == chosen) return;
    cfg.activity_account_last = chosen;
    ui::save_config();
}

std::string label(const PlayAccount* account)
{
    if (!account) return "playguard/activity/account_all"_i18n;
    return account->nickname[0] ? std::string(account->nickname) : "?";
}

std::vector<std::string> keys()
{
    std::vector<std::string> all;
    for (const auto& account : play_data::accounts()) all.push_back(play_data::key_of(&account));
    return all;
}

}   // namespace shown_account

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/game_activity.hpp"
#include "activity/game_check_parts.hpp"

#include <algorithm>
#include <cstring>
#include <format>
#include <string>
#include <vector>

#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/game_cover.hpp"
#include "action/game_icons.hpp"
#include "action/game_rename.hpp"
#include "action/homebrews.hpp"
#include "action/play_data.hpp"
#include "action/rating_flow.hpp"
#include "action/rating_logic.hpp"
#include "activity/game_look_activity.hpp"
#include "activity/game_sessions_activity.hpp"
#include "ui/play_ui.hpp"
#include "util/activity_summary.hpp"
#include "util/perf.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

GameActivity::GameActivity(GameStat shown, std::shared_ptr<const PlayStats> play_stats, std::vector<unsigned char> cover,
                           play_data::Key whose, std::shared_ptr<const activity_history::History> archive)
    : game(shown), stats(std::move(play_stats)), history(std::move(archive)), icon_bytes(std::move(cover)),
      account(std::move(whose)), every_account(account.empty())
{
}

void GameActivity::onContentAvailable()
{
    klog::debug("game", "GameActivity: opened");
    perf::Timed timed("Game screen open");   // the diagnostic report's timings
    const std::string na = "cadran/common/unavailable"_i18n;
    const GameStat& g = this->game;

    this->show_look();
    look->setDetailText(ui::opens());
    look->registerClickAction([this](aurore::View*) {
        klog::debug("game", "tap: name and picture");
        this->look_opened = true;
        aurore::Application::pushActivity(new GameLookActivity(this->game));
        return true;
    });

    const bool windows = this->stats && this->stats->windows_ok;
    ui::set_visible(days.getView(), windows);
    if (windows) days->show(g.day_s, this->stats->day_wday);
    today->setText(windows ? ui::fmt_duration(g.today_s) : na);
    week->setText(windows ? ui::fmt_duration(g.week_s) : na);
    // The console's total, and what imports added to it, said apart.
    const activity_history::Totals archived = this->history ? this->history->figures(g.app_id, g.name) : activity_history::Totals();
    const uint64_t brought = archived.imported_s + archived.carried_s;
    total->setText(g.totals_ok || brought ? ui::fmt_duration((g.totals_ok ? g.total_s : 0) + brought) : na);
    if (brought) total_sub->setText(aurore::getStr("playguard/activity/imported_part", ui::fmt_duration(brought)));
    ui::set_visible(total_sub.getView(), brought > 0);
    this->show_played();
    this->month_list = this->months();
    if (!this->month_list.empty())
        months_cell->setDetailText(ui::opens(this->month_list.front().first + " · " + this->month_list.front().second));
    ui::set_visible(months_cell.getView(), !this->month_list.empty());
    months_cell->registerClickAction([this](aurore::View*) {
        klog::debug("game", "tap: months");
        aurore::Application::pushActivity(new GameListActivity("playguard/activity/section_months"_i18n, play_data::game_name(this->game), this->month_list, ""));
        return true;
    });
    sessions->setDetailText(ui::opens());
    sessions->registerClickAction([this](aurore::View*) {
        klog::debug("game", "tap: sessions");
        aurore::Application::pushActivity(new GameSessionsActivity(this->game.app_id, play_data::game_name(this->game), this->account));
        return true;
    });
    accounts->setDetailText(ui::opens());
    accounts->registerClickAction([this](aurore::View*) {
        klog::debug("game", "tap: accounts");
        const Accounts found = this->accounts_figures();
        aurore::Application::pushActivity(new GameListActivity("playguard/activity/section_accounts"_i18n, play_data::game_name(this->game), found.lines, found.note));
        return true;
    });
    this->dressed = std::make_unique<cadran::List>(this->getContentView(), true);
    this->dressed->apply({ { "ga_owner", "gamepad" }, { "ga_sessions", "history" }, { "ga_months", "calendar" },
                           { "ga_accounts", "user" }, { "ga_look", "pencil" } });

    // All time per user account: up to eight statistics and profile reads,
    // off the UI thread (the screen is up meanwhile).
    if (!g.totals_ok) {
        this->accounts_read = true;
        this->show_accounts();
        return;
    }
    std::weak_ptr<bool> weak = this->alive;
    // Every title a homebrew is shown for, added up per account.
    const std::vector<uint64_t> titles = homebrews::groups().members(g.app_id);
    ui::in_background("account play", [this, weak, titles]() {
        auto found = std::make_shared<std::vector<AccountPlay>>();
        Result rc = 0;
        for (const uint64_t title : titles) {
            if (ui::quitting()) return;
            AccountPlay read[PLAYSTATS_MAX_ACCOUNTS];
            Result one = 0;
            const size_t n = playstats_by_account(title, read, PLAYSTATS_MAX_ACCOUNTS, &one);
            if (R_FAILED(one)) rc = one;
            for (size_t i = 0; i < n; i++) {
                auto same = std::find_if(found->begin(), found->end(), [&](const AccountPlay& a) { return !strcmp(a.nickname, read[i].nickname); });
                if (same == found->end() || titles.size() == 1) {
                    found->push_back(read[i]);
                    continue;
                }
                same->total_s += read[i].total_s;
                same->launches += read[i].launches;
            }
        }
        if (ui::quitting()) return;
        aurore::sync(ui::guarded(weak, [this, found, rc]() {
            this->by_account  = *found;
            this->accounts_rc = rc;
            this->no_account  = found->empty() && R_SUCCEEDED(rc);
            this->accounts_read = true;
            this->show_accounts();
            this->show_owner();
        }));
    });
}

void GameActivity::show_owner()
{
    const uint64_t id = this->game.app_id;
    const play_data::Key who = homebrews::owner(id);
    // Given before an account had a figure for it: shown, so it can be taken back.
    const bool shown = play_data::accounts().size() > 1 && (this->no_account || !who.empty());
    klog::debug("game", "who plays it: {} (no account's figure {})", !shown ? "not asked" : who.empty() ? "nobody" : "an account", this->no_account);
    owner->setDetailText(ui::opens(homebrews::account_name(who)));
    ui::set_visible(owner.getView(), shown);
    this->dressed->sync();
    if (!shown || this->owner_ready) return;
    this->owner_ready = true;
    this->listener    = play_data::listen([this]() {
        this->show_owner();
        this->show_accounts();
    });
    owner->registerClickAction([this, id](aurore::View*) {
        homebrews::choose(id, play_data::game_name(this->game));
        return true;
    });
}

// Its name and its picture, chosen or its own.
void GameActivity::show_look()
{
    name->setText(play_data::game_name(this->game));
    if (!this->icon_bytes.empty()) icon->setImageFromMem(this->icon_bytes.data(), (int)this->icon_bytes.size());
    const u64 id = this->game.app_id;
    ui::set_visible_all({ { icon.getView(), !this->icon_bytes.empty() },
                          { look.getView(), game_rename::can_rename(id) || game_cover::can_choose(id) } });
}

void GameActivity::onResume()
{
    aurore::Activity::onResume();
    if (!this->look_opened) return;
    this->look_opened = false;
    if (const auto bytes = game_icons::bytes(this->game.app_id)) this->icon_bytes = *bytes;
    this->show_look();
}

// Under its name, small: when it was played, how many times it was started,
// its age rating by the console's organisation (the last game check) and
// whether the level in force blocks it.
void GameActivity::show_played()
{
    const GameStat& g = this->game;
    const auto line = [](const char* label, const std::string& value) {
        return aurore::getStr("playguard/activity/figure_line", aurore::getStr(label), value);
    };
    last->setSingleLine(false);
    first->setSingleLine(false);
    rating->setSingleLine(false);
    if (g.totals_ok) {
        last->setText(line("playguard/activity/last", g.last_played ? ui::when_text(g.last_played) : "—"));
        first->setText(line("playguard/activity/first", g.first_played ? ui::when_text(g.first_played) : "—") + " · " +
                       line("playguard/activity/launches", std::to_string(g.launches)));
    }
    std::string rated;
    bool blocked = false;
    const GameFacts* facts = rating_flow::facts_of(g.app_id);
    const bool from_tool = facts && facts->installer;
    if (from_tool) installer->setText(game_check_parts::installer_text(*facts));
    ui::set_visible(installer.getView(), from_tool);
    if (facts) {
        PctlStatus st = {};
        pctl_status_fetch(&st);
        rated = rating_flow::game_rating(st, *facts);
        const int age = st.safety_level_ok ? rating_flow::level_age(st, st.safety_level) : -1;
        blocked = !rated.empty() && age > 0 && rating_logic::blocked(*facts, st.rating_org, (uint8_t)age);
        if (blocked) rated = aurore::getStr("playguard/activity/rating_blocked", rated);
    }
    if (!rated.empty()) rating->setText(line("playguard/activity/rating", rated));
    rating->setThemeColor("textColor", blocked ? "cadran/amber" : "cadran/text2");
    ui::set_visible_all({ { last.getView(), g.totals_ok }, { first.getView(), g.totals_ok }, { rating.getView(), !rated.empty() } });
}

GameActivity::~GameActivity()
{
    if (this->owner_ready) play_data::unlisten(this->listener);
}

// The last twelve months the archive holds for the game, newest first (this
// month's with today's play: the archive never holds today).
GameListActivity::Lines GameActivity::months() const
{
    constexpr size_t SHOWN = 12;
    std::vector<activity_history::MonthTotal> list =
        this->history ? this->history->months(this->game.app_id, this->game.name) : std::vector<activity_history::MonthTotal>();
    if (this->history && this->stats && this->stats->windows_ok && this->game.today_s) {
        const auto& t = this->history->today;
        bool found = false;
        for (auto& m : list)
            if (m.year == t.year && m.month == t.month) {
                m.seconds += this->game.today_s;
                found = true;
            }
        if (!found) list.push_back({ t.year, t.month, this->game.today_s });
    }
    GameListActivity::Lines out;
    for (size_t i = 0; i < list.size() && i < SHOWN; i++) {
        const auto& m = list[list.size() - 1 - i];
        out.push_back({ aurore::getStr(std::format("cadran/months/{}", m.month)) + " " + std::to_string(m.year), ui::fmt_duration(m.seconds) });
    }
    return out;
}

// The line's value: who played it, by name.
void GameActivity::show_accounts()
{
    const Accounts found = this->accounts_figures();
    std::string who;
    constexpr size_t NAMED = 2;
    for (size_t i = 0; i < found.lines.size() && i < NAMED; i++) who += (i ? ", " : "") + found.lines[i].first;
    if (found.lines.size() > NAMED) who += "…";
    accounts->setDetailText(ui::opens(who));
}

GameActivity::Accounts GameActivity::accounts_figures() const
{
    const GameStat& g = this->game;
    const Result rc = this->accounts_rc;
    Accounts out;
    if (!this->accounts_read) {
        out.note = "playguard/activity/loading"_i18n;
        return out;
    }
    for (const AccountPlay& a : by_account)
        out.lines.push_back({ a.nickname[0] ? std::string(a.nickname) : "?",
                              aurore::getStr("playguard/activity/account_value", ui::fmt_duration(a.total_s), (int)a.launches) });
    // The game's own total less the accounts': time with no account chosen
    // (some games never ask) or on an account deleted since. Only against
    // every account's total (one account's is already its own), and the
    // accounts read.
    const bool comparable = this->every_account && g.totals_ok && R_SUCCEEDED(rc);
    uint64_t nobody = comparable ? activity_summary::unattributed_s(g.total_s, by_account.data(), by_account.size()) : 0;
    const play_data::Key who = homebrews::owner(g.app_id);
    // In one account's figures, a homebrew given to it is there whole.
    if (!this->every_account && !who.empty() && by_account.empty()) nobody = g.total_s;
    // A homebrew's, given to an account: said as the parent's choice.
    if (nobody)
        out.lines.push_back({ who.empty() ? "playguard/activity/account_nobody"_i18n
                                          : aurore::getStr("playguard/activity/homebrew/given", homebrews::account_name(who)),
                              ui::fmt_duration(nobody) });
    if (!g.totals_ok) out.note = "playguard/activity/accounts_none"_i18n;
    else if (by_account.empty() && R_FAILED(rc)) out.note = "playguard/activity/err_stats"_i18n + " — " + ui::rc_text(rc);
    else if (by_account.empty() && !nobody) out.note = "playguard/activity/accounts_none"_i18n;
    return out;
}

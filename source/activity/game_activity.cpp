// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/game_activity.hpp"

#include <algorithm>
#include <cstring>
#include <format>
#include <string>
#include <vector>

#include "action/game_cover.hpp"
#include "action/game_icons.hpp"
#include "action/game_rename.hpp"
#include "action/homebrews.hpp"
#include "action/play_data.hpp"
#include "action/rating_flow.hpp"
#include "action/rating_logic.hpp"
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
    accounts_note->setSingleLine(false);
    const std::string na = "cadran/common/unavailable"_i18n;
    const GameStat& g = this->game;

    this->show_name();
    this->show_picture();

    const bool windows = this->stats && this->stats->windows_ok;
    ui::set_visible(days.getView(), windows);
    if (windows) days->show(g.day_s, this->stats->day_wday);
    today->setDetailText(windows ? ui::fmt_duration(g.today_s) : na);
    week->setDetailText(windows ? ui::fmt_duration(g.week_s) : na);
    // The console's total, and what imports added to it, said apart.
    const activity_history::Totals archived = this->history ? this->history->figures(g.app_id, g.name) : activity_history::Totals();
    if (const uint64_t brought = archived.imported_s + archived.carried_s)
        total->setDetailText(aurore::getStr("playguard/activity/total_imported", ui::fmt_duration((g.totals_ok ? g.total_s : 0) + brought),
                                            ui::fmt_duration(brought)));
    else
        total->setDetailText(g.totals_ok ? ui::fmt_duration(g.total_s) : na);
    this->show_months();
    launches->setDetailText(g.totals_ok ? std::to_string(g.launches) : na);
    first->setDetailText(g.totals_ok && g.first_played ? ui::time_text(g.first_played) : "—");
    last->setDetailText(g.totals_ok && g.last_played ? ui::time_text(g.last_played) : "—");
    sessions->setDetailText(ui::opens());
    sessions->registerClickAction([this](aurore::View*) {
        klog::debug("game", "tap: sessions");
        aurore::Application::pushActivity(new GameSessionsActivity(this->game.app_id, play_data::game_name(this->game), this->account));
        return true;
    });
    // Its age rating by the console's organisation (the last game check), and
    // whether the level in force blocks it.
    std::string rated;
    if (const GameFacts* facts = rating_flow::facts_of(g.app_id)) {
        PctlStatus st = {};
        pctl_status_fetch(&st);
        rated = rating_flow::game_rating(st, *facts);
        const int age = st.safety_level_ok ? rating_flow::level_age(st, st.safety_level) : -1;
        if (!rated.empty() && age > 0 && rating_logic::blocked(*facts, st.rating_org, (uint8_t)age))
            rated = aurore::getStr("playguard/activity/rating_blocked", rated);
    }
    rating->setDetailText(rated);
    ui::set_visible(rating.getView(), !rated.empty());

    // All time per user account: up to eight statistics and profile reads,
    // off the UI thread (the screen is up meanwhile, the note says so).
    accounts_note->setText("playguard/activity/loading"_i18n);
    if (!g.totals_ok) {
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

// Its name, and the lines that change it: a title of the console's own keeps
// its own.
void GameActivity::show_name()
{
    const std::string shown = play_data::game_name(this->game), own = game_rename::original(this->game);
    const bool renamed = shown != own && !game_rename::chosen(this->game.app_id, play_data::known_name(this->game)).empty();
    klog::debug("game", "name shown: {}", renamed ? "the one chosen" : "its own");
    name->setText(shown);
    restore->setDetailText(own);
    ui::set_visible_all({ { rename.getView(), game_rename::can_rename(this->game.app_id) },
                          { restore.getView(), renamed }, { rename_note.getView(), renamed } });
    if (this->rename_ready) return;
    this->rename_ready = true;
    rename_note->setSingleLine(false);
    rename->setDetailText(ui::opens(""));
    rename->registerClickAction([this](aurore::View*) {
        klog::debug("game", "tap: rename");
        game_rename::ask(this->game, ui::guarded(this->alive, [this]() { this->show_name(); }));
        return true;
    });
    restore->registerClickAction([this](aurore::View*) {
        klog::debug("game", "tap: original name");
        // Next frame: the line whose action runs now goes away.
        aurore::sync(ui::guarded(this->alive, [this]() {
            game_rename::restore(this->game, ui::guarded(this->alive, [this]() { this->show_name(); }));
        }));
        return true;
    });
}

void GameActivity::show_picture()
{
    const u64 id = this->game.app_id;
    const bool offered = game_cover::can_choose(id), chosen = !game_cover::source(id).empty();
    klog::debug("game", "picture shown: {} ({} bytes)", chosen ? "the one chosen" : "its own", this->icon_bytes.size());
    if (!this->icon_bytes.empty()) icon->setImageFromMem(this->icon_bytes.data(), (int)this->icon_bytes.size());
    ui::set_visible_all({ { icon.getView(), !this->icon_bytes.empty() }, { picture.getView(), offered },
                          { picture_restore.getView(), offered && chosen }, { picture_note.getView(), offered && chosen } });
    if (this->picture_ready) return;
    this->picture_ready = true;
    picture_note->setSingleLine(false);
    picture->setDetailText(ui::opens(""));
    // Its cover from Atlas may come, or go, while the screen is open.
    this->picture_listener = play_data::listen([this, id]() {
        const auto bytes = game_icons::bytes(id);
        if (!bytes || *bytes == this->icon_bytes) return;
        this->icon_bytes = *bytes;
        this->show_picture();
    });
    // Once its new picture, or its own again, is read.
    const auto shown = ui::guarded(this->alive, [this, id]() {
        const auto bytes = game_icons::bytes(id);
        this->icon_bytes = bytes ? *bytes : std::vector<unsigned char>();
        this->show_picture();
    });
    picture->registerClickAction([this, shown](aurore::View*) {
        klog::debug("game", "tap: change the picture");
        game_cover::ask(this->game, shown);
        return true;
    });
    picture_restore->registerClickAction([this, shown](aurore::View*) {
        klog::debug("game", "tap: original picture");
        // Next frame: the line whose action runs now goes away.
        aurore::sync(ui::guarded(this->alive, [this, shown]() { game_cover::restore(this->game, shown); }));
        return true;
    });
}

GameActivity::~GameActivity()
{
    if (this->owner_ready) play_data::unlisten(this->listener);
    if (this->picture_ready) play_data::unlisten(this->picture_listener);
}

// The last twelve months the archive holds for the game, newest first (this
// month's with today's play: the archive never holds today).
void GameActivity::show_months()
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
    for (size_t i = 0; i < list.size() && i < SHOWN; i++) {
        const auto& m = list[list.size() - 1 - i];
        auto* cell = new aurore::DetailCell();
        cell->setFocusable(false);
        cell->setText(aurore::getStr(std::format("cadran/months/{}", m.month)) + " " + std::to_string(m.year));
        cell->setDetailText(ui::fmt_duration(m.seconds));
        months->addView(cell);
    }
    ui::set_visible_all({ { months_header.getView(), !list.empty() }, { months.getView(), !list.empty() } });
}

void GameActivity::show_accounts()
{
    const GameStat& g = this->game;
    const Result rc = this->accounts_rc;
    accounts->clearViews();
    for (const AccountPlay& a : by_account) {
        auto* cell = new aurore::DetailCell();
        cell->setFocusable(false);
        cell->setText(a.nickname[0] ? std::string(a.nickname) : "?");
        cell->setDetailText(aurore::getStr("playguard/activity/account_value", ui::fmt_duration(a.total_s), (int)a.launches));
        accounts->addView(cell);
    }
    // The game's own total less the accounts': time with no account chosen
    // (some games never ask) or on an account deleted since. Only against
    // every account's total (one account's is already its own), and the
    // accounts read.
    const bool comparable = this->every_account && g.totals_ok && R_SUCCEEDED(rc);
    uint64_t nobody = comparable ? activity_summary::unattributed_s(g.total_s, by_account.data(), by_account.size()) : 0;
    const play_data::Key who = homebrews::owner(g.app_id);
    // In one account's figures, a homebrew given to it is there whole.
    if (!this->every_account && !who.empty() && by_account.empty()) nobody = g.total_s;
    if (nobody) {
        auto* cell = new aurore::DetailCell();
        cell->setFocusable(false);
        // A homebrew's, given to an account: said as the parent's choice.
        cell->setText(who.empty() ? "playguard/activity/account_nobody"_i18n
                                  : aurore::getStr("playguard/activity/homebrew/given", homebrews::account_name(who)));
        cell->setDetailText(ui::fmt_duration(nobody));
        accounts->addView(cell);
    }
    std::string note;
    if (!g.totals_ok) note = "playguard/activity/accounts_none"_i18n;
    else if (by_account.empty() && R_FAILED(rc)) note = "playguard/activity/err_stats"_i18n + " — " + ui::rc_text(rc);
    else if (by_account.empty() && !nobody) note = "playguard/activity/accounts_none"_i18n;
    accounts_note->setText(note);
    ui::set_visible(accounts_note.getView(), !note.empty());
}

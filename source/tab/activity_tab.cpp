// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "ui/keys.hpp"
#include "tab/activity_tab.hpp"

#include <algorithm>
#include <format>
#include <string>
#include <vector>

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/util/text.hpp>

#include "util/activity_archive.hpp"
#include "action/activity_import.hpp"
#include "action/export_flow.hpp"
#include "action/game_icons.hpp"
#include "action/group_activity.hpp"
#include "action/homebrews.hpp"
#include "action/outside_watch.hpp"
#include "action/play_data.hpp"
#include "action/shown_account.hpp"
#include "activity/game_activity.hpp"
#include "activity/games_activity.hpp"
#include "activity/homebrews_activity.hpp"
#include "activity/play_detail_screens.hpp"
#include "ui/play_ui.hpp"
#include "util/activity_summary.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;

namespace
{
// Coming back to the tab (after a dialog, the sort picker …) within this time
// reuses the last read instead of walking the activity log again.
constexpr auto MAX_AGE = std::chrono::seconds(60);
constexpr size_t CARDS = 4;
constexpr float  WEEK_BAR_MAX = 56.0f;
constexpr float  SPARK_MAX = 40.0f;
// The accounts' avatars, in turn (no picture of theirs is read).
const char* const AVATARS[] = { "cadran/avatar0", "cadran/avatar1", "cadran/avatar2", "cadran/avatar3" };

// Whose play time is shown (activity_scope), for this run.
std::string s_scope = activity_scope::HERE;

// What Activity starts on (config's activity_account): the last one shown,
// every account or one.
std::string default_label(const std::string& setting)
{
    if (setting == "last") return "playguard/activity/account_last"_i18n;
    const auto& list = play_data::accounts();
    const int i = activity_summary::start_account(setting, "", shown_account::keys());
    return shown_account::label(i >= 0 ? &list[i] : nullptr);
}

// Seven bars, oldest first, today last (teal); `values[k]`: k days ago.
template <typename T>
void show_bars(const std::vector<aurore::View*>& bars, const T* values, float most)
{
    uint64_t top = 0;
    for (int k = 0; k < 7; k++) top = std::max<uint64_t>(top, values[k]);
    for (size_t i = 0; i < bars.size() && i < 7; i++) {
        const uint64_t v = values[6 - i];
        bars[i]->setHeight(v && top ? std::max(4.0f, most * (float)v / (float)top) : 3.0f);
        bars[i]->setThemeColor("backgroundColor", i == 6 ? "cadran/teal_fill" : "cadran/bar");
    }
}
}   // namespace

ActivityTab::ActivityTab()
    : TabBase("xml/tab/activity.xml"), list(this)
{
    this->list.apply({ { "ac_account_default", "user" }, { "ac_games", "list" }, { "ac_summary", "activity" }, { "ac_hours", "timer" },
                       { "ac_homebrews", "gamepad" } });
    this->build_cards();
    period_chip->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "activity: period picker opened (now {})", this->period);
        this->choose_period();
        return true;
    });
    // A day-by-day file, or the other system's, into the archive.
    import_chip->registerClickAction([](aurore::View*) {
        klog::info("tab", "activity: import started");
        activity_import::start();
        return true;
    });
    // The figures to the SD card.
    export_chip->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "activity: export asked (period {}, account {})", this->period, shown_account());
        this->export_to_sd();
        return true;
    });
    this->build_chips();
    scope_chip->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "activity: scope picker opened");
        this->choose_scope();
        return true;
    });
    this->group = std::make_unique<ActivityGroupPanel>(group_box.getView(), [this](const std::string& scope) { this->set_scope(scope); });

    status->setSingleLine(false);
    capped->setSingleLine(false);
    note->setSingleLine(false);
    // Ⓧ reads the data again, however recent the last read.
    this->registerAction("playguard/hints/refresh"_i18n, keys::REFRESH, [this](aurore::View*) {
        klog::debug("tab", "activity: data read again (X)");
        this->pt_read = false;   // the limits too
        this->fetch(true);
        if (this->group_scope()) this->fetch_group();
        return true;
    });
    account_default->registerClickAction([this](aurore::View*) {
        // The last one shown, every account, then each account.
        const auto& accounts = play_data::accounts();
        const std::vector<std::string> keys = shown_account::keys();
        std::vector<std::string> labels = { "playguard/activity/account_last"_i18n, shown_account::label(nullptr) };
        for (const auto& a : accounts) labels.push_back(shown_account::label(&a));
        const std::string& setting = config::get().activity_account;
        const int selected = setting == "last" ? 0 : activity_summary::start_account(setting, "", keys) + 2;
        ui::pick("playguard/activity/account_default"_i18n, labels, selected, [this, keys, selected](int index) {
            klog::info("tab", "activity: start account, choice {} -> {}", selected, index);
            config::get().activity_account = index == 0 ? "last" : index == 1 ? "" : keys[index - 2];
            ui::save_config();
            this->account_default->setDetailText(default_label(config::get().activity_account));
        });
        return true;
    });
    games->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "activity: all games opened (period {}, account {})", this->period, shown_account::index());
        // Every game of the period, as a list or as covers, on its own screen.
        aurore::Application::pushActivity(new GamesActivity(this->period, shown_account::index()));
        return true;
    });
    summary->setDetailText(ui::opens());
    summary->registerClickAction([](aurore::View*) {
        klog::debug("tab", "activity: summary opened");
        aurore::Application::pushActivity(new PlaySummaryScreen());
        return true;
    });
    hours->setDetailText(ui::opens());
    hours->registerClickAction([](aurore::View*) {
        klog::debug("tab", "activity: play hours opened");
        aurore::Application::pushActivity(new PlayHoursScreen());
        return true;
    });
    homebrews->registerClickAction([](aurore::View*) {
        klog::debug("tab", "activity: who plays the homebrews opened");
        aurore::Application::pushActivity(new HomebrewsActivity());
        return true;
    });
    this->period = config::get().activity_period;
    this->listener = play_data::listen([this]() {
        if (!ui::on_top(this->getParentActivity())) {
            klog::verbose("tab", "activity: new play data while a screen is over the tab, rebuild later");
            this->stale = true;
            return;
        }
        klog::debug("tab", "activity: new play data, rebuild");
        this->rebuild();
        if (this->group_scope()) this->fetch_group();
    });
    // The account it starts on, once per run (the sidebar keeps the one chosen).
    shown_account::start();
    // No account to choose between on a console with one (or none listed).
    ui::set_visible(account_default.getView(), play_data::accounts().size() > 1);
    account_default->setDetailText(default_label(config::get().activity_account));
    // An account not seen before (a fresh play record is a known trick).
    new_account->setSingleLine(false);
    const std::string fresh = text::join(outside_watch::new_account_lines(), "\n");
    new_account->setText(fresh);
    ui::set_visible(new_account, !fresh.empty());
    ui::set_visible(progress.getView(), false);
    this->rebuild();
}

ActivityTab::~ActivityTab()
{
    play_data::unlisten(this->listener);
}

void ActivityTab::show_account(int index)
{
    shown_account::choose(index);
    this->rebuild();
    if (!play_data::fresh(shown_account::key(), MAX_AGE)) this->fetch(false);
}

int ActivityTab::shown_account()
{
    return shown_account::index();
}

std::shared_ptr<const PlayStats> ActivityTab::shown_data()
{
    return shown_account::stats();
}

void ActivityTab::refresh()
{
    perf::Timed timed("Activity refresh");   // the diagnostic report's timings
    klog::verbose("tab", "activity: refresh (period {}, account {}, stale {})", this->period, shown_account::index(), this->stale);
    this->list.sync();
    cadran::set_pill("");
    // The period, as All games may have changed it.
    if (this->period != config::get().activity_period) {
        klog::debug("tab", "activity: period changed elsewhere {} -> {}", this->period, config::get().activity_period);
        this->period = config::get().activity_period;
        this->stale = true;
    }
    if (this->stale) {
        // Back on top: next frame, once Aurore has put the focus back.
        this->stale = false;
        aurore::sync(ui::guarded(this->alive, [this]() { this->rebuild(); }));
    }
    // The linked consoles answer while the screen is away: read again.
    this->apply_scope();
    if (this->group_scope()) this->fetch_group();
    if (play_data::fresh(shown_account::key(), MAX_AGE)) return;
    this->fetch(false);
}

bool ActivityTab::group_scope() const
{
    return s_scope != activity_scope::HERE;
}

void ActivityTab::apply_scope()
{
    const bool linked = group_activity::available();
    if (!linked && this->group_scope()) {
        klog::info("tab", "activity: no linked console left: back to this console");
        s_scope = activity_scope::HERE;
    }
    const auto data = group_activity::latest();
    if (data && this->group_scope() && !activity_scope::exists(*data, s_scope)) {
        klog::info("tab", "activity: what was chosen is gone: all linked consoles");
        s_scope = activity_scope::ALL;
    }
    const bool here = !this->group_scope();
    ui::set_visible(scope_chip.getView(), linked);
    if (linked) scope_label->setText(activity_scope::label(data.get(), s_scope));
    // The account chips, the import, the export and the screens behind the
    // figures are this console's.
    for (aurore::Box* chip : this->chips) ui::set_visible(chip, here);
    ui::set_visible_all({ { import_chip.getView(), here }, { export_chip.getView(), here }, { local_box.getView(), here },
                          { games.getView(), here }, { note.getView(), here }, { group_box.getView(), !here },
                          { account_default.getView(), here && play_data::accounts().size() > 1 } });
    if (!here) {
        ui::set_visible_all({ { summary.getView(), false }, { hours.getView(), false }, { homebrews.getView(), false },
                              { progress.getView(), false }, { capped, false }, { status, false }, { new_account, false } });
        this->group->show(data, s_scope, this->period);
    } else {
        ui::set_visible(new_account, !new_account->getFullText().empty());
    }
}

void ActivityTab::choose_scope()
{
    const auto data = group_activity::latest();
    if (!data) {
        // The names of the consoles and persons come with the read.
        group_activity::fetch(ui::guarded(this->alive, [this]() {
            if (group_activity::latest()) this->choose_scope();
        }));
        return;
    }
    const auto scopes = activity_scope::list(*data);
    std::vector<std::string> labels;
    int selected = 0;
    for (size_t i = 0; i < scopes.size(); i++) {
        labels.push_back(scopes[i].second);
        if (scopes[i].first == s_scope) selected = (int)i;
    }
    ui::pick("playguard/activity/group/pick"_i18n, labels, selected, ui::guarded(this->alive, [this, scopes](int index) {
        if (index < 0 || index >= (int)scopes.size()) return;
        this->set_scope(scopes[index].first);
    }));
}

void ActivityTab::set_scope(const std::string& scope)
{
    if (scope == s_scope) return;
    klog::info("tab", "activity: scope changed ({} -> {})", s_scope.substr(0, 2), scope.substr(0, 2));
    s_scope = scope;
    this->rebuild();
    if (this->group_scope()) this->fetch_group();
    aurore::Application::giveFocus(scope_chip.getView());
}

void ActivityTab::fetch_group()
{
    if (!group_activity::available()) return;
    // A person's games are told per account: this console's accounts of
    // theirs are read on their own.
    const auto data = group_activity::latest();
    if (data && s_scope.starts_with("p:") && !data->consoles.empty())
        for (const group_activity::Person& p : data->persons) {
            if (p.name != s_scope.substr(2)) continue;
            for (const PlayAccount& a : play_data::accounts()) {
                const std::string uid = std::format("{:016x}{:016x}", a.uid[0], a.uid[1]);
                if (p.who.accounts.count({ data->consoles[0].id, uid }) && !play_data::fresh(play_data::key_of(&a), MAX_AGE))
                    play_data::fetch(&a);
            }
        }
    if (!play_data::fresh("", MAX_AGE) && !play_data::busy("")) play_data::fetch(nullptr);
    group_activity::fetch(ui::guarded(this->alive, [this]() {
        if (!ui::on_top(this->getParentActivity())) {
            this->stale = true;
            return;
        }
        this->apply_scope();
    }));
}

void ActivityTab::fetch(bool shown)
{
    // A long log takes a few seconds. What is known stays on screen meanwhile
    // (the last read, this run's or the last run's), so a read of its own is
    // silent; Ⓧ, or nothing to show yet, gets the spinner.
    const bool nothing = !shown_account::stats();
    klog::debug("tab", "activity: read asked (spinner {}, nothing shown yet {})", shown, nothing);
    if (shown) this->spinner = true;
    if ((shown || nothing) && !this->group_scope()) {
        ui::set_visible(progress.getView(), true);
        ui::set_visible(status, false);
    }
    play_data::fetch(shown_account::get());   // one read per account at a time
}

void ActivityTab::rebuild()
{
    perf::Timed timed("Activity rebuild");   // the diagnostic report's timings
    const PlayAccount* who = shown_account::get();
    const bool reading = play_data::busy(play_data::key_of(who));
    if (!reading) this->spinner = false;
    const std::shared_ptr<const PlayStats> data = shown_account::stats();
    this->kept = data;   // the cards point into it
    struct Scope   // after the figures below have set what is in sight
    {
        ActivityTab* tab;
        ~Scope() { tab->apply_scope(); }
    } const scope{ this };
    // Who plays the homebrews: once one was played, on a console with accounts to choose from.
    const size_t given_to_none = homebrews::without_account();
    ui::set_visible(homebrews.getView(), given_to_none > 0 || !homebrews::list().empty());
    homebrews->setDetailText(given_to_none ? ui::opens(aurore::getStr("playguard/activity/homebrew/without", (int)given_to_none)) : ui::opens());
    if (!data) {
        klog::verbose("tab", "activity: rebuild with nothing read yet (reading {})", reading);
        // Nothing read for this account yet: no figures, not the previous ones.
        this->extra = activity_summary::Extra();
        this->history.reset();
        for (Card& c : this->cards) c.game = nullptr;
        games->setDetailText(ui::opens());
        ui::set_visible(capped, false);
        ui::set_visible_all({ { summary.getView(), false }, { hours.getView(), false } });
        ui::set_visible(progress.getView(), reading);
        this->show_top();
        return;
    }
    const PlayStats& s = *data;
    klog::debug("tab", "activity: rebuild with {} games (truncated {}, windows ok {}, rc 0x{:x})", s.count, s.truncated, s.windows_ok, (unsigned)s.rc);
    if (R_FAILED(s.rc)) klog::error("tab", "activity: the game list could not be read, rc 0x{:x}", (unsigned)s.rc);
    this->history = play_data::history(play_data::key_of(who));
    this->extra   = activity_summary::make_extra(s, this->history.get());

    // The games played in the chosen period: All games lists them.
    size_t played = 0;
    for (uint32_t i = 0; i < s.count; i++)
        if (activity_summary::value(s.games[i], this->period, &this->extra) > 0) played++;
    if (this->period == Year || this->period == History || this->period == AllTime)
        for (const GameStat& g : this->extra.games)
            if (activity_summary::value(g, this->period, &this->extra) > 0) played++;
    games->setDetailText(ui::opens(std::to_string(played)));
    ui::set_visible(progress.getView(), reading && this->spinner);
    // Under it: the games the read itself could not hold (PLAYSTATS_MAX),
    // which the totals above miss too.
    capped->setText(s.truncated ? aurore::getStr("playguard/activity/truncated", PLAYSTATS_MAX) : std::string());
    ui::set_visible(capped, s.truncated);

    // Behind their lines: the days one by one with the period's figures, and
    // the hours of the last 7 days.
    ui::set_visible_all({ { summary.getView(), s.windows_ok || played > 0 }, { hours.getView(), activity_summary::hours(s).known } });
    this->show_status(s, played == 0);
    this->show_top();
}

// Under All games: why it is empty, or what could not be read.
void ActivityTab::show_status(const PlayStats& s, bool none_played)
{
    const int p = this->period;
    std::string text;
    bool error = true;
    if (R_FAILED(s.rc))
        text = "playguard/activity/err_list"_i18n + " — " + ui::rc_text(s.rc);
    else if (p != AllTime && !activity_summary::period_read(s, p, &this->extra))
        text = p == Year || p == History ? "playguard/activity/err_archive"_i18n
                                         : "playguard/activity/err_log"_i18n + " — " + ui::rc_text(s.events_rc);
    else if (p == AllTime && R_FAILED(s.stats_rc))
        text = "playguard/activity/err_stats"_i18n + " — " + ui::rc_text(s.stats_rc);
    else if (none_played) {
        text  = aurore::getStr(std::format("playguard/activity/none/{}", p));
        error = false;
    }
    status->setText(text);
    status->setThemeColor("textColor", error ? "cadran/amber" : "cadran/text3");
    ui::set_visible(status, !text.empty());
}

const PtState& ActivityTab::play_timer()
{
    const auto now = std::chrono::steady_clock::now();
    if (!this->pt_read || now - this->pt_at > MAX_AGE) {
        pctl_play_timer_query(&this->pt);
        klog::verbose("tab", "activity: limits read (valid {}, firmware ok {})", this->pt.valid, this->pt.fw_supported);
        this->pt_read = true;
        this->pt_at   = now;
    }
    return this->pt;
}

void ActivityTab::choose_period()
{
    // The next visit starts there.
    shown_account::pick_period([this]() {
        this->period = config::get().activity_period;
        this->rebuild();
    });
}

void ActivityTab::build_cards()
{
    namespace kit = cadran::kit;
    // The game cards, built once, two rows of two; filled by show_top().
    aurore::Box* row = nullptr;
    for (size_t i = 0; i < CARDS; i++) {
        Card c;
        c.box = kit::card(true, true);
        c.box->setAxis(aurore::Axis::ROW);
        c.box->setAlignItems(aurore::AlignItems::CENTER);
        c.box->setPadding(14, 22, 14, 14);
        c.box->setMarginBottom(12);
        if (i % 2 == 0) c.box->setMarginRight(12);
        // The cover's well until the icon is read (breathing meanwhile), the
        // icon itself once it is.
        c.icon = new WaitingImage();
        c.icon->setWidth(60);
        c.icon->setHeight(60);
        c.icon->setCornerRadius(cadran::kit::corner(cadran::kit::RADIUS_ICON));
        c.icon->setThemeColor("backgroundColor", "cadran/surf2");
        c.icon->setMarginRight(16);
        c.icon->setScalingType(aurore::ImageScalingType::FIT);
        c.box->addView(c.icon);
        auto* text = new aurore::Box(aurore::Axis::COLUMN);
        text->setGrow(1.0f);
        text->setWidth(0);
        c.name = kit::label("", 19);
        c.name->setSingleLine(true);
        text->addView(c.name);
        // On two lines when a language needs them.
        auto* line = new aurore::Box(aurore::Axis::ROW);
        line->setAlignItems(aurore::AlignItems::FLEX_START);
        line->setMarginTop(4);
        c.today = new CadranDigits();
        c.today->setFontSize(15);
        c.today->setMarginTop(1);
        c.today->setMarginRight(6);
        c.today->setShrink(0);
        line->addView(c.today);
        c.rest = kit::label("", 15, "cadran/text2");
        c.rest->setGrow(1.0f);
        c.rest->setWidth(0);
        line->addView(c.rest);
        text->addView(line);
        // Against the week before, as the week's tile says it: a caret, the
        // amount and "vs last week".
        c.grew_row = new aurore::Box(aurore::Axis::ROW);
        c.grew_row->setAlignItems(aurore::AlignItems::CENTER);
        c.grew_row->setMarginTop(2);
        CadranIcon* up = kit::icon("caret-up", 14, "cadran/amber");
        up->setMarginRight(4);
        c.grew_row->addView(up);
        c.grew = kit::label("", 15, "cadran/amber");
        c.grew->setGrow(1.0f);   // on two lines where a language needs them
        c.grew->setWidth(0);
        c.grew_row->addView(c.grew);
        c.grew_row->setVisibility(aurore::Visibility::GONE);
        text->addView(c.grew_row);
        c.box->addView(text);
        auto* spark = new aurore::Box(aurore::Axis::ROW);
        spark->setAlignItems(aurore::AlignItems::FLEX_END);
        spark->setHeight(SPARK_MAX);
        spark->setMarginLeft(12);
        for (int k = 0; k < 7; k++) {
            c.bars[k] = new aurore::Box();
            c.bars[k]->setWidth(8);
            c.bars[k]->setHeight(3);
            c.bars[k]->setCornerRadius(3);
            if (k < 6) c.bars[k]->setMarginRight(3);
            spark->addView(c.bars[k]);
        }
        c.box->addView(spark);
        if (i % 2 == 0) {
            row = new aurore::Box(aurore::Axis::ROW);
            row->setAlignItems(aurore::AlignItems::STRETCH);
            games_grid->addView(row);
        }
        row->addView(c.box);
        // The game's own screen, as All games opens it.
        c.box->registerClickAction([this, i](aurore::View*) {
            const auto data = shown_data();
            const GameStat* g = this->cards[i].game;
            klog::debug("tab", "activity: game card {} pressed (app {:016x}, data {})", i, g ? (unsigned long long)g->app_id : 0ULL, data != nullptr);
            if (!data || !g) return true;
            std::vector<unsigned char> bytes;
            if (const auto b = game_icons::bytes(g->app_id)) bytes = *b;
            aurore::Application::pushActivity(new GameActivity(*g, data, std::move(bytes), shown_account::key(), this->history));
            return true;
        });
        this->cards.push_back(c);
    }

    // In the games' place when none was played over the period.
    this->empty = kit::empty("gamepad");
    this->empty.text->setText("playguard/cadran/activity/empty_note"_i18n);
    this->see_all = kit::chip("playguard/cadran/activity/see_all"_i18n, 44);
    this->empty.box->setMarginBottom(12);
    this->see_all->setMarginTop(18);
    this->see_all->registerClickAction([this](aurore::View*) {
        klog::info("tab", "activity: period {} -> all time (see all)", this->period);
        this->period = AllTime;
        config::get().activity_period = AllTime;   // as the period's own picker
        ui::save_config();
        this->rebuild();
        if (this->empty.box->getVisibility() != aurore::Visibility::VISIBLE)
            aurore::Application::giveFocus(period_chip.getView());
        return true;
    });
    this->empty.box->addView(this->see_all);
    this->empty.box->setVisibility(aurore::Visibility::GONE);
    if (auto* grid_box = dynamic_cast<aurore::Box*>(games_grid->getParent())) {
        const auto& views = grid_box->getChildren();
        const auto at = std::find(views.begin(), views.end(), games_grid.getView());
        grid_box->addView(this->empty.box, at - views.begin());
    }
}

void ActivityTab::build_chips()
{
    const auto& accounts = play_data::accounts();
    // No account to choose between on a console with one (as the tab's line).
    if (accounts.size() < 2) return;
    // Many accounts go on to a second line, clear of the period and export;
    // one line keeps its place (the chips' margins taken back).
    cadran::kit::wrap(accounts_row);
    accounts_row->setMarginTop(-4);
    accounts_row->setMarginBottom(-4);
    for (int i = -1; i < (int)accounts.size(); i++) {
        auto* chip = new aurore::Box(aurore::Axis::ROW);
        chip->setAlignItems(aurore::AlignItems::CENTER);
        chip->setHeight(44);
        chip->setPadding(0, 18, 0, i < 0 ? 18 : 6);
        chip->setCornerRadius(22);
        chip->setFocusable(true);
        chip->setHideHighlightBackground(true);   // the ring alone: a chosen chip keeps its fill
        chip->setHighlightCornerRadius(22);
        chip->setMarginRight(10);
        chip->setMarginTop(4);   // apart once on two lines (up to 8 accounts)
        chip->setMarginBottom(4);
        chip->setShrink(0);
        if (i < 0) {
            chip->addView(cadran::kit::label("playguard/activity/account_all"_i18n, 16));
        } else {
            const std::string nick = accounts[i].nickname[0] ? std::string(accounts[i].nickname) : "?";
            auto* avatar = new aurore::Box(aurore::Axis::ROW);
            avatar->setWidth(32);
            avatar->setHeight(32);
            avatar->setCornerRadius(16);
            avatar->setThemeColor("backgroundColor", AVATARS[i % 4]);
            avatar->setAlignItems(aurore::AlignItems::CENTER);
            avatar->setJustifyContent(aurore::JustifyContent::CENTER);
            avatar->setMarginRight(10);
            auto* initial = new CadranDigits();
            initial->setFontSize(15);
            // The first character, whole (a nickname is UTF-8).
            size_t len = 1;
            while (len < nick.size() && (nick[len] & 0xC0) == 0x80) len++;
            initial->setText(nick.substr(0, len));
            initial->setThemeColor("textColor", "cadran/navy");   // 4.6:1 or more on every avatar colour
            avatar->addView(initial);
            chip->addView(avatar);
            aurore::Label* name = cadran::kit::label(nick, 16);
            name->setSingleLine(true);
            chip->addView(name);
        }
        chip->registerClickAction([this, i](aurore::View*) {
            klog::debug("tab", "activity: account chip {} pressed", i);
            this->show_account(i);
            return true;
        });
        accounts_row->addView(chip);
        this->chips.push_back(chip);
    }
}

void ActivityTab::show_top()
{
    perf::Timed timed("Activity top games list");   // the diagnostic report's timings
    const int who = shown_account();
    for (size_t i = 0; i < this->chips.size(); i++) {
        // The account shown: a soft fill and its ink, the hairline kept; the
        // teal ring is the focus's alone.
        const bool on = (int)i - 1 == who;
        this->chips[i]->setThemeColor("backgroundColor", on ? "cadran/teal_soft" : "cadran/surf");
        this->chips[i]->setThemeColor("borderColor", "cadran/line");
        this->chips[i]->setBorderThickness(1);
        for (aurore::View* v : this->chips[i]->getChildren())
            if (auto* l = dynamic_cast<aurore::Label*>(v)) l->setThemeColor("textColor", on ? "cadran/teal" : "cadran/text");
    }
    const int p = this->period;
    const std::string period_name = aurore::getStr(std::format("playguard/activity/periods/{}", p));
    period_label->setText(period_name);
    games_title->setText(cadran::upper("playguard/activity/section_games"_i18n + " · " + period_name));

    const auto data = shown_data();
    if (!data) {
        // Nothing read for this account yet: the tab's spinner says so.
        for (CadranDigits* v : { today_value.getView(), week_value.getView(), total_value.getView() }) v->setText("—");
        for (aurore::Label* l : { today_sub.getView(), week_sub.getView(), total_sub.getView() }) l->setText("");
        games_note->setText("playguard/activity/loading"_i18n);
        ui::set_visible(games_note, true);
        ui::set_visible(this->empty.box, false);
        for (Card& c : this->cards) ui::set_visible(c.box, false);
        return;
    }
    const PlayStats& s = *data;

    // Today: on today's limit (every account: the limit is the console's).
    const auto today = activity_summary::today_play(s);
    std::string sub = today.games == 1 ? "playguard/cadran/activity/games_one"_i18n
                                       : aurore::getStr("playguard/cadran/activity/games", today.games);
    if (who < 0) {
        const PtState& timer = this->play_timer();
        const uint16_t limit = timer.fw_supported && timer.valid ? timer.day_min[ui::today_weekday()] : PT_DAY_NOLIMIT;
        sub = (limit == PT_DAY_NOLIMIT ? "playguard/cadran/week/no_limit"_i18n
                                       : aurore::getStr("playguard/cadran/activity/on_limit", ui::fmt_limit(limit))) + " · " + sub;
    }
    today_value->setText(s.windows_ok ? ui::fmt_duration(today.total_s) : "—");
    today_sub->setText(s.windows_ok ? sub : "");

    // The last seven days, and their bars.
    const auto week = activity_summary::summarize(s, activity_summary::Week);
    week_value->setText(s.windows_ok ? ui::fmt_duration(week.total_s) : "—");
    week_sub->setText(s.windows_ok && week.days_played >= 0
                          ? aurore::getStr("playguard/activity/summary/days_played_value", week.days_played) + " · " +
                                aurore::getStr("playguard/cadran/activity/per_day", ui::fmt_duration(week.per_day_s))
                          : "");
    // Against the 7 days before, per day: more (amber), less (teal) or about
    // the same (under 5 minutes either way).
    using activity_summary::Trend;
    const auto trend = activity_summary::week_trend(s);
    if (trend.known) {
        const bool more = trend.trend == Trend::More, less = trend.trend == Trend::Less;
        ui::set_text(week_trend, more   ? aurore::getStr("playguard/cadran/activity/trend_up", ui::fmt_limit(trend.amount_min))
                                 : less ? aurore::getStr("playguard/cadran/activity/trend_down", ui::fmt_limit(trend.amount_min))
                                        : "playguard/cadran/activity/trend_same"_i18n);
        week_trend->setThemeColor("textColor", more ? "cadran/amber" : less ? "cadran/teal" : "cadran/text3");
        // Up or down said by the shape too, not by the colour alone.
        week_trend_icon->setIcon(trend.per_day_min >= 0 ? "caret-up" : "caret-down");
        week_trend_icon->setThemeColor("color", more ? "cadran/amber" : "cadran/teal");
        ui::set_visible(week_trend_icon.getView(), more || less);
    }
    ui::set_visible(week_trend_row.getView(), trend.known);
    uint64_t day_total[7];
    activity_summary::day_totals(s, day_total);
    show_bars(week_bars->getChildren(), day_total, WEEK_BAR_MAX);

    // All time, and the game most played.
    const auto all = activity_summary::summarize(s, activity_summary::AllTime, &this->extra);
    total_value->setText(all.known ? ui::fmt_duration(all.total_s) : "—");
    std::string total_text = all.known && all.top_game ? aurore::getStr("playguard/cadran/activity/top", play_data::game_name(*all.top_game)) : "";
    // What imports added to the console's total, said apart.
    if (all.known && all.imported_s)
        total_text += (total_text.empty() ? "" : "\n") + aurore::getStr("playguard/activity/imported_part", ui::fmt_duration(all.imported_s));
    total_sub->setSingleLine(false);
    total_sub->setText(total_text);

    // The games of the period, most played first.
    const std::vector<const GameStat*> ranked = activity_summary::ranked_games(s, p, &this->extra);
    klog::debug("tab", "activity: {} game(s) ranked for period {}, today {} s, week {} s", ranked.size(), p, (unsigned long long)today.total_s,
                (unsigned long long)week.total_s);
    // Unread (the line under All games says why), or nothing played: the
    // empty card says so instead of that line.
    const bool unread = R_FAILED(s.rc) || !activity_summary::period_read(s, p, &this->extra);
    const bool none   = ranked.empty() && !unread;
    ui::set_visible(games_note, false);
    ui::set_visible(this->empty.box, none);
    ui::set_visible(this->see_all, p != AllTime && all.known && all.total_s > 0);
    if (none) this->empty.title->setText(aurore::getStr(std::format("playguard/activity/none/{}", p)));
    if (aurore::View* status_view = this->getView("ac_status"); status_view && none) ui::set_visible(status_view, false);
    // Over the last 7 days, the card of the game played most more than the
    // week before says by how much (half an hour at least).
    const auto grew = activity_summary::grew_most(s, ranked, this->cards.size(), p);
    std::vector<u64> ids;
    for (size_t i = 0; i < this->cards.size(); i++) {
        Card& c = this->cards[i];
        const bool shown = i < ranked.size();
        ui::set_visible(c.box, shown);
        if (!shown) continue;
        ui::set_visible(c.grew_row, ranked[i] == grew.game);
        if (ranked[i] == grew.game)
            ui::set_text(c.grew, aurore::getStr("playguard/cadran/activity/grew", ui::fmt_duration(grew.more_s)));
        const GameStat& g = *ranked[i];
        c.app_id = g.app_id;
        c.game   = &g;
        if (g.app_id) ids.push_back(g.app_id);
        c.name->setText(play_data::game_name(g));
        c.today->setText(s.windows_ok && g.today_s ? ui::fmt_duration(g.today_s) : "—");
        c.today->setThemeColor("textColor", g.today_s ? "cadran/text" : "cadran/text3");
        // The period is the section's title: "in all" over it.
        c.rest->setText(p == Today ? "playguard/cadran/activity/card_today"_i18n
                                   : aurore::getStr("playguard/cadran/activity/card_total", ui::fmt_duration(activity_summary::value(g, p, &this->extra))));
        std::vector<aurore::View*> bars(std::begin(c.bars), std::end(c.bars));
        show_bars(bars, g.day_s, SPARK_MAX);
    }
    // A row with both its cards hidden takes no room.
    for (aurore::View* row : games_grid->getChildren()) {
        bool any = false;
        for (aurore::View* card : static_cast<aurore::Box*>(row)->getChildren()) any = any || card->getVisibility() == aurore::Visibility::VISIBLE;
        row->setVisibility(any ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
    }
    this->show_icons();
    klog::verbose("tab", "activity: {} game icon(s) asked (wanted {})", ids.size(), game_icons::wanted());
    if (!game_icons::wanted()) return;
    std::weak_ptr<bool> weak = this->alive;
    game_icons::load(ids, [this, weak]() {
        if (!weak.expired()) this->show_icons();
    });
}

void ActivityTab::show_icons()
{
    for (Card& c : this->cards) {
        bool owned = false;
        const int texture = c.app_id ? game_icons::texture(c.app_id, owned) : 0;
        // As GameCell: the flag set once the old one is replaced.
        c.icon->set_game(c.app_id);
        if (texture) c.icon->arrive(texture, owned);
        else c.icon->clear();   // another game now: not the old one's icon
    }
}

// Every game with any figure, in the order of the list on screen; minutes as
// numbers, so a spreadsheet can add them up.
void ActivityTab::export_to_sd() const
{
    // The figures on screen, or the day-by-day history kept on the SD card.
    const std::shared_ptr<const PlayStats> data = shown_account::stats();
    klog::debug("tab", "activity: export chooser opened (data {})", data != nullptr);
    // The figures exported are the console's: the archive has its own export.
    const int p = this->period == Year || this->period == History ? (int)AllTime : this->period;
    const PlayAccount* account = shown_account::get();
    const std::vector<std::string> kinds = { "playguard/activity/export_figures"_i18n, "playguard/activity/export_daily"_i18n };
    ui::pick("playguard/activity/export_what"_i18n, kinds, 0, [data, p, account](int index) {
        klog::info("tab", "activity: export of the {} chosen (period {})", index == 0 ? "figures" : "daily archive", p);
        if (index == 0) export_stats(data, p, account);
        else export_journal();
    });
}

// Every day the archive holds, whatever the account or period on screen.
void ActivityTab::export_journal()
{
    activity_archive::JournalText text;
    text.title    = "PlayGuard — " + "playguard/activity/journal_title"_i18n;
    text.subtitle = ui::now_stamp();
    text.sheet    = "playguard/activity/journal_title"_i18n;
    text.date     = "playguard/activity/journal_date"_i18n;
    text.game     = "playguard/activity/columns/game"_i18n;
    text.id       = "playguard/activity/columns/id"_i18n;
    text.account  = "playguard/activity/journal_account"_i18n;
    text.seconds  = "playguard/activity/journal_seconds"_i18n;
    const std::string none = "playguard/activity/journal_none"_i18n;
    export_flow::choose_made("export day-by-day log", "journal_daily", [text, none](table_export::Format format) {
        export_flow::Made made;
        std::vector<activity_log::Row> rows;
        const activity_archive::Outcome read = activity_archive::load_all(paths::nand_dir() + "/activity", &rows);
        klog::debug("export", "day-by-day log: {} row(s) read", rows.size());
        if (rows.empty()) {
            if (read.refused) made.error = read.error;
            else made.nothing = none;
        } else if (format == table_export::Format::Csv || format == table_export::Format::Json) {
            // The archive's own columns, for a program that reads it.
            made.content = activity_archive::journal_text(rows, format == table_export::Format::Json);
        } else {
            made.content = table_export::render(activity_archive::journal_table(rows, text), format);
        }
        return made;
    });
}

void ActivityTab::export_stats(std::shared_ptr<const PlayStats> data, int p, const PlayAccount* account)
{
    if (!data) {
        klog::warn("tab", "activity: export refused, nothing read yet");
        ui::notify("playguard/activity/export_not_ready"_i18n);
        return;
    }
    const std::string who = shown_account::label(account);
    export_flow::choose("export", "activity", [data, p, who]() {
        const PlayStats& s = *data;
        activity_summary::ExportText text;
        text.title    = "PlayGuard — " + "playguard/tabs/activity"_i18n;
        text.subtitle = aurore::getStr("playguard/activity/export_subtitle", ui::time_text(s.now), who);
        if (s.truncated) text.subtitle += " · " + aurore::getStr("playguard/activity/truncated", PLAYSTATS_MAX);
        text.sheet    = "playguard/tabs/activity"_i18n;
        text.game     = "playguard/activity/columns/game"_i18n;
        text.id       = "playguard/activity/columns/id"_i18n;
        text.today    = "playguard/activity/columns/today"_i18n;
        text.week     = "playguard/activity/columns/week"_i18n;
        text.month    = "playguard/activity/columns/month"_i18n;
        text.total    = "playguard/activity/columns/total"_i18n;
        text.launches = "playguard/activity/launches"_i18n;
        text.first    = "playguard/activity/first"_i18n;
        text.last     = "playguard/activity/last"_i18n;
        text.day = [](int wday) {
            return aurore::getStr("playguard/activity/columns/day", ui::day_short(wday));
        };
        text.name = [](const GameStat& g) { return play_data::game_name(g); };
        text.time = [](uint64_t posix) { return ui::time_text(posix); };
        return activity_summary::export_table(s, p, text);
    });
}

aurore::View* ActivityTab::create()
{
    return new ActivityTab();
}

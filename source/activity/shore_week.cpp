// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/shore_week.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <string_view>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/motion.hpp>

#include "action/game_icons.hpp"
#include "action/play_data.hpp"
#include "action/shown_account.hpp"
#include "activity/game_activity.hpp"
#include "activity/shore_parts.hpp"
#include "activity/tab_screen_activity.hpp"
#include "ui/play_ui.hpp"
#include "util/activity_summary.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "util/title_id.hpp"
#include "view/shore_bars.hpp"

using namespace aurore::literals;

namespace shore_week
{

namespace
{
namespace scene = horizon_scene;
using shore_parts::Actions;
using shore_parts::Glass;
using shore_parts::StateRow;
using Now = std::shared_ptr<const overview::Reading>;

constexpr float PANEL_TOP = 134, PANEL_WIDE = 372, PANEL_TALL = 380, BETWEEN = 36;
constexpr float ROW_TOP = 548;
constexpr float COVER = 46;
constexpr float HEAD_ROOM_LARGE = 600;
constexpr size_t GAMES = 4;       // of a day, in the panel
constexpr size_t PILLS = 3;       // accounts by name in the row, a list for more
constexpr auto   MAX_AGE = std::chrono::seconds(60);
constexpr int    DAY_S = 24 * 60 * 60;

struct Played
{
    const GameStat* game;
    uint32_t        seconds;
};

// The games of a day, k days ago, most played first.
std::vector<Played> games_of(const PlayStats& stats, int k)
{
    std::vector<Played> games;
    for (uint32_t g = 0; g < stats.count; g++)
        if (stats.games[g].day_s[k] > 0) games.push_back({ &stats.games[g], stats.games[g].day_s[k] });
    std::ranges::stable_sort(games, std::greater(), &Played::seconds);
    return games;
}

class Week : public std::enable_shared_from_this<Week>
{
  public:
    Week(Now what, std::function<void(int)> limits) : now(std::move(what)), rules(std::move(limits)) {}
    ~Week() { play_data::unlisten(this->listener); }

    void make(scene::Canvas& canvas);
    void refresh();

  private:
    void show();
    void show_headline();
    void show_day();
    void show_accounts();
    void choose(int account);
    aurore::Box* line_of(const Played& played, uint32_t most);
    void open(const GameStat& game);
    void read(bool again);

    bool here() const { return !this->alive.expired(); }
    int  ago() const { return 6 - this->bars->chosen(); }   // of the day chosen
    // The limit the console holds on the weekday, in minutes; -1: none, or an account's figures,
    // which no limit is about.
    int limit_of(int weekday) const;

    Now                              now;
    std::function<void(int)>         rules;
    std::shared_ptr<const PlayStats> stats;
    int                              listener = 0;
    std::weak_ptr<bool>              alive;    // while its views are there
    // What the panel says, to make it again only when that changes
    struct Said
    {
        int                                 day = -1, limit = -1;
        std::vector<std::pair<u64, uint32_t>> games;
        bool                                pictures = false;
        bool operator==(const Said&) const = default;
    } said;

    StateRow*        states  = nullptr;
    scene::Headline* head    = nullptr;
    ShoreBars*       bars    = nullptr;
    Glass*           panel   = nullptr;
    Actions*         actions = nullptr;
};

// Tells when the place's views go.
class Life : public aurore::Box
{
  public:
    Life() : aurore::Box(aurore::Axis::ROW) {}
    const std::shared_ptr<bool> token = std::make_shared<bool>(true);
};

void Week::make(scene::Canvas& canvas)
{
    shown_account::start();
    this->said  = {};
    this->stats = shown_account::stats();
    if (!this->listener)
        this->listener = play_data::listen([this]() {
            if (!this->here()) return;
            this->stats = shown_account::stats();
            this->show();
        });

    this->states = new StateRow(this->now, true);
    canvas.put(this->states, shore_parts::STATE_TOP);
    this->head = canvas.headline(scene::Headline::Kind::NAME);
    // Larger text: the line under it comes down to the last bar's light
    if (aurore::Label::getFontScale() > 1.05f) this->head->set_room(HEAD_ROOM_LARGE);

    // The bars and the day beside them, in a row for the stick to go across
    auto* row   = new Life();
    this->alive = row->token;
    row->setAlignItems(aurore::AlignItems::FLEX_START);
    this->bars = new ShoreBars();
    this->bars->setGrow(1);
    this->bars->setWidth(0);
    this->bars->setMarginTop(cadran::mosaic::Landscape::down(scene::SHORE) - cadran::mosaic::Landscape::down(PANEL_TOP) - aurore::dp(ShoreBars::ABOVE));
    this->bars->setMarginRight(aurore::dp(BETWEEN));
    this->bars->on_focus = [this](int) { this->show_day(); };
    this->bars->on_open  = [this](int) {
        if (this->panel->getDefaultFocus()) aurore::Application::giveFocus(this->panel);
    };
    row->addView(this->bars);
    this->panel = new Glass(aurore::Axis::COLUMN, 24);
    this->panel->setWidth(aurore::dp(PANEL_WIDE));
    this->panel->setHeight(aurore::dp(PANEL_TALL));
    this->panel->setPadding(aurore::dp(20), aurore::dp(22), aurore::dp(18), aurore::dp(22));
    row->addView(this->panel);
    canvas.put(row, PANEL_TOP);

    this->actions = new Actions();
    canvas.put(this->actions, ROW_TOP);
    this->show_accounts();
    this->show();
    this->read(false);
    canvas.setLastFocusedView(row);
    row->setLastFocusedView(this->bars);
    this->bars->setLastFocusedView(this->bars->getChildren()[(size_t)this->bars->chosen()]);
}

void Week::refresh()
{
    this->states->show(this->bars);
    this->show();
    this->read(false);
}

void Week::read(bool again)
{
    const auto key = shown_account::key();
    if ((again || !play_data::fresh(key, MAX_AGE)) && !play_data::busy(key)) {
        klog::debug("home", "week: play data asked for (account {})", shown_account::index());
        play_data::fetch(shown_account::get());
    }
}

int Week::limit_of(int weekday) const
{
    const PtState& pt = this->now->pt;
    if (shown_account::get() || !pt.fw_supported || !pt.valid) return -1;
    const uint16_t limit = pt.day_min[weekday % 7];
    return limit == PT_DAY_NOLIMIT ? -1 : limit;
}

void Week::show()
{
    ShoreBars::Days days;
    uint64_t totals[7] = {};
    const bool read = this->stats && this->stats->windows_ok;
    if (read) activity_summary::day_totals(*this->stats, totals);
    const int today = ui::today_weekday();
    for (int i = 0; i < 7; i++) {
        const int k = 6 - i, weekday = read ? this->stats->day_wday[k] % 7 : (today + 7 - k) % 7;
        days[(size_t)i] = { ui::day_short(weekday), (uint32_t)(std::min<uint64_t>(totals[k], DAY_S) / 60), this->limit_of(weekday), k == 0 };
    }
    this->bars->show(days);
    this->show_headline();
    this->show_day();
    this->states->show(this->bars);
}

void Week::show_headline()
{
    if (!this->stats || !this->stats->windows_ok) {
        const bool reading = play_data::busy(shown_account::key()) || !this->stats;
        this->head->set("playguard/activity/week"_i18n, reading ? "playguard/activity/loading"_i18n : "playguard/activity/err_log"_i18n);
        return;
    }
    const auto sum = activity_summary::summarize(*this->stats, activity_summary::Week);
    const auto trend = activity_summary::week_trend(*this->stats);
    std::string note = aurore::getStr("playguard/cadran/activity/per_day", ui::fmt_duration(sum.per_day_s));
    if (trend.known) {
        using activity_summary::Trend;
        note += " · ";
        if (trend.trend == Trend::Same) note += "playguard/cadran/activity/trend_same"_i18n;
        else note += aurore::getStr(trend.trend == Trend::More ? "playguard/cadran/activity/trend_up" : "playguard/cadran/activity/trend_down", ui::fmt_limit(trend.amount_min));
    }
    this->head->set(aurore::getStr("playguard/home/week_total", ui::fmt_duration(sum.total_s)), sum.total_s ? note : "playguard/activity/none/1"_i18n);
}

// Without the id a deleted game is told by elsewhere: there is no room for it here.
std::string short_name(const GameStat& game)
{
    std::string name = play_data::game_name(game);
    const size_t id  = name.find(title_id::text(game.app_id));
    if (id == std::string::npos || !id) return name;
    // Its bracket goes with it, and the space before
    name.resize(id);
    for (const char* mark : { "(", "（", " " })
        if (name.ends_with(mark)) name.resize(name.size() - std::string_view(mark).size());
    return name;
}

// A game of the day: its picture, its name, its time, and how much of the day it was.
aurore::Box* Week::line_of(const Played& played, uint32_t most)
{
    auto* line = new aurore::Box(aurore::Axis::ROW);
    line->setAlignItems(aurore::AlignItems::CENTER);
    line->setHeight(aurore::dp(COVER + 6));
    line->setFocusable(true);
    line->setHideHighlightBackground(true);
    line->setHighlightCornerRadius(aurore::dp(12));
    if (aurore::Image* picture = shore_parts::cover(played.game->app_id, COVER, 10)) {
        picture->setMarginRight(aurore::dp(14));
        picture->setShrink(0);
        line->addView(picture);
    } else {   // read later, or gone with its game: the names stay in line
        auto* well = new aurore::Box(aurore::Axis::ROW);
        well->setWidth(aurore::dp(COVER));
        well->setHeight(aurore::dp(COVER));
        well->setShrink(0);
        well->setMarginRight(aurore::dp(14));
        well->setCornerRadius(aurore::dp(10));
        well->setAlignItems(aurore::AlignItems::CENTER);
        well->setJustifyContent(aurore::JustifyContent::CENTER);
        well->setThemeColor("backgroundColor", "cadran/surf2");
        well->addView(cadran::kit::icon("gamepad", 22, "cadran/text3"));
        line->addView(well);
    }
    auto* words = new aurore::Box(aurore::Axis::COLUMN);
    words->setGrow(1);
    words->setWidth(0);
    auto* top = new aurore::Box(aurore::Axis::ROW);
    top->setAlignItems(aurore::AlignItems::CENTER);
    aurore::Label* name = scene::words(short_name(*played.game), 19, "cadran/text", true);
    name->setGrow(1);
    name->setWidth(0);
    name->setMarginRight(aurore::dp(12));
    top->addView(name);
    auto* time = new CadranDigits();
    time->setFontSize(aurore::dp(20));
    time->setText(ui::fmt_duration(played.seconds));
    time->setThemeColor("textColor", "cadran/text");
    time->setShrink(0);
    top->addView(time);
    words->addView(top);
    auto* share = new cadran::kit::Bar();
    share->setHeight(aurore::dp(5));
    share->setMarginTop(aurore::dp(7));
    share->set((float)played.seconds / (float)std::max(1u, most));
    words->addView(share);
    line->addView(words);
    const u64 id = played.game->app_id;
    line->registerClickAction([this, id](aurore::View*) {
        for (uint32_t g = 0; this->stats && g < this->stats->count; g++)
            if (this->stats->games[g].app_id == id) {
                this->open(this->stats->games[g]);
                break;
            }
        return true;
    });
    line->addGestureRecognizer(new aurore::TapGestureRecognizer(line));
    return line;
}

void Week::open(const GameStat& game)
{
    klog::info("home", "week: game {:016x} opened", (unsigned long long)game.app_id);
    std::vector<unsigned char> bytes;
    if (const auto read = game_icons::bytes(game.app_id)) bytes = *read;
    aurore::Application::pushActivity(new GameActivity(game, this->stats, std::move(bytes), shown_account::key(), play_data::history(shown_account::key())));
}

void Week::show_day()
{
    const int  k    = this->ago();
    const bool read = this->stats && this->stats->windows_ok;
    const int  weekday = read ? this->stats->day_wday[k] % 7 : (ui::today_weekday() + 7 - k) % 7;
    std::vector<Played> games = read ? games_of(*this->stats, k) : std::vector<Played>{};

    Said saying{ k, this->limit_of(weekday), {}, false };
    std::vector<u64> missing;
    for (size_t i = 0; i < games.size(); i++) {
        saying.games.emplace_back(games[i].game->app_id, games[i].seconds);
        if (i < GAMES && game_icons::wanted() && !game_icons::known(games[i].game->app_id)) missing.push_back(games[i].game->app_id);
    }
    saying.pictures = missing.empty();
    if (saying == this->said && !this->panel->getChildren().empty()) return;
    const bool another = saying.day != this->said.day;
    this->said = std::move(saying);

    const bool had_focus = this->panel->isChildFocused();
    this->panel->clearViews();
    aurore::Label* date = scene::words(cadran::kit::long_date(date::add_days(ui::today_date(), -k)), 25, "cadran/text", true);
    this->panel->addView(date);

    uint32_t total = 0;
    for (const Played& game : games) total += game.seconds;
    const int minutes = (int)(std::min<uint32_t>(total, DAY_S) / 60), limit = this->said.limit;
    auto* sums = new aurore::Box(aurore::Axis::ROW);
    sums->setMargins(aurore::dp(6), 0, aurore::dp(12), 0);
    // Shorter when the day is over its limit: by how much follows
    const bool past = limit >= 0 && minutes > limit;
    aurore::Label* sum = scene::words(!read      ? ""
                                      : past     ? ui::fmt_played((uint16_t)minutes) + " / " + ui::fmt_played((uint16_t)limit)
                                      : !total   ? "playguard/home/nothing_that_day"_i18n
                                      : limit < 0 ? ui::fmt_played((uint16_t)minutes)
                                                  : aurore::getStr("playguard/dashboard/gauge_known", ui::fmt_played((uint16_t)minutes), ui::fmt_played((uint16_t)limit)), 19);
    sum->setShrink(1);
    sum->setShrinkToFitMin(14);
    sums->addView(sum);
    if (past) {
        aurore::Label* over = scene::words(" · " + aurore::getStr("playguard/home/over_limit", ui::fmt_played((uint16_t)(minutes - limit))), 19, "cadran/amber", true);
        over->setShrink(1);   // both give way: neither is cut, in the longest language
        over->setShrinkToFitMin(14);
        sums->addView(over);
    }
    this->panel->addView(sums);

    std::vector<aurore::View*> lines;
    for (size_t i = 0; i < std::min(games.size(), GAMES); i++) {
        aurore::Box* line = this->line_of(games[i], total);
        this->panel->addView(line);
        lines.push_back(line);
    }
    if (another) motion::reveal_all(lines, 6, 160, 25, (int)GAMES);
    if (games.size() > GAMES) {
        aurore::Label* more = scene::words(aurore::getStr("playguard/home/more_games", (int)(games.size() - GAMES)), 17);
        more->setMarginTop(aurore::dp(2));
        this->panel->addView(more);
    }
    this->panel->addView(scene::spacer());
    if (this->rules) {
        aurore::Box* limits = cadran::mosaic::shortcut("timer", "playguard/home/day_limit"_i18n, "", shore_parts::PILL);
        limits->setId("home/day_limit");
        limits->setAlignSelf(aurore::AlignSelf::FLEX_START);
        limits->registerClickAction([this, weekday](aurore::View*) {
            klog::info("home", "week: the limit of day {} opened", weekday);
            const auto go = this->rules;
            aurore::sync([go, weekday]() { go(weekday); });   // this button goes with the place
            return true;
        });
        this->panel->addView(limits);
    }
    if (had_focus) aurore::Application::giveFocus(this->panel->getDefaultFocus() ? static_cast<aurore::View*>(this->panel) : this->bars);
    if (missing.empty()) return;
    game_icons::load(missing, [weak = this->weak_from_this()]() {
        const auto week = weak.lock();
        if (week && week->here()) week->show_day();
    });
}

void Week::choose(int account)
{
    shown_account::choose(account);
    this->stats = shown_account::stats();
    this->show_accounts();
    this->show();
    this->read(false);
}

void Week::show_accounts()
{
    const bool focused = this->actions->isChildFocused();
    this->actions->reset();
    const auto& accounts = play_data::accounts();
    const int   chosen   = shown_account::index();
    aurore::Box* on = nullptr;
    const auto pill = [&](int index) {
        aurore::Box* one = scene::button("account_" + std::to_string(index + 1), index == chosen ? "check" : "",
                                         shown_account::label(index < 0 ? nullptr : &accounts[(size_t)index]), [this, index]() {
            if (index == shown_account::index()) return;
            aurore::sync([weak = this->weak_from_this(), index]() {   // the pill pressed is made again
                const auto week = weak.lock();
                if (week && week->here()) week->choose(index);
            });
        });
        if (index == chosen) on = one;
        else one->setAlpha(0.78f);
        this->actions->add(one);
    };
    // One account: nothing to choose
    if (accounts.size() > 1 && accounts.size() <= PILLS)
        for (int i = -1; i < (int)accounts.size(); i++) pill(i);
    else if (accounts.size() > PILLS) {
        on = scene::button("accounts", "user", shown_account::label(shown_account::get()), [this]() {
            std::vector<std::string> names = { shown_account::label(nullptr) };
            for (const auto& account : play_data::accounts()) names.push_back(shown_account::label(&account));
            ui::pick("playguard/activity/section_accounts"_i18n, names, shown_account::index() + 1, [weak = this->weak_from_this()](int index) {
                const auto week = weak.lock();
                if (week && week->here()) week->choose(index - 1);
            });
        });
        this->actions->add(on);
    }
    this->actions->add(scene::spacer());
    aurore::Box* all = scene::button("all_activity", "activity", "playguard/home/all_activity"_i18n, []() { TabScreenActivity::open(ui::tab::activity); });
    this->actions->add(all);
    this->actions->may_go({ all->getChildren().front() });
    if (focused) aurore::Application::giveFocus(on ? on : all);
}
}   // namespace

horizon_home::Place place(Now now, std::function<void()> on_shown, std::function<void(int)> rules)
{
    const auto week = std::make_shared<Week>(std::move(now), std::move(rules));
    return { "activity", "playguard/home/week"_i18n,
             [week, on_shown = std::move(on_shown)](scene::Canvas& canvas, scene::Scene&) {
                 on_shown();
                 week->make(canvas);
             },
             [week]() { week->refresh(); } };
}

}   // namespace shore_week

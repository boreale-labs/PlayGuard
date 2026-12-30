// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "tab/activity_group.hpp"

#include <algorithm>
#include <format>

#include "action/game_icons.hpp"
#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/util/text.hpp>
#include "action/play_data.hpp"
#include "ui/play_ui.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"

using namespace aurore::literals;
using group_activity::ConsoleLine;
using group_activity::Data;
using group_activity::GameLine;
namespace kit = cadran::kit;

namespace
{
// A console's colour, the same on its row, its share and the week's bars.
const char* const COLORS[] = { "cadran/teal_fill", "cadran/avatar1", "cadran/avatar2", "cadran/avatar3" };
const char* color_of(size_t n) { return COLORS[n % 4]; }

constexpr float BAR_MAX = 56.0f;
constexpr float SHARE_W = 220.0f;

std::string console_name(const std::string& name, bool self)
{
    return self ? "playguard/activity/group/this_console"_i18n : name;
}

std::string day_words(int64_t day)
{
    const std::string ymd = date::format(date::civil_from_days(day));
    return ymd.substr(0, 4) == ui::today_date().substr(0, 4) ? kit::short_date(ymd) : ui::day_text(ymd);
}

// "This console 1 h · Mia's Switch 2 20 min": the parts that have time.
std::string split_line(const std::vector<ConsoleLine>& consoles, const std::vector<uint64_t>& seconds)
{
    std::string out;
    for (size_t i = 0; i < consoles.size() && i < seconds.size(); i++) {
        if (!seconds[i]) continue;
        out += (out.empty() ? "" : " · ") + console_name(consoles[i].name, consoles[i].self) + " " + ui::fmt_duration(seconds[i]);
    }
    return out;
}

std::string game_title(const GameLine& g)
{
    if (g.key == group_activity::HOMEBREW) return "playguard/activity/group/homebrews"_i18n;
    if (!g.name.empty()) return g.name;
    return "playguard/activity/group/unknown_game"_i18n;
}
}   // namespace

namespace activity_scope
{

std::vector<std::pair<std::string, std::string>> list(const Data& data)
{
    std::vector<std::pair<std::string, std::string>> out = { { HERE, "playguard/activity/group/here"_i18n },
                                                             { ALL, "playguard/activity/group/all"_i18n } };
    for (const group_activity::Console& c : data.consoles)
        if (!c.self) out.push_back({ "c:" + c.id, c.name });
    for (const group_activity::Person& p : data.persons) out.push_back({ "p:" + p.name, p.name });
    return out;
}

bool exists(const Data& data, const std::string& scope)
{
    const auto scopes = list(data);
    if (std::ranges::any_of(scopes, [&](const auto& s) { return s.first == scope; })) return true;
    // This console's own line in the list of consoles.
    return !data.consoles.empty() && scope == "c:" + data.consoles[0].id;
}

std::string label(const Data* data, const std::string& scope)
{
    if (scope == HERE) return "playguard/activity/group/here"_i18n;
    if (data) {
        if (!data->consoles.empty() && scope == "c:" + data->consoles[0].id) return "playguard/activity/group/this_console"_i18n;
        for (const auto& [key, name] : list(*data))
            if (key == scope) return name;
    }
    return "playguard/activity/group/all"_i18n;
}

}   // namespace activity_scope

ActivityGroupPanel::Tile ActivityGroupPanel::make_tile(aurore::Box* row, bool last)
{
    Tile t;
    aurore::Box* card = kit::card(false, true);
    card->setAxis(aurore::Axis::COLUMN);
    card->setAlignItems(aurore::AlignItems::STRETCH);
    card->setPadding(18, 24, 18, 24);
    card->setWidth(0);
    if (!last) card->setMarginRight(14);
    t.title = kit::label("", 15, "cadran/text2");
    t.title->setSingleLine(true);
    card->addView(t.title);
    t.value = new CadranDigits();
    t.value->setFontSize(36);
    t.value->setMarginTop(6);
    t.value->setMarginBottom(6);
    t.value->setText("—");
    card->addView(t.value);
    t.sub = kit::label("", 15, "cadran/text2");
    t.sub->setSingleLine(false);
    card->addView(t.sub);
    row->addView(card);
    return t;
}

ActivityGroupPanel::Row ActivityGroupPanel::make_row(aurore::Box* into, bool with_swatch, bool with_icon)
{
    Row r;
    r.box = kit::card(true, false);
    r.box->setAxis(aurore::Axis::ROW);
    r.box->setAlignItems(aurore::AlignItems::CENTER);
    r.box->setPadding(12, 22, 12, 18);
    r.box->setMarginBottom(10);
    if (with_swatch) {
        r.swatch = new aurore::Box();
        r.swatch->setWidth(12);
        r.swatch->setHeight(36);
        r.swatch->setCornerRadius(6);
        r.swatch->setMarginRight(16);
        r.box->addView(r.swatch);
    }
    if (with_icon) {
        r.icon = new WaitingImage();
        r.icon->setWidth(52);
        r.icon->setHeight(52);
        r.icon->setCornerRadius(kit::corner(kit::RADIUS_ICON));
        r.icon->setThemeColor("backgroundColor", "cadran/surf2");
        r.icon->setScalingType(aurore::ImageScalingType::FIT);
        r.icon->setMarginRight(16);
        r.box->addView(r.icon);
    }
    auto* text = new aurore::Box(aurore::Axis::COLUMN);
    text->setGrow(1.0f);
    text->setWidth(0);
    r.name = kit::label("", 19);
    r.name->setSingleLine(true);
    text->addView(r.name);
    r.sub = kit::label("", 15, "cadran/text2");
    r.sub->setSingleLine(false);
    r.sub->setMarginTop(2);
    text->addView(r.sub);
    r.box->addView(text);
    auto* figures = new aurore::Box(aurore::Axis::COLUMN);
    figures->setAlignItems(aurore::AlignItems::FLEX_END);
    figures->setMarginLeft(16);
    figures->setShrink(0);
    r.value = new CadranDigits();
    r.value->setFontSize(20);
    figures->addView(r.value);
    if (with_swatch) {
        auto* track = new aurore::Box(aurore::Axis::ROW);
        track->setWidth(SHARE_W);
        track->setHeight(6);
        track->setCornerRadius(3);
        track->setMarginTop(6);
        track->setThemeColor("backgroundColor", "cadran/surf2");
        r.bar = new aurore::Box();
        r.bar->setHeight(6);
        r.bar->setCornerRadius(3);
        track->addView(r.bar);
        figures->addView(track);
    }
    r.box->addView(figures);
    into->addView(r.box);
    return r;
}

ActivityGroupPanel::ActivityGroupPanel(aurore::Box* into, std::function<void(const std::string&)> on_choose) : choose(std::move(on_choose))
{
    this->reading = kit::label("playguard/activity/group/reading"_i18n, 18, "cadran/text3");
    this->reading->setMarginBottom(12);
    into->addView(this->reading);
    this->body = new aurore::Box(aurore::Axis::COLUMN);
    this->body->setAlignItems(aurore::AlignItems::STRETCH);
    into->addView(this->body);

    this->note = kit::label("", 17, "cadran/amber");
    this->note->setSingleLine(false);
    this->note->setMarginBottom(12);
    this->body->addView(this->note);

    auto* tiles = new aurore::Box(aurore::Axis::ROW);
    tiles->setAlignItems(aurore::AlignItems::STRETCH);
    tiles->setMarginBottom(16);
    this->body->addView(tiles);
    this->today_tile = this->make_tile(tiles, false);
    this->week_tile = this->make_tile(tiles, false);
    this->period_tile = this->make_tile(tiles, true);
    this->today_tile.title->setText("playguard/activity/today"_i18n);
    this->week_tile.title->setText("playguard/activity/week"_i18n);

    // The last seven days, each day's bar cut by console.
    this->week_bars = new aurore::Box(aurore::Axis::ROW);
    this->week_bars->setAlignItems(aurore::AlignItems::FLEX_END);
    this->week_bars->setHeight(BAR_MAX);
    this->week_bars->setMarginBottom(8);
    for (int d = 0; d < 7; d++) {
        this->stacks[d] = new aurore::Box(aurore::Axis::COLUMN);
        this->stacks[d]->setAlignItems(aurore::AlignItems::STRETCH);
        this->stacks[d]->setJustifyContent(aurore::JustifyContent::FLEX_END);
        this->stacks[d]->setWidth(14);
        this->stacks[d]->setHeight(BAR_MAX);
        this->stacks[d]->setMarginRight(6);
        for (size_t c = 0; c < CONSOLES; c++) {
            this->segments[d][c] = new aurore::Box();
            this->segments[d][c]->setThemeColor("backgroundColor", color_of(c));
            this->stacks[d]->addView(this->segments[d][c]);
        }
        this->week_bars->addView(this->stacks[d]);
    }
    if (auto* parent = dynamic_cast<aurore::Box*>(this->week_tile.sub->getParent())) {
        const auto& views = parent->getChildren();
        const auto at = std::find(views.begin(), views.end(), (aurore::View*)this->week_tile.sub);
        parent->addView(this->week_bars, at - views.begin());
    }

    const auto title = [this](const std::string& text) {
        aurore::Label* l = kit::label(text, 16, "cadran/text2");
        l->setMarginBottom(10);
        l->setMarginTop(6);
        this->body->addView(l);
        return l;
    };
    this->consoles_title = title(cadran::upper("playguard/activity/group/by_console"_i18n));
    for (size_t i = 0; i < CONSOLES; i++) {
        this->consoles.push_back(this->make_row(this->body, true, false));
        this->consoles.back().box->registerClickAction([this, i](aurore::View*) {
            this->press(this->consoles[i]);
            return true;
        });
    }
    this->persons_title = title(cadran::upper("playguard/activity/group/by_person"_i18n));
    for (size_t i = 0; i < PERSONS; i++) {
        this->persons.push_back(this->make_row(this->body, false, false));
        this->persons.back().box->registerClickAction([this, i](aurore::View*) {
            this->press(this->persons[i]);
            return true;
        });
    }
    this->games_title = title("");
    for (size_t i = 0; i < GAMES; i++) {
        this->games.push_back(this->make_row(this->body, false, true));
        this->games.back().box->registerClickAction([this, i](aurore::View*) {
            klog::debug("tab", "activity: group game {} pressed", i);
            if (!this->games[i].detail.empty()) ui::info(this->games[i].detail);
            return true;
        });
    }
    this->more = kit::label("", 16, "cadran/text3");
    this->more->setMarginBottom(8);
    this->body->addView(this->more);
    this->foot = kit::label("", 15, "cadran/text3");
    this->foot->setSingleLine(false);
    this->foot->setMarginTop(4);
    this->foot->setMarginBottom(8);
    this->body->addView(this->foot);
}

void ActivityGroupPanel::press(const Row& row)
{
    if (row.target.empty()) return;
    klog::debug("tab", "activity: group row pressed");
    this->choose(row.target);
}

void ActivityGroupPanel::show(std::shared_ptr<const Data> data, const std::string& scope, int period)
{
    ui::set_visible(this->reading, !data);
    ui::set_visible(this->body, data != nullptr);
    if (!data) return;

    // Who is asked for: a console, a person, or everyone.
    std::string console;
    group_activity::Who who;
    if (scope.starts_with("c:")) console = scope.substr(2);
    else if (scope.starts_with("p:"))
        for (const group_activity::Person& p : data->persons)
            if (p.name == scope.substr(2)) who = p.who;
    const int64_t from = group_activity::period_start(period, data->today);
    const group_activity::Result r = group_activity::aggregate(data->consoles, console, who, from, data->today);
    klog::debug("tab", "activity: group figures (period {}): {} console(s), {} game(s), today {} s, week {} s, period {} s", period, r.consoles.size(),
                r.games.size(), (unsigned long long)r.total.today, (unsigned long long)r.total.week, (unsigned long long)r.total.period);
    const std::string period_name = aurore::getStr(std::format("playguard/activity/periods/{}", period));

    // What is not known of another console: said, never counted as no play.
    std::string warn;
    const auto add = [&warn](const std::string& line) { warn += (warn.empty() ? "" : "\n") + line; };
    for (size_t i = 0; i < r.consoles.size(); i++) {
        const ConsoleLine& c = r.consoles[i];
        if (c.self) continue;
        if (!c.last_news) add(aurore::getStr("playguard/activity/group/never", c.name));
        else if (c.last_news < data->today) add(aurore::getStr("playguard/activity/group/no_news", c.name, day_words(c.last_news)));
        if (c.last_news && c.since) add(aurore::getStr("playguard/activity/group/since", c.name, day_words(c.since)));
        else if (c.last_news && c.holes) add(aurore::getStr("playguard/activity/group/holes", c.name));
    }
    if (!data->history_read) add("playguard/activity/err_archive"_i18n);
    ui::set_text(this->note, warn);
    ui::set_visible(this->note, !warn.empty());

    // The three figures.
    const auto per_console = [&r](uint64_t group_activity::Sum::*member) {
        std::vector<uint64_t> v;
        for (const ConsoleLine& c : r.consoles) v.push_back(c.sum.*member);
        return r.consoles.size() > 1 ? split_line(r.consoles, v) : std::string();
    };
    this->today_tile.value->setText(ui::fmt_duration(r.total.today));
    this->today_tile.sub->setText(per_console(&group_activity::Sum::today));
    this->week_tile.value->setText(ui::fmt_duration(r.total.week));
    this->week_tile.sub->setText(per_console(&group_activity::Sum::week));
    // Today and the week have their tiles: the third one then shows 30 days.
    const bool own_tile = period <= 1;
    const group_activity::Result wide = own_tile ? group_activity::aggregate(data->consoles, console, who, group_activity::period_start(3, data->today), data->today)
                                                 : r;
    std::vector<uint64_t> wide_split;
    for (const ConsoleLine& c : wide.consoles) wide_split.push_back(c.sum.period);
    this->period_tile.title->setText(own_tile ? std::string("playguard/activity/periods/3"_i18n) : period_name);
    this->period_tile.value->setText(ui::fmt_duration(wide.total.period));
    this->period_tile.sub->setText(wide.consoles.size() > 1 ? split_line(wide.consoles, wide_split) : std::string());

    uint64_t top = 0;
    for (int d = 0; d < 7; d++) {
        uint64_t sum = 0;
        for (const uint64_t s : r.week[d]) sum += s;
        top = std::max(top, sum);
    }
    for (int d = 0; d < 7; d++) {
        for (size_t c = 0; c < CONSOLES; c++) {
            const uint64_t s = c < r.week[d].size() ? r.week[d][c] : 0;
            ui::set_visible(this->segments[d][c], s > 0);
            if (s && top) this->segments[d][c]->setHeight(std::max(3.0f, BAR_MAX * (float)s / (float)top));
        }
    }

    // A console keeps its colour, shown alone or with the others.
    std::vector<size_t> hue;
    for (const ConsoleLine& c : r.consoles) {
        size_t at = 0;
        while (at + 1 < data->consoles.size() && data->consoles[at].id != c.id) at++;
        hue.push_back(at);
    }
    for (int d = 0; d < 7; d++)
        for (size_t c = 0; c < std::min(hue.size(), CONSOLES); c++) this->segments[d][c]->setThemeColor("backgroundColor", color_of(hue[c]));

    // Each console; A: that one alone, and back to all.
    const bool alone = !console.empty();
    uint64_t most = 0;
    for (const ConsoleLine& c : r.consoles) most = std::max(most, c.sum.period);
    ui::set_visible(this->consoles_title, true);
    for (size_t i = 0; i < CONSOLES; i++) {
        Row& row = this->consoles[i];
        const bool shown = i < r.consoles.size();
        ui::set_visible(row.box, shown);
        if (!shown) continue;
        const ConsoleLine& c = r.consoles[i];
        row.swatch->setThemeColor("backgroundColor", color_of(hue[i]));
        row.name->setText(console_name(c.name, c.self));
        std::string sub = aurore::getStr("playguard/activity/group/today_is", ui::fmt_duration(c.sum.today)) + " · " +
                          aurore::getStr("playguard/activity/group/week_is", ui::fmt_duration(c.sum.week));
        if (!c.self && c.online == 0 && c.last_news) sub += " · " + aurore::getStr("playguard/activity/group/last_news", day_words(c.last_news));
        row.sub->setText(sub);
        row.value->setText(ui::fmt_duration(c.sum.period));
        row.bar->setThemeColor("backgroundColor", color_of(hue[i]));
        row.bar->setWidth(most ? SHARE_W * (float)c.sum.period / (float)most : 0.0f);
        row.target = alone ? activity_scope::ALL : "c:" + c.id;
    }

    // Each person, when everyone is shown.
    std::vector<std::pair<const group_activity::Person*, group_activity::Sum>> people;
    if (who.everyone())
        for (const group_activity::Person& p : data->persons) {
            const group_activity::Result one = group_activity::aggregate(data->consoles, console, p.who, from, data->today);
            if (one.total.period) people.push_back({ &p, one.total });
        }
    std::stable_sort(people.begin(), people.end(), [](const auto& a, const auto& b) { return a.second.period > b.second.period; });
    ui::set_visible(this->persons_title, !people.empty());
    if (people.size() > PERSONS) klog::warn("tab", "activity: {} persons, {} shown", people.size(), PERSONS);
    for (size_t i = 0; i < PERSONS; i++) {
        Row& row = this->persons[i];
        const bool shown = i < people.size();
        ui::set_visible(row.box, shown);
        if (!shown) continue;
        row.name->setText(people[i].first->name);
        row.sub->setText(aurore::getStr("playguard/activity/group/today_is", ui::fmt_duration(people[i].second.today)) + " · " +
                         aurore::getStr("playguard/activity/group/week_is", ui::fmt_duration(people[i].second.week)));
        row.value->setText(ui::fmt_duration(people[i].second.period));
        row.target = "p:" + people[i].first->name;
    }

    this->games_title->setText(cadran::upper("playguard/activity/section_games"_i18n + " · " + period_name));
    this->fill_games(r, *data);

    std::string foot_text = "playguard/activity/group/imports"_i18n;
    if (r.games_partial) foot_text = "playguard/activity/group/partial"_i18n + "\n" + foot_text;
    this->foot->setText(foot_text);
}

void ActivityGroupPanel::fill_games(const group_activity::Result& r, const Data&)
{
    ui::set_visible(this->games_title, true);
    ui::set_visible(this->more, r.games.size() > GAMES || r.games.empty());
    this->more->setText(r.games.empty() ? "playguard/activity/group/none"_i18n
                                        : aurore::getStr("playguard/activity/group/more", r.games.size() - GAMES));
    for (size_t i = 0; i < GAMES; i++) {
        Row& row = this->games[i];
        const bool shown = i < r.games.size();
        ui::set_visible(row.box, shown);
        if (!shown) {
            row.app_id = 0;
            row.detail.clear();
            continue;
        }
        const GameLine& g = r.games[i];
        row.app_id = g.key.size() == 16 ? number::parse<uint64_t>(g.key, 16).value_or(0) : 0;
        row.name->setText(game_title(g));
        const std::string split = split_line(r.consoles, g.by_console);
        row.sub->setText(split);
        row.value->setText(ui::fmt_duration(g.sum.period));
        row.detail = game_title(g) + "\n\n" + aurore::getStr("playguard/activity/group/today_is", ui::fmt_duration(g.sum.today)) + "\n" +
                     aurore::getStr("playguard/activity/group/week_is", ui::fmt_duration(g.sum.week)) + "\n" + split;
    }
    this->show_icons();
    if (!game_icons::wanted()) return;
    std::vector<u64> ids;
    for (const Row& row : this->games)
        if (row.app_id) ids.push_back(row.app_id);
    klog::verbose("tab", "activity: {} group game icon(s) asked", ids.size());
    game_icons::load(ids, ui::guarded(this->alive, [this]() { this->show_icons(); }));
}

void ActivityGroupPanel::show_icons()
{
    for (Row& row : this->games) {
        bool owned = false;
        const int texture = row.app_id ? game_icons::texture(row.app_id, owned) : 0;
        row.icon->set_game(row.app_id);
        row.icon->setScalingType(aurore::ImageScalingType::FIT);
        if (texture) {
            row.icon->arrive(texture, owned);
            continue;
        }
        row.icon->clear();
        // The homebrews together, or a game whose icon is not read: the greyed controller.
        if (const int waiting = game_icons::placeholder()) {
            row.icon->setScalingType(aurore::ImageScalingType::CENTER);
            row.icon->innerSetImage(waiting);
            row.icon->setFreeTexture(false);
        }
    }
}

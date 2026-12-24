// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/shore_rules.hpp"

#include <algorithm>
#include <utility>

#include <aurore/cadran/ui/cadran_kit.hpp>

#include "action/play_data.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_logic.hpp"
#include "action/week_edit.hpp"
#include "activity/pin_activity.hpp"
#include "activity/profiles_activity.hpp"
#include "activity/shore_parts.hpp"
#include "activity/tab_screen_activity.hpp"
#include "app.hpp"
#include "tab/restrictions_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/activity_summary.hpp"
#include "util/config.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "util/profiles.hpp"
#include "view/cadran_week.hpp"

using namespace aurore::literals;

namespace shore_rules
{

namespace
{
namespace scene = horizon_scene;
using shore_parts::Actions;
using shore_parts::StateRow;
using shore_parts::Tile;
using Now = std::shared_ptr<const overview::Reading>;

constexpr float MORE_TOP = 164, WAITING_TOP = 516, TILES_TOP = 566;
constexpr float TILE = 68, WAITING = 42;
constexpr float HEAD_ROOM = 860;   // up to the state at the right
constexpr float HEAD_ROOM_LARGE = 680, MORE_TOP_LARGE = 208;   // the same with larger text
constexpr float DAYS_OUT = 14;   // the week reaches past the margins: an arc stands at each

// A key and what it does while a day is edited.
void add_key(aurore::Box* row, std::initializer_list<const char*> keys, const std::string& text)
{
    auto* one = new aurore::Box(aurore::Axis::ROW);
    one->setAlignItems(aurore::AlignItems::CENTER);
    for (const char* key : keys) {
        aurore::View* mark = nullptr;
        if (std::string(key).size() > 1) mark = cadran::kit::icon(key, 20, "cadran/text");
        else mark = cadran::kit::key(key, 28);
        mark->setMarginRight(aurore::dp(6));
        one->addView(mark);
    }
    one->addView(scene::words(text, 18, "cadran/text"));
    row->addView(one);
}

class Place : public std::enable_shared_from_this<Place>
{
  public:
    Place(Now what, std::function<void()> again) : now(std::move(what)), read_again(std::move(again)) {}
    ~Place() { play_data::unlisten(this->listener); }

    void make(scene::Canvas& canvas);
    void refresh();
    void focus_day(int day)
    {
        if (this->here()) this->week->focus_day(day);
    }

  private:
    void make_week();
    void make_tiles();
    void show();
    void show_waiting();
    void show_played();
    void show_tiles();
    void show_bedtimes();
    void show_hints(bool editing);
    std::string day_words(int day) const;
    bool here() const { return !this->alive.expired(); }
    std::function<void()> guarded(void (Place::*then)());

    Now                   now;
    std::function<void()> read_again;
    WeekEdit&             edit = console_week();   // the Play timer tab's too
    uint32_t              played[7] = {};
    bool                  played_ok = false;
    int                   listener  = 0;
    std::weak_ptr<bool>   alive;        // while its views are there
    aurore::ActionIdentifier save_action = 0, pick_hint = 0, none_hint = 0;

    scene::Canvas*   body    = nullptr;
    StateRow*        states  = nullptr;
    scene::Headline* head    = nullptr;
    CadranWeekView*  week    = nullptr;
    aurore::Label*   said    = nullptr;
    aurore::Box*     discard = nullptr;
    aurore::Box*     save    = nullptr;
    aurore::Box*     tiles   = nullptr;
    aurore::Box*     keys    = nullptr;
    Tile*            bed     = nullptr;
    Tile*            time_up = nullptr;
    Tile*            age     = nullptr;
    Tile*            pin     = nullptr;
};

// The place's own canvas: + saves while the focus is in it, and it says when it goes.
class Body : public scene::Canvas
{
  public:
    Body() : scene::Canvas(aurore::dp(scene::BAR)) {}
    const std::shared_ptr<bool> token = std::make_shared<bool>(true);
};

std::function<void()> Place::guarded(void (Place::*then)())
{
    return [weak = this->weak_from_this(), then]() {
        const auto place = weak.lock();
        if (place && place->here()) (place.get()->*then)();
    };
}

void Place::make(scene::Canvas& canvas)
{
    auto* made  = new Body();
    this->body  = made;
    this->alive = made->token;
    this->save_action = this->pick_hint = this->none_hint = 0;
    canvas.addView(made);
    this->edit.read(this->now->pt);

    this->states = new StateRow(this->now, true);
    this->body->put(this->states, shore_parts::STATE_TOP);
    this->head = this->body->headline(scene::Headline::Kind::NAME);
    this->head->set_room(HEAD_ROOM);
    // Larger text pushes the line under the headline down to the buttons: they go
    // down with it, and that line stops before them
    const bool large = aurore::Label::getFontScale() > 1.05f;
    if (large) this->head->getChildren()[1]->setMaxWidth(aurore::dp(HEAD_ROOM_LARGE));

    // Before the week: ↑ from it goes there
    aurore::Box* more = this->body->row(large ? MORE_TOP_LARGE : MORE_TOP);
    more->addView(scene::spacer());
    more->addView(cadran::mosaic::shortcut("user", "playguard/play_timer/profiles"_i18n, "", 44));
    more->getChildren().back()->setId("home/profiles");
    more->getChildren().back()->registerClickAction([](aurore::View*) {
        klog::info("home", "rules: profiles opened ({} saved)", profiles::count());
        aurore::Application::pushActivity(new ProfilesActivity());
        return true;
    });
    more->addView(cadran::mosaic::shortcut("settings", "playguard/home/all_rules"_i18n, "", 44));
    more->getChildren().back()->setId("home/all_rules");
    more->getChildren().back()->registerClickAction([](aurore::View*) {
        klog::info("home", "rules: the whole Play timer tab opened");
        TabScreenActivity::open(ui::tab::play_timer, "pt_days");
        return true;
    });

    this->make_week();

    aurore::Box* waiting = this->body->row(WAITING_TOP);
    waiting->setHeight(aurore::dp(WAITING));
    this->said = scene::words("", 19);
    this->said->setGrow(1);
    this->said->setWidth(0);
    waiting->addView(this->said);
    const auto small = [&](const std::string& id, const std::string& text, std::function<void()> press) {
        aurore::Box* one = cadran::mosaic::shortcut("", text, "", shore_parts::PILL);
        one->setId("home/" + id);
        one->setShrink(0);
        one->registerClickAction([id, press = std::move(press)](aurore::View*) {
            klog::info("home", "rules: '{}' pressed", id);
            press();
            return true;
        });
        waiting->addView(one);
        return one;
    };
    this->discard = small("week_discard", "playguard/cadran/week/discard"_i18n, [this]() { this->edit.discard(this->guarded(&Place::show)); });
    this->save    = small("week_save", "playguard/play_timer/perday/section_save"_i18n, [this]() { this->edit.save(this->read_again); });

    this->make_tiles();
    if (!this->listener)
        this->listener = play_data::listen([this]() {
            if (this->here()) this->show_played();
        });
    this->show();
    this->show_played();
    canvas.setLastFocusedView(this->body);
    this->body->setLastFocusedView(this->week);
}

void Place::make_week()
{
    this->week = new CadranWeekView(CadranWeekView::Shape::ARCS);
    this->week->setId(WEEK);
    this->body->put(this->week, scene::SHORE);
    this->week->setPositionTop(cadran::mosaic::Landscape::down(scene::SHORE) - aurore::dp(scene::BAR + CadranWeekView::ARCS_GROUND));
    this->week->setPositionLeft(aurore::dp(scene::SIDES - DAYS_OUT));
    this->week->setPositionRight(aurore::dp(scene::SIDES - DAYS_OUT));
    this->week->set_can_edit([this]() { return this->edit.may_edit(); });
    this->week->set_on_change([this](int day, uint16_t minutes) {
        this->edit.set(day, minutes);
        this->show();
    });
    this->week->set_on_pick([this](int day) { this->edit.pick(day, this->guarded(&Place::show)); });
    this->week->set_on_copy([this](int day, bool weekend) {
        this->edit.copy(day, weekend);
        this->show();
    });
    this->week->set_on_focus([this](int) { this->show_waiting(); });
    this->week->set_on_mode([this](bool editing) {
        klog::verbose("home", "rules: week {}", editing ? "edited" : "left");
        ui::set_visible(this->tiles, !editing);
        ui::set_visible(this->keys, editing);
        this->show_bedtimes();
        this->show_hints(editing);
    });
}

void Place::make_tiles()
{
    this->tiles = this->body->row(TILES_TOP);
    this->tiles->setHeight(aurore::dp(TILE));
    this->tiles->setAlignItems(aurore::AlignItems::STRETCH);
    this->bed     = new Tile("bedtime", "moon", [this]() { pt_flow::choose_bedtime(this->now->pt, this->read_again); });
    this->time_up = new Tile("time_up", "timer", [this]() { pt_flow::choose_time_up(this->now->pt, this->read_again); });
    this->tiles->addView(this->bed);
    this->tiles->addView(this->time_up);
    this->age = new Tile("age", "shield", []() { RestrictionsTab::open_screen(); });
    this->pin = new Tile("pin", "lock", []() { aurore::Application::pushActivity(new PinActivity()); });
    this->tiles->addView(this->age);
    this->tiles->addView(this->pin);

    this->keys = this->body->row(TILES_TOP);
    this->keys->setHeight(aurore::dp(TILE));
    this->keys->setJustifyContent(aurore::JustifyContent::CENTER);
    this->keys->setGap(aurore::dp(24));
    add_key(this->keys, { "caret-up", "caret-down" }, "playguard/cadran/week/step"_i18n);
    add_key(this->keys, { "L" }, "playguard/cadran/week/weekdays"_i18n);
    add_key(this->keys, { "R" }, "playguard/cadran/week/weekend"_i18n);
    ui::set_visible(this->keys, false);
}

void Place::refresh()
{
    if (!this->here()) return;
    this->edit.read(this->now->pt);
    this->show();
    if (!play_data::fresh("", std::chrono::minutes(5)) && !play_data::busy("")) play_data::fetch(nullptr);
}

void Place::show()
{
    this->states->show(this->week);
    const PtState& pt = this->now->pt;
    if (!pt.fw_supported) this->head->set("playguard/play_timer/fw_too_old_short"_i18n, "");
    else if (!this->edit.valid()) this->head->set("cadran/common/unavailable"_i18n, "playguard/play_timer/perday/unavailable"_i18n);
    else {
        const std::string profile = profiles::match(this->edit.pending());
        const std::string shared  = "playguard/home/shared_limit"_i18n;
        this->head->set(week_words::summary(this->edit.pending()), profile.empty() ? shared : aurore::getStr("playguard/cadran/week/profile", profile) + " · " + shared);
    }
    if (this->edit.valid()) this->week->show(this->edit.pending(), this->edit.saved());
    this->show_bedtimes();
    this->show_waiting();
    this->show_tiles();
}

// What X and Y do to the day edited, in the footer over what they do elsewhere: the day itself
// takes the presses.
void Place::show_hints(bool editing)
{
    const auto taken = [](aurore::View*) { return true; };
    if (editing && !this->pick_hint) {
        this->pick_hint = this->body->registerAction("playguard/cadran/week/pick"_i18n, aurore::BUTTON_X, taken);
        this->none_hint = this->body->registerAction("playguard/cadran/week/none"_i18n, aurore::BUTTON_Y, taken);
    } else if (!editing && this->pick_hint) {
        this->body->unregisterAction(std::exchange(this->pick_hint, 0));
        this->body->unregisterAction(std::exchange(this->none_hint, 0));
    }
    aurore::Application::getGlobalHintsUpdateEvent()->fire();
}

// Each day's under the week, when they differ.
void Place::show_bedtimes()
{
    std::string beds[7];
    const PtState& pt = this->now->pt;
    if (pt.valid && pt_logic::bedtime_layout_ok(pt, ui::today_weekday()) && !pt_logic::bedtime_uniform(pt, nullptr))
        for (int d = 0; d < 7; d++) beds[d] = pt.bed[d].on ? date::hh_mm(pt.bed[d].hour, pt.bed[d].minute) : "—";
    this->week->show_bedtimes(beds);
}

void Place::show_played()
{
    const auto stats = play_data::latest("");
    this->played_ok = stats && stats->windows_ok;
    std::ranges::fill(this->played, 0);
    if (this->played_ok) {
        uint64_t totals[7] = {};
        activity_summary::day_totals(*stats, totals);
        for (int k = 0; k < 7; k++)
            if (stats->day_wday[k] < 7) this->played[stats->day_wday[k]] = (uint32_t)(totals[k] / 60);
    }
    this->week->show_played(this->played, this->played_ok);
    this->show_waiting();
}

// "Friday: 1 h 20 played of 2 h".
std::string Place::day_words(int day) const
{
    const std::string time  = ui::fmt_played((uint16_t)std::min<uint32_t>(this->played[day], 24 * 60));
    const std::string name  = CadranWeekView::last_week(day) ? aurore::getStr("playguard/cadran/week/last_week_day", ui::day_name(day)) : ui::day_name(day);
    const uint16_t    limit = this->edit.pending()[day];
    return limit == PT_DAY_NOLIMIT ? aurore::getStr("playguard/cadran/week/played_day_free", name, time)
                                   : aurore::getStr("playguard/cadran/week/played_day", name, time, ui::fmt_played(limit));
}

// The line under the week: the changes to save, else what was played on the day under the focus.
void Place::show_waiting()
{
    if (!this->here() || !this->save) return;
    const int changed = this->edit.changed();
    const int day     = this->week->focused_day();
    ui::set_text(this->said, changed                          ? this->edit.changes_text()
                             : day >= 0 && this->played_ok    ? this->day_words(day)
                                                              : pt_flow::bonus_text());
    this->said->setThemeColor("textColor", changed ? "cadran/amber" : "cadran/text2");
    aurore::View* focus = aurore::Application::getCurrentFocus();
    if (!changed && (focus == this->save || focus == this->discard)) aurore::Application::giveFocus(this->week);
    ui::set_visible(this->save, changed > 0);
    ui::set_visible(this->discard, changed > 0);
    // + saves from anywhere in the place while there is something to save
    if (changed && !this->save_action)
        this->save_action = this->body->registerAction("", aurore::BUTTON_START, [this](aurore::View*) {
            this->edit.save(this->read_again);
            return true;
        });
    else if (!changed && this->save_action) this->body->unregisterAction(std::exchange(this->save_action, 0));
    if (changed) this->body->updateActionHint(aurore::BUTTON_START, aurore::getStr("playguard/play_timer/perday/save_hint", changed));
    aurore::Application::getGlobalHintsUpdateEvent()->fire();
}

void Place::show_tiles()
{
    const overview::Reading& r = *this->now;
    const PtState& pt = r.pt;
    PtBedtime same;
    if (pt_logic::bedtime_layout_ok(pt, ui::today_weekday()) && !pt_logic::bedtime_uniform(pt, &same))
        this->bed->set("playguard/play_timer/bedtime_varies"_i18n, "playguard/play_timer/section_bedtime"_i18n);
    else {
        const PtBedtime& today = pt.bed[ui::today_weekday()];
        const bool on = pt.bedtime_valid && pt.bedtime_enabled;
        this->bed->set(on ? date::hh_mm(pt.bedtime_hour, pt.bedtime_minute) + " → " + date::hh_mm(today.end_hour, today.end_minute) : "playguard/common/off"_i18n,
                       "playguard/play_timer/section_bedtime"_i18n);
    }
    // What is set, then what that is
    this->time_up->set(pt_flow::time_up_text(pt), "playguard/play_timer/time_up"_i18n);
    this->age->set(r.status.safety_level_ok ? ui::level_name(r.status.safety_level) : "cadran/common/unavailable"_i18n, "playguard/restrictions/title"_i18n);
    this->pin->set(r.has_pin ? "playguard/cadran/today/pin_set"_i18n : "playguard/cadran/today/no_pin"_i18n, "playguard/security/pin"_i18n);
    for (Tile* tile : { this->bed, this->time_up }) tile->setAlpha(app::read_only() || !pt.fw_supported ? shore_parts::OFF : 1);
}
}   // namespace

Rules make(Now now, std::function<void()> on_shown, std::function<void()> read_again)
{
    const auto made = std::make_shared<Place>(std::move(now), std::move(read_again));
    return { { "play_timer", "playguard/home/rules"_i18n,
               [made, on_shown = std::move(on_shown)](scene::Canvas& canvas, scene::Scene&) {
                   on_shown();
                   made->make(canvas);
               },
               [made]() { made->refresh(); } },
             [made](int day) { made->focus_day(day); } };
}

}   // namespace shore_rules

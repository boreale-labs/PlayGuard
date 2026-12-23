// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "view/cadran_week.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <format>

#include <aurore/cadran/ui/effects.hpp>
#include <aurore/cadran/ui/motion.hpp>

#include "action/pt_logic.hpp"
#include "ui/play_ui.hpp"
#include "util/week_start.hpp"

using namespace aurore::literals;

namespace
{
constexpr float COL_HEIGHT = 262.0f;
// A bar's way to a new height (µs), and the gap between two bars moving
// together (a day copied to the others).
constexpr float BAR_MOVE_US   = 180000.0f;
constexpr int   BAR_STAGGER_MS = 35;
constexpr float BED_HEIGHT = 24.0f;   // the bedtimes' line, when shown
// The tallest bar still leaves room in its column (262 less its padding, 18,
// the arrows, 52, the value, 31, the day's name, 16, and 8 under the bar):
// taller, the day's name was squeezed to nothing.
constexpr float BAR_MAX    = 136.0f;
constexpr float BAR_MIN    = 6.0f;
constexpr int   STEP       = 15;
// The arcs: a half circle over the ground, a light at the limit
constexpr float ARC_RADIUS = 62.0f, ARC_LINE = 9.0f, ARC_LIGHT = 9.0f, ARC_TOP = 30.0f;
constexpr float ARCS_HEIGHT = CadranWeekView::ARCS_GROUND + 58.0f;   // the day and what is under it
constexpr int   ARCS_SCALE = 240;                                    // minutes, at least

float dp(float size)
{
    return aurore::dp(size);
}
}   // namespace

// A day: tells the view when it takes or loses the focus.
class CadranWeekView::Column : public aurore::Box
{
  public:
    Column(CadranWeekView* week, int weekday)
        : aurore::Box(aurore::Axis::COLUMN), owner(week), day(weekday) {}
    void onFocusGained() override
    {
        aurore::Box::onFocusGained();
        this->owner->focused = this->day;
        // Reached any other way than left / right while editing (the stick
        // from elsewhere, back from a dialog): not editing.
        if (!this->owner->moving) this->owner->set_edit(false);
        this->owner->render();
        if (this->owner->on_focus) this->owner->on_focus(this->day);
    }
    void onFocusLost() override
    {
        aurore::Box::onFocusLost();
        if (this->owner->focused == this->day) this->owner->focused = -1;
        this->owner->render();
        if (this->owner->on_focus) this->owner->on_focus(this->owner->focused);
    }

  private:
    CadranWeekView* owner;
    int day;
};

// A day's limit on the way of its light: from the left, as far as the limit goes on the
// week's scale; what was played over it, in amber past the limit.
class CadranWeekView::Arc : public aurore::Box
{
  public:
    Arc() : aurore::Box(aurore::Axis::COLUMN)
    {
        this->setWidth(dp((ARC_RADIUS + ARC_LIGHT) * 2));
        this->setHeight(dp(ARCS_GROUND - ARC_TOP));
        this->setAlignItems(aurore::AlignItems::CENTER);
        this->setJustifyContent(aurore::JustifyContent::FLEX_END);
    }

    float limit = 0, played = 0;   // shares of the scale
    bool  none = true, changed = false, faint = false;

    void draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style style, aurore::FrameContext* ctx) override
    {
        const bool  light = aurore::Application::getThemeVariant() == aurore::ThemeVariant::LIGHT;
        const float cx = x + width / 2, ground = y + height, r = dp(ARC_RADIUS);
        const NVGcolor steel = light ? nvgRGB(255, 255, 255) : ctx->theme["cadran/text"];
        const NVGcolor ink   = ctx->theme[this->changed ? "cadran/amber_fill" : "cadran/teal_fill"];
        const auto stroke = [&](float from, float to, NVGcolor color, float shown) {
            if (to <= from) return;
            color.a = shown;
            nvgBeginPath(vg);
            nvgArc(vg, cx, ground, r, NVG_PI * (1 + from), NVG_PI * (1 + to), NVG_CW);
            nvgStrokeColor(vg, this->a(color));
            nvgStrokeWidth(vg, dp(ARC_LINE));
            nvgStroke(vg);
        };
        nvgSave(vg);
        nvgLineCap(vg, NVG_BUTT);
        // No limit: the whole way open, faint
        stroke(this->none ? 0 : this->limit, 1, steel, light ? 0.75f : 0.24f);
        if (!this->none) {
            const float within = std::min(this->played, this->limit);
            stroke(0, within, ink, this->faint ? 0.72f : 1.0f);
            stroke(within, this->limit, ink, 0.48f);
            stroke(this->limit, std::min(1.0f, this->played), ctx->theme["cadran/amber_fill"], this->faint ? 0.6f : 1.0f);
        }
        nvgRestore(vg);
        if (!this->none) {
            const float turned = NVG_PI * (1 + this->limit);
            nvgBeginPath(vg);
            nvgCircle(vg, cx + r * std::cos(turned), ground + r * std::sin(turned), dp(ARC_LIGHT));
            nvgFillColor(vg, this->a(steel));
            nvgFill(vg);
            nvgStrokeColor(vg, this->a(light ? ctx->theme["cadran/text"] : ctx->theme["aurore/background"]));
            nvgStrokeWidth(vg, dp(2));
            nvgStroke(vg);
        }
        aurore::Box::draw(vg, x, y, width, height, style, ctx);
    }
};

float CadranWeekView::height() const
{
    return this->shape == Shape::ARCS ? dp(ARCS_HEIGHT) : COL_HEIGHT;
}

aurore::View* CadranWeekView::make_bar(Col& c)
{
    c.bar = new aurore::Box();
    c.bar->setWidth(56);
    c.bar->setHeight(BAR_MIN);
    c.bar->setCornerRadius(12);
    c.bar->setMarginBottom(8);
    c.bar->setAxis(aurore::Axis::COLUMN);
    c.bar->setJustifyContent(aurore::JustifyContent::FLEX_END);
    c.bar->setAlignItems(aurore::AlignItems::STRETCH);
    c.fill = new aurore::Box(aurore::Axis::COLUMN);
    c.fill->setCornerRadius(12);
    c.fill->setHeight(0);
    c.fill->setJustifyContent(aurore::JustifyContent::FLEX_END);
    c.fill->setAlignItems(aurore::AlignItems::STRETCH);
    c.fill->setVisibility(aurore::Visibility::GONE);
    c.within = new aurore::Box();
    c.within->setCornerRadius(12);
    c.within->setHeight(0);
    c.within->setVisibility(aurore::Visibility::GONE);
    c.fill->addView(c.within);
    c.bar->addView(c.fill);
    return c.bar;
}

aurore::View* CadranWeekView::make_arc(Col& c, aurore::View* value)
{
    c.arc = new Arc();
    c.arc->addView(value);
    return c.arc;
}

CadranWeekView::CadranWeekView(Shape what) : shape(what)
{
    this->setAxis(aurore::Axis::ROW);
    this->setAlignItems(aurore::AlignItems::FLEX_END);
    this->setJustifyContent(aurore::JustifyContent::SPACE_BETWEEN);
    this->setHeight(this->height());
    this->setFocusable(false);
    const bool arcs = this->shape == Shape::ARCS;

    // The days from the week's first day (Preferences › The week starts on).
    this->first_day = ui::week_first();
    for (int i = 0; i < 7; i++) {
        const int d = week_start::day_at(i, this->first_day);
        Col& c = this->cols[d];
        c.box = new Column(this, d);
        c.box->setGrow(1.0f);
        c.box->setWidth(0);
        c.box->setHeight(this->height());
        c.box->setAlignItems(aurore::AlignItems::CENTER);
        c.box->setJustifyContent(arcs ? aurore::JustifyContent::FLEX_START : aurore::JustifyContent::FLEX_END);
        if (arcs) c.box->setPadding(dp(4), 0, 0, 0);
        else c.box->setPadding(10, 6, 8, 6);
        c.box->setCornerRadius(18);
        c.box->setFocusable(true);
        c.box->setHideHighlightBackground(true);
        c.box->setHighlightCornerRadius(18);
        c.box->setMarginRight(i < 6 ? 8 : 0);

        c.up = new CadranIcon();
        c.up->setIcon("caret-up");
        c.up->setWidth(22);
        c.up->setHeight(22);
        c.up->setThemeColor("color", "cadran/teal");
        c.up->setMarginBottom(4);
        c.box->addView(c.up);
        auto* value_row = new aurore::Box(aurore::Axis::ROW);
        value_row->setAlignItems(aurore::AlignItems::CENTER);
        value_row->setMarginBottom(8);
        c.over = new CadranIcon();
        c.over->setIcon("alert");
        c.over->setWidth(16);
        c.over->setHeight(16);
        c.over->setThemeColor("color", "cadran/coral");
        c.over->setMarginRight(5);
        c.over->setVisibility(aurore::Visibility::GONE);
        value_row->addView(c.over);
        c.value = new CadranDigits();
        c.value->setFontSize(arcs ? dp(24) : 20);
        value_row->addView(c.value);
        if (!arcs) c.box->addView(value_row);
        c.box->addView(arcs ? this->make_arc(c, value_row) : this->make_bar(c));
        c.day = new aurore::Label();
        c.day->setFontSize(16);
        c.day->setSingleLine(true);
        c.day->setText(arcs ? ui::day_name(d) : ui::day_short(d));
        if (arcs) {
            c.day->setFontSize(dp(19));
            c.day->setMarginTop(dp(10));
            c.day->setShrinkToFit(true);
            c.day->setShrinkToFitMin(15);
            c.day->setMaxWidthPercentage(94);
        }
        c.box->addView(c.day);
        c.down = new CadranIcon();
        c.down->setIcon("caret-down");
        c.down->setWidth(22);
        c.down->setHeight(22);
        c.down->setThemeColor("color", "cadran/teal");
        c.down->setMarginTop(arcs ? 0 : 4);
        c.box->addView(c.down);
        c.bed = new aurore::Box(aurore::Axis::ROW);
        c.bed->setAlignItems(aurore::AlignItems::CENTER);
        c.bed->setHeight(BED_HEIGHT - 4);
        c.bed->setMarginTop(arcs ? 0 : 4);
        c.bed->setVisibility(aurore::Visibility::GONE);
        CadranIcon* moon = new CadranIcon();
        moon->setIcon("moon");
        moon->setWidth(13);
        moon->setHeight(13);
        moon->setThemeColor("color", "cadran/text3");
        moon->setMarginRight(4);
        c.bed->addView(moon);
        c.bed_time = new aurore::Label();
        c.bed_time->setFontSize(14);
        c.bed_time->setSingleLine(true);
        c.bed_time->setThemeColor("textColor", "cadran/text2");
        c.bed->addView(c.bed_time);
        c.box->addView(c.bed);

        // A starts and ends the edit; editing, the stick and the shoulders
        // edit the day (their hints are on the screen, under the week), and
        // B ends it. Not editing, they do what they do anywhere else.
        c.box->registerAction("playguard/cadran/week/edit"_i18n, aurore::BUTTON_A, [this](aurore::View*) {
            if (!this->edit && this->can_edit && !this->can_edit()) return true;
            this->set_edit(!this->edit);
            return true;
        });
        // X: told by the keys under the week, not in the footer (+ Save and
        // the global hints already fill it while a day is edited).
        c.box->registerAction("playguard/cadran/week/pick"_i18n, aurore::BUTTON_X, [this, d](aurore::View*) {
            if (this->can_edit && !this->can_edit()) return true;
            if (this->on_pick) this->on_pick(d);
            return true;
        }, true);
        c.box->registerAction("", aurore::BUTTON_B, [this](aurore::View*) {
            if (!this->edit) return false;
            this->set_edit(false);
            return true;
        }, true);
        c.box->registerAction("", aurore::BUTTON_NAV_UP, [this, d](aurore::View*) {
            if (!this->edit) return false;
            this->nudge(d, STEP);
            return true;
        }, true, true);
        c.box->registerAction("", aurore::BUTTON_NAV_DOWN, [this, d](aurore::View*) {
            if (!this->edit) return false;
            this->nudge(d, -STEP);
            return true;
        }, true, true);
        c.box->registerAction("", aurore::BUTTON_NAV_LEFT, [this, d](aurore::View*) { return this->step(d, -1); }, true, true);
        c.box->registerAction("", aurore::BUTTON_NAV_RIGHT, [this, d](aurore::View*) { return this->step(d, 1); }, true, true);
        c.box->registerAction("", aurore::BUTTON_LB, [this, d](aurore::View*) {
            if (!this->edit) return false;
            if (this->on_copy) this->on_copy(d, false);
            return true;
        }, true);
        c.box->registerAction("", aurore::BUTTON_RB, [this, d](aurore::View*) {
            if (!this->edit) return false;
            if (this->on_copy) this->on_copy(d, true);
            return true;
        }, true);
        c.box->registerAction("", aurore::BUTTON_Y, [this, d](aurore::View*) {
            if (!this->edit) return false;
            if (this->on_change) this->on_change(d, PT_DAY_NOLIMIT);
            return true;
        }, true);
        c.box->addGestureRecognizer(new aurore::TapGestureRecognizer([this, d](aurore::TapGestureStatus status, aurore::Sound* sound) {
            if (status.state != aurore::GestureState::END) return;
            *sound = aurore::SOUND_CLICK;
            this->tap(d, status.position.y);
        }));
        this->addView(c.box);
    }
}

void CadranWeekView::tap(int day, float y)
{
    Column* box = this->cols[day].box;
    if (!this->edit || this->focused != day) {
        if (this->can_edit && !this->can_edit()) {
            aurore::Application::giveFocus(box);
            return;
        }
        this->moving = this->edit;   // from another day being edited: the edit goes on
        aurore::Application::giveFocus(box);
        this->moving = false;
        this->set_edit(true);
        return;
    }
    const float third = box->getHeight() / 3;
    if (y < box->getY() + third) this->nudge(day, STEP);
    else if (y > box->getY() + 2 * third) this->nudge(day, -STEP);
    else this->set_edit(false);
}

void CadranWeekView::set_edit(bool on)
{
    if (this->edit == on) return;
    this->edit = on;
    // Editing, A names the day whose edit it ends ("Done with Monday"): the
    // changes are saved with + or Save, not by it.
    for (int d = 0; d < 7; d++)
        this->cols[d].box->updateActionHint(
            aurore::BUTTON_A, on ? aurore::getStr("playguard/cadran/week/done_day", aurore::getStr(std::format("cadran/days_lower/{}", d)))
                               : "playguard/cadran/week/edit"_i18n);
    aurore::Application::getGlobalHintsUpdateEvent()->fire();
    this->render();
    if (this->on_mode) this->on_mode(on);
}

void CadranWeekView::focus_day(int day)
{
    if (day >= 0 && day <= 6) aurore::Application::giveFocus(this->cols[day].box);
}

bool CadranWeekView::step(int day, int direction)
{
    if (!this->edit) return false;
    const int next = week_start::place(day, this->first_day) + direction;
    if (next < 0 || next > 6) return true;   // the edit stays in the week
    this->moving = true;
    aurore::Application::giveFocus(this->cols[week_start::day_at(next, this->first_day)].box);
    this->moving = false;
    return true;
}

void CadranWeekView::nudge(int day, int delta)
{
    if (!this->valid || !this->on_change) return;
    const uint16_t cur = this->days[day];
    const int v = cur == PT_DAY_NOLIMIT ? (delta > 0 ? 0 : 1440) : (int)cur;
    // Held: 15 min a press, then whole hours, as the minutes prompt.
    this->on_change(day, (uint16_t)pt_logic::held_step(this->held, v, delta, aurore::getCPUTimeUsec()));
}

void CadranWeekView::show(const uint16_t shown[7], const uint16_t saved[7])
{
    for (int d = 0; d < 7; d++) {
        this->days[d] = shown[d];
        this->live[d] = saved[d];
    }
    this->valid = true;
    this->render();
}

void CadranWeekView::show_played(const uint32_t minutes[7], bool ok)
{
    for (int d = 0; d < 7; d++) this->played[d] = ok ? minutes[d] : 0;
    this->played_ok = ok;
    this->render();
}

void CadranWeekView::show_bedtimes(const std::string texts[7])
{
    bool any = false;
    for (int d = 0; d < 7; d++) any = any || !texts[d].empty();
    // The arcs have the room already, where the arrow is while a day is edited
    const bool  arcs   = this->shape == Shape::ARCS;
    const float height = this->height() + (any && !arcs ? BED_HEIGHT : 0);
    this->setHeight(height);
    for (int d = 0; d < 7; d++) {
        Col& c = this->cols[d];
        c.box->setHeight(height);
        c.bed_time->setText(texts[d]);
        const bool room = !arcs || !(this->edit && d == this->focused);
        c.bed->setVisibility(any && room ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
    }
}

void CadranWeekView::set_on_change(std::function<void(int, uint16_t)> f) { this->on_change = std::move(f); }
void CadranWeekView::set_on_pick(std::function<void(int)> f) { this->on_pick = std::move(f); }
void CadranWeekView::set_on_copy(std::function<void(int, bool)> f) { this->on_copy = std::move(f); }
void CadranWeekView::set_can_edit(std::function<bool()> f) { this->can_edit = std::move(f); }
void CadranWeekView::set_on_mode(std::function<void(bool)> f) { this->on_mode = std::move(f); }
void CadranWeekView::set_on_focus(std::function<void(int)> f) { this->on_focus = std::move(f); }

void CadranWeekView::onThemeChanged()
{
    aurore::Box::onThemeChanged();
    if (this->bars_set) this->render();
}

// The week's first day changed (Preferences): the days take their new places.
void CadranWeekView::reorder()
{
    const int first = ui::week_first();
    if (first == this->first_day) return;
    this->first_day = first;
    for (const Col& c : this->cols) this->removeView(c.box, false);
    for (int i = 0; i < 7; i++) {
        Column* box = this->cols[week_start::day_at(i, first)].box;
        box->setMarginRight(i < 6 ? 8 : 0);
        this->addView(box);
    }
}

void CadranWeekView::render()
{
    this->reorder();
    aurore::Theme theme = aurore::Application::getTheme();
    const int today = ui::today_weekday();
    const bool arcs = this->shape == Shape::ARCS;
    int top = arcs ? ARCS_SCALE : 180;
    for (int d = 0; d < 7; d++)
        if (this->days[d] != PT_DAY_NOLIMIT) top = std::max<int>(top, this->days[d]);
    float target[7];   // each bar's height asked
    for (int d = 0; d < 7; d++) {
        Col& c = this->cols[d];
        const uint16_t m = this->days[d];
        const bool is_focused = d == this->focused;
        const bool changed = this->valid && m != this->live[d];
        const bool over = this->valid && this->played_ok && m != PT_DAY_NOLIMIT && m > 0 && this->played[d] >= m;
        c.value->setText(!this->valid ? "—" : m == PT_DAY_NOLIMIT ? "—" : ui::fmt_played(m));
        // A limit gone past in coral, as its bar (the key says so), after a
        // triangle; one not
        // saved in amber, its bar ringed in amber too.
        c.value->setThemeColor("textColor", is_focused ? "cadran/teal" : changed ? "cadran/amber" : over ? "cadran/coral" : "cadran/text");
        // Not the colour alone: a triangle before it too (the key shows one).
        c.over->setVisibility(over ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
        const float bar = !this->valid || m == PT_DAY_NOLIMIT ? BAR_MIN : std::max(BAR_MIN, BAR_MAX * (float)m / (float)top);
        target[d] = bar;   // laid out below, on its way there
        c.day->setThemeColor("textColor", d == today ? "cadran/teal" : arcs ? "cadran/text" : "cadran/text3");
        // The day being edited on the soft teal, its arrows shown.
        const bool editing = is_focused && this->edit;
        c.box->setThemeColor("backgroundColor", editing ? "cadran/teal_soft" : is_focused && !arcs ? "cadran/surf2" : "cadran/none");
        c.up->setVisibility(editing ? aurore::Visibility::VISIBLE : aurore::Visibility::INVISIBLE);
        c.down->setVisibility(editing ? aurore::Visibility::VISIBLE : arcs ? aurore::Visibility::GONE : aurore::Visibility::INVISIBLE);
        if (arcs) {
            if (!c.bed_time->getFullText().empty()) c.bed->setVisibility(editing ? aurore::Visibility::GONE : aurore::Visibility::VISIBLE);
            c.value->setThemeColor("textColor", changed ? "cadran/amber" : "cadran/text");
            c.over->setVisibility(aurore::Visibility::GONE);
            c.arc->none    = !this->valid || m == PT_DAY_NOLIMIT;
            c.arc->changed = changed;
            c.arc->faint   = last_week(d);
            target[d]             = c.arc->none ? 0.0f : (float)m / (float)top;
            this->bars[d].played  = this->played_ok ? (float)this->played[d] / (float)top : 0.0f;
            continue;
        }
        c.bar->setThemeColor("backgroundColor", is_focused ? "cadran/teal_fill" : d == today ? "cadran/bar_today" : "cadran/bar");
        c.bar->setThemeColor("borderColor", "cadran/amber_fill");
        c.bar->setBorderThickness(changed ? 2 : 0);
        // What was played that day, against its limit: up to the top. Past
        // it, the bar full: the part within the limit as below it, the part
        // over it in coral at the top, as much of the bar as of the time
        // played (a third at least, to be seen). Nothing on a day without
        // a limit. Last week's days fainter.
        const bool fills = this->valid && this->played_ok && m != PT_DAY_NOLIMIT && m > 0 && this->played[d] > 0;
        this->bars[d].fill_share = fills ? std::min(1.0f, (float)this->played[d] / (float)m) : 0.0f;
        if (fills) {
            // On the focused bar (teal itself), the teal darkened.
            NVGcolor shade = theme["cadran/navy"];
            shade.a = 0.35f;
            NVGcolor played_color = is_focused ? shade : theme["cadran/teal_fill"];
            NVGcolor past = theme["cadran/coral_fill"];
            // Fainter: towards the bar's own colour, still opaque (the part
            // within the limit is drawn over the coral).
            if (last_week(d) && !is_focused) {
                const NVGcolor under = theme["cadran/bar"];
                played_color = nvgLerpRGBA(under, played_color, 0.45f);
                past = nvgLerpRGBA(under, past, 0.45f);
            }
            const float within = over ? std::min(2.0f / 3.0f, (float)m / (float)this->played[d]) : 1.0f;
            c.fill->setBackgroundColor(over ? past : played_color);
            this->bars[d].within_share = within;
            c.within->setBackgroundColor(played_color);
            c.within->setVisibility(over ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
        }
        c.fill->setVisibility(fills ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
    }
    // The bars whose height changed start moving: one after the other,
    // outward from the focused day, when several do (a copy); at once when
    // one does, or the first time, or with the motion off.
    const aurore::Time now = motion::now();
    const auto place = [this](int d) { return week_start::place(d, this->first_day); };
    int changed = 0;
    for (int d = 0; d < 7; d++) changed += target[d] != this->bars[d].to ? 1 : 0;
    for (int d = 0; d < 7; d++) {
        BarMove& b = this->bars[d];
        if (target[d] == b.to) continue;   // there, or on its way there
        if (!this->bars_set || !effects::motion()) {
            b.from  = b.to = target[d];
            b.since = 0;
            continue;
        }
        b.from = this->bar_now(d);   // from where it is drawn now
        b.to   = target[d];
        const int gap = changed > 1 && this->focused >= 0 ? std::abs(place(d) - place(this->focused)) : 0;
        b.since = now + (aurore::Time)gap * BAR_STAGGER_MS * 1000;
    }
    this->bars_set = true;
    this->layout_bars();
}

float CadranWeekView::bar_now(int day) const
{
    const BarMove& b = this->bars[day];
    if (!b.since) return b.to;
    const float t = motion::ease_out(motion::progress(b.since, BAR_MOVE_US));
    return b.from + (b.to - b.from) * t;
}

void CadranWeekView::layout_bars()
{
    for (int d = 0; d < 7; d++) {
        Col& c = this->cols[d];
        BarMove& b = this->bars[d];
        const float h = this->bar_now(d);
        if (b.since && motion::progress(b.since, BAR_MOVE_US) >= 1.0f) b.since = 0;   // arrived
        if (c.arc) {
            c.arc->limit  = h;
            c.arc->played = b.played;
            continue;
        }
        c.bar->setHeight(h);
        if (b.fill_share > 0.0f) c.fill->setHeight(std::max(6.0f, h * b.fill_share));
        c.within->setHeight(h * b.within_share);
    }
}

void CadranWeekView::draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style style,
                          aurore::FrameContext* ctx)
{
    bool on_the_move = false;
    for (const BarMove& b : this->bars) on_the_move = on_the_move || b.since != 0;
    if (on_the_move) {
        this->layout_bars();
        if (this->shape == Shape::ARCS) aurore::Application::requestRedraw();   // no height changes to ask for it
    }
    aurore::Box::draw(vg, x, y, width, height, style, ctx);
}

bool CadranWeekView::last_week(int day)
{
    const int first = ui::week_first();
    return week_start::place(day, first) > week_start::place(ui::today_weekday(), first);
}

aurore::View* CadranWeekView::create() { return new CadranWeekView(); }

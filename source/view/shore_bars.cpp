// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "view/shore_bars.hpp"

#include <algorithm>

#include <aurore/cadran/ui/effects.hpp>
#include <aurore/cadran/ui/motion.hpp>

#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "view/horizon_scene.hpp"

namespace
{
constexpr float BAR = 52, TALLEST = 156, LEAST = 5, ROUND = 9;
constexpr float VALUE = 21, VALUE_GAP = 8;    // the figure over its bar
constexpr float LINE_REACH = 9, DOT = 1.6f, DOTS_APART = 7;   // the limit's
constexpr float MIRROR = 40;                  // how deep the lake shows the bar
constexpr float GROW_US = 520000, APART_US = 45000;   // one day after the other
constexpr float SCALE_LEAST = 120;            // minutes: a short day is not a tall bar

NVGcolor steel(aurore::Theme theme)
{
    return aurore::Application::getThemeVariant() == aurore::ThemeVariant::LIGHT ? theme["cadran/text2"] : theme["cadran/text"];
}
}   // namespace

class ShoreBars::Column : public aurore::Box
{
  public:
    Column(ShoreBars* all, int at) : aurore::Box(aurore::Axis::COLUMN), bars(all), index(at)
    {
        this->setGrow(1);
        this->setWidth(0);
        this->setHeight(aurore::dp(ABOVE + BELOW));
        this->setAlignItems(aurore::AlignItems::CENTER);
        this->setFocusable(true);
        this->setHideHighlightBackground(true);
        this->setHighlightCornerRadius(aurore::dp(18));

        this->value = new CadranDigits();
        this->value->setFontSize(aurore::dp(VALUE));
        this->value->setPositionType(aurore::PositionType::ABSOLUTE);
        this->value->setPositionTop(0);
        this->value->setPositionLeft(0);
        this->addView(this->value);
        this->name = horizon_scene::words("", 19, "cadran/text", true);
        this->name->setPositionType(aurore::PositionType::ABSOLUTE);
        this->name->setPositionTop(aurore::dp(ABOVE + 12));
        this->name->setPositionLeft(0);
        this->name->setPositionRight(0);
        this->name->setHorizontalAlign(aurore::HorizontalAlign::CENTER);
        this->addView(this->name);

        this->registerClickAction([this](aurore::View*) {
            if (this->bars->on_open) this->bars->on_open(this->index);
            return true;
        });
        // A first touch chooses the day, another one opens it
        this->addGestureRecognizer(new aurore::TapGestureRecognizer([this](aurore::TapGestureStatus status, aurore::Sound* sound) {
            if (status.state != aurore::GestureState::END) return;
            *sound = aurore::SOUND_CLICK;
            if (!this->isFocused()) aurore::Application::giveFocus(this);
            else if (this->bars->on_open) this->bars->on_open(this->index);
        }));
    }

    void say(const Day& day)
    {
        const bool over = day.limit >= 0 && (int)day.minutes > day.limit;
        ui::set_text(this->name, day.name);
        this->name->setThemeColor("textColor", day.today ? "cadran/teal" : "cadran/text");
        this->value->setText(day.minutes ? ui::fmt_played((uint16_t)std::min<uint32_t>(day.minutes, 24 * 60)) : "—");
        this->value->setThemeColor("textColor", over ? "cadran/amber" : day.minutes ? "cadran/text" : "cadran/text2");
    }

    void onFocusGained() override
    {
        aurore::Box::onFocusGained();
        const bool another = this->bars->current != this->index;
        this->bars->current = this->index;
        if (another && this->bars->on_focus) this->bars->on_focus(this->index);
    }

    void draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style style, aurore::FrameContext* ctx) override
    {
        const Day&  day    = this->bars->days[(size_t)this->index];
        const float ground = y + aurore::dp(ABOVE), wide = aurore::dp(BAR), left = x + (width - wide) / 2;
        const float full   = aurore::dp(TALLEST), part = this->bars->tall(this->index);
        const float tall   = day.minutes ? std::max(aurore::dp(LEAST), full * part) : 0;
        const float limit  = day.limit >= 0 ? full * (float)day.limit / this->bars->top : -1;
        const float within = limit >= 0 ? std::min(tall, limit) : tall;
        const float round  = std::min(aurore::dp(ROUND), tall / 2);

        const auto bar = [&](float from, float to, NVGcolor ink, float upper, float lower) {
            if (to <= from) return;
            nvgBeginPath(vg);
            nvgRoundedRectVarying(vg, left, ground - to, wide, to - from, upper, upper, lower, lower);
            nvgFillColor(vg, this->a(ink));
            nvgFill(vg);
        };
        const bool over = tall > within + 0.5f;
        bar(0, within, ctx->theme["cadran/teal_fill"], over ? 0 : round, 0);
        if (over) bar(within + (within > 0 ? aurore::dp(2) : 0), tall, ctx->theme["cadran/amber_fill"], round, 0);

        // Its foot in the lake, under the strip of land
        if (tall > 0) {
            const float shore = ground + aurore::dp(5), deep = std::min(tall, aurore::dp(MIRROR));
            NVGcolor ink = ctx->theme[within > 0 ? "cadran/teal_fill" : "cadran/amber_fill"], gone = ink;
            ink.a = 0.26f * this->getAlpha();
            gone.a = 0;
            nvgBeginPath(vg);
            nvgRect(vg, left, shore, wide, deep);
            nvgFillPaint(vg, nvgLinearGradient(vg, 0, shore, 0, shore + deep, ink, gone));
            nvgFill(vg);
        }

        if (limit >= 0) {
            const float reach = aurore::dp(LINE_REACH), at = ground - limit;
            nvgBeginPath(vg);
            for (float dot = left - reach; dot <= left + wide + reach; dot += aurore::dp(DOTS_APART)) nvgCircle(vg, dot, at, aurore::dp(DOT));
            nvgFillColor(vg, this->a(steel(ctx->theme)));
            nvgFill(vg);
        }

        // Over the bar, and over the limit's line where that one would cross it
        const float room = aurore::dp(VALUE_GAP), high = this->value->getHeight();
        float under = tall;
        if (limit >= 0 && limit >= tall - 1 && limit < tall + room + high) under = limit;
        this->value->setTranslationX((width - this->value->getWidth()) / 2);
        this->value->setTranslationY(aurore::dp(ABOVE) - under - room - high);
        aurore::Box::draw(vg, x, y, width, height, style, ctx);
    }

  private:
    ShoreBars*     bars;
    int            index;
    CadranDigits*  value = nullptr;
    aurore::Label* name  = nullptr;
};

ShoreBars::ShoreBars() : aurore::Box(aurore::Axis::ROW)
{
    this->setHeight(aurore::dp(ABOVE + BELOW));
    for (int i = 0; i < 7; i++) {
        this->columns[(size_t)i] = new Column(this, i);
        this->addView(this->columns[(size_t)i]);
    }
}

void ShoreBars::show(const Days& shown)
{
    if (shown == this->days && this->since) return;
    klog::debug("home", "week: seven days shown");
    for (int i = 0; i < 7; i++) this->from[(size_t)i] = this->tall(i) * this->top;   // in minutes: the scale may change
    this->days = shown;
    this->top  = SCALE_LEAST;
    for (const Day& day : this->days) this->top = std::max({ this->top, (float)day.minutes, (float)day.limit });
    for (size_t i = 0; i < 7; i++) {
        this->from[i] = std::min(1.0f, this->from[i] / this->top);
        this->to[i]   = (float)this->days[i].minutes / this->top;
        this->columns[i]->say(this->days[i]);
    }
    this->since = motion::now();
    aurore::Application::requestRedraw();
}

float ShoreBars::tall(int index) const
{
    const auto i = (size_t)index;
    if (!this->since || !effects::motion()) return this->to[i];
    const float gone = (float)(motion::now() - this->since) - APART_US * (float)index;
    const float t    = motion::ease_out(std::clamp(gone / GROW_US, 0.0f, 1.0f));
    return this->from[i] + (this->to[i] - this->from[i]) * t;
}

void ShoreBars::focus_day(int index)
{
    aurore::Application::giveFocus(this->columns[(size_t)std::clamp(index, 0, 6)]);
}

void ShoreBars::draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style style, aurore::FrameContext* ctx)
{
    aurore::Box::draw(vg, x, y, width, height, style, ctx);
    if (this->since && effects::motion() && (float)(motion::now() - this->since) < GROW_US + APART_US * 7) aurore::Application::requestRedraw();
}

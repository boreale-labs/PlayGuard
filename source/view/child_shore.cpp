// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "view/child_shore.hpp"

#include <algorithm>
#include <cmath>

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/effects.hpp>
#include <aurore/cadran/ui/motion.hpp>

#include "ui/play_ui.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;
using cadran::mosaic::Landscape;
using cadran::mosaic::Tone;
namespace scene = horizon_scene;

namespace
{
constexpr float MIDDLE = 640, RADIUS = 300;   // the light's way, on a screen of 1280
constexpr float LINE = 11, LIGHT = 17, HALO = 74;
constexpr float HOUSE = 0.72f, HOUSE_AXIS = 150;   // where the middle of the house is in its drawing
constexpr float WORDS_TOP = 196, WORDS_WIDE = 440, FIGURE = 104;
constexpr float CHIPS_TOP = 496, THEN_TOP = 558;
constexpr int   SOON = 10;                    // minutes: the sky warms
constexpr float TRAVEL_US = 900000, SKY_US = 1600000;

bool light_theme()
{
    return aurore::Application::getThemeVariant() == aurore::ThemeVariant::LIGHT;
}
}   // namespace

// The hour of the screen over the landscape, the light's way and the light.
class ChildShore::Sky : public aurore::Box
{
  public:
    enum class Hour { DAY, EVENING, NIGHT };

    Sky()
    {
        this->setFocusable(false);
        this->setPositionType(aurore::PositionType::ABSOLUTE);
        this->setPositionTop(aurore::dp(-scene::BAR));
        this->setPositionLeft(0);
        this->setPositionRight(0);
        this->setHeight(Landscape::down(scene::SHORE));
    }

    // `part`: how much of the way is behind the light, 0 to 1; negative, no light.
    void set(float part, Hour now_is)
    {
        if (part == this->to && now_is == this->hour && this->since) return;
        this->from  = this->since ? this->now() : 0;
        this->to    = part;
        this->since = motion::now();
        if (now_is != this->hour) {
            klog::debug("cadran_child", "shore: hour {} -> {}", (int)this->hour, (int)now_is);
            this->hour  = now_is;
            this->fades = motion::now();
        }
        aurore::Application::requestRedraw();
    }

    void draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style, aurore::FrameContext* ctx) override
    {
        const float shown = effects::motion() ? motion::ease_in_out(motion::progress(this->fades, SKY_US)) : 1;
        if (this->hour != Hour::DAY) this->tint(vg, x, y, width, height, shown);
        this->veil(vg, x + width / 2, y + height, ctx->theme);
        if (this->hour == Hour::NIGHT) this->night(vg, x + width / 2, y + height, shown, ctx->theme);
        this->way(vg, x + width / 2, y + height, ctx->theme);
        if (effects::motion() && ((this->since && motion::progress(this->since, TRAVEL_US) < 1) || motion::progress(this->fades, SKY_US) < 1))
            aurore::Application::requestRedraw();
    }

  private:
    float now() const
    {
        if (!effects::motion()) return this->to;
        const float t = motion::ease_in_out(motion::progress(this->since, TRAVEL_US));
        return std::max(0.0f, this->from) + (this->to - std::max(0.0f, this->from)) * t;
    }

    // Warm towards the horizon in the evening, deep from the top at night
    void tint(NVGcontext* vg, float x, float y, float width, float height, float shown)
    {
        const bool evening = this->hour == Hour::EVENING;
        NVGcolor top = evening ? nvgRGB(0xb4, 0x4a, 0x2a) : light_theme() ? nvgRGB(0x8f, 0x9d, 0xd8) : nvgRGB(0x05, 0x09, 0x1c);
        NVGcolor low = evening ? nvgRGB(0xff, 0x9a, 0x4d) : top;
        top.a = (evening ? 0.10f : light_theme() ? 0.42f : 0.62f) * shown;
        low.a = (evening ? (light_theme() ? 0.40f : 0.34f) : light_theme() ? 0.12f : 0.18f) * shown;
        nvgBeginPath(vg);
        nvgRect(vg, x, y, width, height);
        nvgFillPaint(vg, this->a(nvgLinearGradient(vg, 0, y, 0, y + height, top, low)));
        nvgFill(vg);
    }

    // Behind the words, for them to read on any part of the sky
    void veil(NVGcontext* vg, float cx, float ground, aurore::Theme theme)
    {
        NVGcolor dark = theme["aurore/background"], gone = dark;
        dark.a = 0.55f;
        gone.a = 0;
        const float r = aurore::dp(RADIUS), cy = ground - r * 0.55f;
        nvgBeginPath(vg);
        nvgRect(vg, cx - r, ground - r * 1.5f, r * 2, r * 1.5f);
        nvgFillPaint(vg, this->a(nvgRadialGradient(vg, cx, cy, r * 0.25f, r * 0.92f, dark, gone)));
        nvgFill(vg);
    }

    void night(NVGcontext* vg, float cx, float ground, float shown, aurore::Theme theme)
    {
        // Stars where nothing is written, always the same ones
        const NVGcolor white = light_theme() ? nvgRGB(255, 255, 255) : theme["cadran/text"];
        nvgBeginPath(vg);
        for (int i = 0; i < 34; i++) {
            const float across = std::fmod((float)i * 0.618034f, 1.0f), down = std::fmod((float)i * 0.754878f, 1.0f);
            const float sx = cx + (across - 0.5f) * aurore::dp(1200), sy = ground - aurore::dp(170 + 220 * down);
            const float off = std::hypot(sx - cx, sy - ground);
            if (off > aurore::dp(RADIUS - 30) && off < aurore::dp(RADIUS + 26)) continue;
            if (off < aurore::dp(RADIUS)) continue;
            nvgCircle(vg, sx, sy, aurore::dp(i % 5 == 0 ? 2.0f : 1.2f));
        }
        NVGcolor star = white;
        star.a = 0.8f * shown;
        nvgFillColor(vg, this->a(star));
        nvgFill(vg);

        // The moon at the top of the way, a crescent rising into place
        const float r = aurore::dp(25), mx = cx, my = ground - aurore::dp(RADIUS) + aurore::dp(26) * (1 - shown);
        NVGcolor halo = nvgRGB(0xff, 0xe9, 0xbd), gone = halo;
        halo.a = 0.42f * shown;
        gone.a = 0;
        nvgBeginPath(vg);
        nvgCircle(vg, mx, my, r * 3.2f);
        nvgFillPaint(vg, this->a(nvgRadialGradient(vg, mx, my, r * 0.6f, r * 3.2f, halo, gone)));
        nvgFill(vg);
        NVGcolor moon = nvgRGB(0xff, 0xf1, 0xd2);
        moon.a = shown;
        nvgBeginPath(vg);
        // The outer edge, then back along a circle further to the right
        constexpr float OPEN = 0.95f;
        nvgArc(vg, mx, my, r, -OPEN, OPEN, NVG_CCW);
        const float ex = std::cos(OPEN) * r, ey = std::sin(OPEN) * r, inner = std::hypot(ex - r * 0.62f, ey);
        const float turn = std::atan2(ey, ex - r * 0.62f);
        nvgArc(vg, mx + r * 0.62f, my, inner, turn, -turn + NVG_PI * 2, NVG_CW);
        nvgClosePath(vg);
        nvgFillColor(vg, this->a(moon));
        nvgFill(vg);
    }

    void way(NVGcontext* vg, float cx, float ground, aurore::Theme theme)
    {
        const float r = aurore::dp(RADIUS), part = this->to < 0 ? -1 : std::clamp(this->now(), 0.0f, 1.0f);
        const NVGcolor steel = light_theme() ? nvgRGB(255, 255, 255) : theme["cadran/text"];
        const NVGcolor ink   = theme[cadran::mosaic::ink_of(this->hour == Hour::EVENING ? Tone::WARN : Tone::ACCENT)];
        const auto stroke = [&](float first, float last, NVGcolor color, float shown) {
            if (last <= first) return;
            color.a = shown;
            nvgBeginPath(vg);
            nvgArc(vg, cx, ground, r, NVG_PI * (1 + first), NVG_PI * (1 + last), NVG_CW);
            nvgStrokeColor(vg, this->a(color));
            nvgStrokeWidth(vg, aurore::dp(LINE));
            nvgStroke(vg);
        };
        nvgSave(vg);
        nvgLineCap(vg, NVG_BUTT);
        stroke(std::max(0.0f, part), 1, steel, light_theme() ? 0.75f : 0.24f);
        if (part > 0) stroke(0, part, ink, 1);
        // Both feet in the water, under the strip of land
        const float shore = ground + aurore::dp(6), deep = aurore::dp(40);
        for (const float side : { -1.0f, 1.0f }) {
            NVGcolor foot = side < 0 ? (part > 0 ? ink : steel) : (part >= 1 ? ink : steel), gone = foot;
            foot.a = side < 0 && part > 0 ? 0.32f : 0.12f;
            gone.a = 0;
            nvgBeginPath(vg);
            nvgRect(vg, cx + side * r - aurore::dp(LINE) / 2, shore, aurore::dp(LINE), deep);
            nvgFillPaint(vg, this->a(nvgLinearGradient(vg, 0, shore, 0, shore + deep, foot, gone)));
            nvgFill(vg);
        }
        nvgRestore(vg);
        if (part < 0 || this->hour == Hour::NIGHT) return;

        const float turned = NVG_PI * (1 + part), lx = cx + r * std::cos(turned), ly = ground + r * std::sin(turned), halo = aurore::dp(HALO);
        NVGcolor glow = nvgRGB(255, 190, 110), gone = glow;
        glow.a = light_theme() ? 0.45f : 0.55f;
        gone.a = 0;
        nvgBeginPath(vg);
        nvgCircle(vg, lx, ly, halo);
        nvgFillPaint(vg, this->a(nvgRadialGradient(vg, lx, ly, 0, halo, glow, gone)));
        nvgFill(vg);
        nvgBeginPath(vg);
        nvgCircle(vg, lx, ly, aurore::dp(LIGHT));
        nvgFillColor(vg, this->a(steel));
        nvgFill(vg);
    }

    float        from = 0, to = -1;
    aurore::Time since = 0, fades = 0;
    Hour         hour = Hour::DAY;
};

ChildShore::ChildShore()
{
    // The screen itself has the focus: a child has nothing to choose
    this->setFocusable(true);
    this->setHideHighlight(true);
    scene::Canvas& canvas = this->canvas();
    this->sky = new Sky();
    canvas.addView(this->sky);

    this->house = new scene::House(HOUSE);
    this->house->setPositionTop(Landscape::down(scene::SHORE) - aurore::dp(scene::BAR) - this->house->tall());
    this->house->setPositionLeft(aurore::dp(MIDDLE - (HOUSE_AXIS + 40) * HOUSE));
    canvas.addView(this->house);

    auto* words = new aurore::Box(aurore::Axis::COLUMN);
    words->setAlignItems(aurore::AlignItems::CENTER);
    this->title = scene::words("", 25, "cadran/text", true);
    this->figure = new CadranDigits();
    this->figure->setFontSize(aurore::dp(FIGURE));
    this->figure->setSmallUnits(false);
    this->figure->setFitWidth(aurore::dp(WORDS_WIDE));
    this->figure->setThemeColor("textColor", "cadran/text");
    this->under = scene::words("", 22);
    words->addView(this->title);
    words->addView(this->figure);
    words->addView(this->under);
    this->under->setMarginTop(aurore::dp(-8));
    canvas.put(words, WORDS_TOP);

    this->chips = canvas.row(CHIPS_TOP);
    this->chips->setJustifyContent(aurore::JustifyContent::CENTER);
    this->end = this->make_chip("timer");
    this->bed = this->make_chip("moon");
    this->then = scene::words("", 19);
    auto* foot = canvas.row(THEN_TOP);
    foot->setJustifyContent(aurore::JustifyContent::CENTER);
    foot->addView(this->then);
    for (aurore::Label* label : { this->title, this->under, this->then, this->end.text, this->bed.text }) label->setFontScaled(false);
    for (aurore::Label* label : { this->title, this->under }) {
        label->setMaxHeight(aurore::View::AUTO);
        label->setMaxWidth(aurore::dp(WORDS_WIDE));
    }
    this->figure->setMaxHeight(aurore::View::AUTO);
}

ChildShore::Chip ChildShore::make_chip(const char* icon)
{
    Chip chip;
    chip.box = cadran::mosaic::shortcut(icon, " ", "", 46);
    chip.box->setFocusable(false);
    chip.icon = dynamic_cast<CadranIcon*>(chip.box->getChildren().front());
    chip.text = dynamic_cast<aurore::Label*>(chip.box->getChildren().back());
    this->chips->addView(chip.box);
    return chip;
}

void ChildShore::set_chip(const Chip& chip, const std::string& text, bool near)
{
    ui::set_visible(chip.box, !text.empty());
    if (text.empty()) return;
    ui::set_text(chip.text, text);
    const char* ink = near ? "cadran/amber" : "cadran/text";
    chip.text->setThemeColor("textColor", ink);
    chip.icon->setThemeColor("color", ink);
}

void ChildShore::show(const child_words::Says& says, const PtState& pt, const std::string& request)
{
    using Ring = pt_logic::RingState;
    using Stop = pt_logic::NextStop;
    const PtBedtime& today = pt.bed[ui::today_weekday()];
    const bool night = says.next.kind == Stop::BEDTIME_NOW;
    const bool over  = says.ring.kind == Ring::TIME_UP || (says.ring.kind == Ring::NO_PLAY && !says.ring.unlocked);
    const bool soon  = !over && !night && (says.ending || says.to_bed) && says.next.in <= SOON;
    std::string head = "playguard/cadran/child/left"_i18n, large = says.left, below = says.caption;
    if (night) {
        head  = "playguard/cadran/child/bed_now"_i18n;
        large = "playguard/cadran/child/good_night"_i18n;
        below.clear();
    } else if (over) {
        head  = says.ring.kind == Ring::TIME_UP ? "playguard/cadran/child/over"_i18n : "playguard/cadran/today/head_no_play"_i18n;
        large = "playguard/cadran/child/tomorrow"_i18n;
        below.clear();
    } else if (soon) head = "playguard/cadran/child/soon"_i18n;
    else if (says.ring.kind == Ring::FREE && !says.to_bed) {
        head  = says.caption;
        large = "playguard/cadran/child/enjoy"_i18n;
        below.clear();
    } else if (says.ring.kind == Ring::UNKNOWN || says.ring.kind == Ring::NO_PLAY) head.clear();
    ui::set_text(this->title, head);
    ui::set_visible(this->title, !head.empty());
    this->figure->setText(large);
    ui::set_text(this->under, below);
    ui::set_visible(this->under, !below.empty());

    // The light where the time is; nothing counted: it waits on its shore
    const bool lit = says.ring.kind == Ring::COUNTING || says.ring.kind == Ring::IDLE || says.ring.kind == Ring::ON_HOLD;
    this->sky->set(over || night ? -1 : lit ? std::max(0.0f, says.ring.fraction) : 0,
                   over || night ? Sky::Hour::NIGHT : soon ? Sky::Hour::EVENING : Sky::Hour::DAY);
    this->house->set_lit(night ? 0.0f : 1.0f);

    this->set_chip(this->end, says.ending && !over ? aurore::getStr("playguard/cadran/child/end", date::hh_mm(says.next.at)) : "", soon);
    const std::string again = night ? date::hh_mm(says.next.at) : over && today.on ? date::hh_mm(today.end_hour, today.end_minute) : "";
    this->set_chip(this->bed, !again.empty()                 ? aurore::getStr("playguard/cadran/child/again", again)
                              : !says.bed.empty() && !over   ? "playguard/cadran/child/bed"_i18n + " " + says.bed : "",
                   says.bed_soon && again.empty());
    const bool stops = !over && !night && (says.ending || says.ring.kind == Ring::IDLE);
    // The child's request, when there is one, takes the line's place.
    ui::set_text(this->then, !request.empty() ? request : !stops ? "" : pt.valid && pt.alarm_only ? "playguard/cadran/child/warns"_i18n : "playguard/cadran/child/stops"_i18n);
}

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "view/theme_dial.hpp"

namespace
{
constexpr float PI = 3.14159265f;
// Where Aurore's dial has its centre, on a 1280 x 720 screen.
constexpr float CX = 1196.0f, CY = 340.0f;
}   // namespace

void ThemeDial::draw(NVGcontext* vg, float x, float y, float width, float height,
                     aurore::Style style, aurore::FrameContext* ctx)
{
    const float cx = x + CX, cy = y + CY;

    // The glow, behind the rest.
    const NVGcolor glow_ink = ctx->theme["playguard/loading/glow"];
    NVGpaint glow = nvgRadialGradient(vg, cx, cy, 0.0f, 290.0f, glow_ink, nvgTransRGBA(glow_ink, 0));
    nvgBeginPath(vg);
    nvgCircle(vg, cx, cy, 290.0f);
    nvgFillPaint(vg, glow);
    nvgFill(vg);

    // Aurore's rings, minutes and track, its teal left out. It draws its lines
    // twice as strong as their alpha says: right for a dark ink (over a light
    // background), halved for a light one.
    NVGcolor line = ctx->theme["playguard/loading/line"];
    if (0.2126f * line.r + 0.7152f * line.g + 0.0722f * line.b >= 0.5f) line.a /= 2.0f;
    aurore::ThemeValues colors({ { "cadran/dial/line", line },
                                 { "cadran/dial/track", ctx->theme["playguard/loading/track"] },
                                 { "cadran/brand/fill", nvgRGBA(0, 0, 0, 0) } });
    aurore::FrameContext own = *ctx;
    own.theme = aurore::Theme(&colors);
    LoadingDial::draw(vg, x, y, width, height, style, &own);

    // The day's arc, over its track: three quarters of it, from the top.
    nvgBeginPath(vg);
    nvgArc(vg, cx, cy, 182.0f, -PI / 2.0f, -PI / 2.0f + 1.5f * PI, NVG_CW);
    nvgStrokeWidth(vg, 18.0f);
    nvgStrokeColor(vg, ctx->theme["playguard/loading/arc"]);
    nvgLineCap(vg, NVG_ROUND);
    nvgStroke(vg);
    nvgLineCap(vg, NVG_BUTT);
}

aurore::View* ThemeDial::create()
{
    return new ThemeDial();
}

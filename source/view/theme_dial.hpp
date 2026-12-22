// ThemeDial — Aurore's dial of the loading screen (LoadingDial), drawn with
// PlayGuard's own theme keys: `playguard/loading/glow`, `playguard/loading/arc`,
// `playguard/loading/track` and `playguard/loading/line` (ui/palette.hpp,
// docs/themes.md). Aurore's has one teal for the glow and the arc, which it
// shares with the loading bar: a theme sets them apart here, so this view
// draws those two itself.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>

#include <aurore/cadran/view/loading_dial.hpp>

class ThemeDial : public LoadingDial
{
  public:
    void draw(NVGcontext* vg, float x, float y, float width, float height,
              aurore::Style style, aurore::FrameContext* ctx) override;

    static aurore::View* create();
};

// ChildShore — the child screen under the "horizon" appearance: a light goes
// over the house from one shore to the other as the time is played, and says how
// much is left under its way. In the last minutes the sky warms; once it is
// over the moon is up, and at bedtime the house has put its lights out. At the
// same size whatever the text size, as the ring it stands for
// (activity/cadran_child_activity).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>

#include "action/child_words.hpp"
#include "view/horizon_scene.hpp"

class ChildShore : public horizon_scene::Screen
{
  public:
    ChildShore();

    // `request`: what is said of the child's request for more time; "" with none.
    void show(const child_words::Says& says, const PtState& pt, const std::string& request);

    aurore::View* getDefaultFocus() override { return this; }

  private:
    class Sky;

    struct Chip
    {
        aurore::Box*   box  = nullptr;
        CadranIcon*    icon = nullptr;
        aurore::Label* text = nullptr;
    };
    Chip make_chip(const char* icon);
    void set_chip(const Chip& chip, const std::string& text, bool near);

    Sky*                  sky    = nullptr;
    horizon_scene::House* house  = nullptr;
    aurore::Label*        title  = nullptr;
    CadranDigits*         figure = nullptr;
    aurore::Label*        under  = nullptr;
    aurore::Box*          chips  = nullptr;
    Chip                  end, bed;
    aurore::Label*        then   = nullptr;
};

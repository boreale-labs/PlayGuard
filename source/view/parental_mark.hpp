// ParentalMark — the state of the parental controls, as an icon at the left
// of the notification bell in the main screen's header: a shield while they
// are on, an open padlock while unlocked temporarily, a warning while off,
// a pause while PlayGuard pauses them itself. Told apart by shape as much as
// by colour. Not focusable, as the bell: a tap goes where that is undone or
// set.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/view/cadran_icon.hpp>

class ParentalMark : public aurore::Box
{
  public:
    ParentalMark();
    ~ParentalMark() override;

    // Puts the icon beside the bell. Called once at start-up, after
    // NoticeBell::install().
    static void install();

    // Touched although it is not focusable.
    aurore::View* hitTest(aurore::Point point) override;

  private:
    CadranIcon*               icon = nullptr;
    aurore::VoidEvent::Subscription changed;

    void update();
};

// MessagePlace — where a server's message shows on a main screen that leaves no
// room for both it and its header (activity/home_tiles, activity/home_shore):
// in place of the header, which comes back once the message is dealt with.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <memory>

#include <aurore.hpp>

class MessagePlace : public aurore::Box
{
  public:
    // `home` holds the header, the one with the view "cadran_mark" in it. `sides`: the
    // screen's margins. `height`: the header's, when what is under it must not move.
    MessagePlace(aurore::Box& home, float sides, float height = 0);

    // The slot fills and empties by itself
    void onLayout() override;

  private:
    aurore::Box*          slot;
    aurore::View*         header = nullptr;
    float                 height;
    const aurore::View*   tightened = nullptr;   // compared, never read
    std::shared_ptr<bool> alive  = std::make_shared<bool>(true);
};

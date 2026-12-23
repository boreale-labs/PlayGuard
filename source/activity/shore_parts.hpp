// shore_parts — what the places of the "horizon" main screen share
// (activity/home_shore, activity/shore_week, activity/shore_rules): the parental
// controls' state at the right, a row of buttons that fits in any language,
// a game's cover, a pane of glass and a tile over the landscape. Heights are
// those of a screen of 720 (view/horizon_scene).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include <aurore.hpp>
#include <aurore/cadran/ui/mosaic.hpp>
#include <aurore/cadran/view/cadran_icon.hpp>

#include "action/overview.hpp"
#include "view/mosaic_home.hpp"

namespace shore_parts
{

constexpr float STATE_TOP = 84;     // where the state is
constexpr float PILL      = 40;     // a small pill's height
constexpr float OFF       = 0.45f;  // an action read-only mode refuses

// A game's icon, `size` px; nullptr for a game without one, or not read yet.
aurore::Image* cover(uint64_t app_id, float size, float radius);

// Actions side by side. Where a language or the larger text needs more than the
// width, some of their parts go.
class Actions : public aurore::Box
{
  public:
    Actions();

    // `view` at the end, never narrower than it needs.
    void add(aurore::View* view);
    // Empty again.
    void reset();
    // Left out in this order, the first first.
    void may_go(std::vector<aurore::View*> views);

    void onLayout() override;

  private:
    bool over();

    std::vector<std::vector<aurore::View*>> optional;
    bool                                    asked = false;
    std::shared_ptr<bool>                   alive = std::make_shared<bool>(true);
};

// The parental controls' state: said quietly in order, a way in when it is not.
class StateRow : public aurore::Box
{
  public:
    // `beside_words`: next to a headline as long as a sentence, so said shortly.
    explicit StateRow(std::shared_ptr<const overview::Reading> now, bool beside_words = false);

    // The focus goes to `after` when what had it is gone.
    void show(aurore::View* after);

  private:
    void open();

    std::shared_ptr<const overview::Reading> now;
    bool                                     brief;
    mosaic_home::Status                      said;
    bool                                     pressable = false;
};

// The theme's surface, the landscape seen through it, with a thin edge.
class Glass : public aurore::Box
{
  public:
    explicit Glass(aurore::Axis axis, float radius);
    void draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style style,
              aurore::FrameContext* ctx) override;

  private:
    float radius;
};

// A pane with an icon, what is set and what that means under it. Focusable.
class Tile : public Glass
{
  public:
    Tile(const std::string& id, const std::string& icon, std::function<void()> open);
    void set(const std::string& title, const std::string& note);

  private:
    aurore::Label* title = nullptr;
    aurore::Label* note  = nullptr;
};

}   // namespace shore_parts

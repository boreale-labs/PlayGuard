// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/shore_parts.hpp"

#include <utility>

#include <aurore/cadran/ui/cadran_kit.hpp>

#include "action/game_icons.hpp"
#include "activity/home_tiles.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "view/horizon_scene.hpp"
#include "view/title_state.hpp"

namespace mosaic = cadran::mosaic;
using mosaic::Tone;

namespace shore_parts
{

namespace
{
constexpr float GAP = 14;   // between two actions
constexpr float BRIEF_ROOM    = 290;     // of the state, beside a headline
constexpr float TILE_SMALLEST = 14.5f;   // of a tile's words, to its room
}   // namespace

aurore::Image* cover(uint64_t app_id, float size, float radius)
{
    bool owned = false;
    const int texture = game_icons::texture(app_id, owned);
    if (!texture) return nullptr;
    auto* image = new aurore::Image();
    image->setWidth(aurore::dp(size));
    image->setHeight(aurore::dp(size));
    image->setCornerRadius(aurore::dp(radius));
    image->setScalingType(aurore::ImageScalingType::FIT);
    image->innerSetImage(texture);
    image->setFreeTexture(owned);
    return image;
}

// ---- Actions

Actions::Actions() : aurore::Box(aurore::Axis::ROW)
{
    this->setAlignItems(aurore::AlignItems::CENTER);
    this->setGap(aurore::dp(GAP));
}

void Actions::add(aurore::View* view)
{
    view->setShrink(0);
    this->addView(view);
}

void Actions::reset()
{
    this->clearViews();
    this->optional.clear();
    this->asked = false;
    this->alive = std::make_shared<bool>(true);
}

void Actions::may_go(std::vector<aurore::View*> views)
{
    if (!views.empty()) this->optional.push_back(std::move(views));
}

void Actions::onLayout()
{
    aurore::Box::onLayout();
    if (this->optional.empty() || this->asked || !this->over()) return;
    this->asked = true;
    // Once its texts are measured: the first pass may be too wide
    aurore::sync([this, guard = std::weak_ptr<bool>(this->alive)]() {
        if (guard.expired()) return;
        this->asked = false;
        if (this->optional.empty() || !this->over()) return;
        klog::debug("home", "today: the actions are too wide, one part left out of {}", this->optional.size());
        for (aurore::View* view : this->optional.front()) view->setVisibility(aurore::Visibility::GONE);
        this->optional.erase(this->optional.begin());
    });
}

bool Actions::over()
{
    float wide = -aurore::dp(GAP);
    for (aurore::View* view : this->getChildren())
        if (view->getVisibility() == aurore::Visibility::VISIBLE) wide += view->getWidth() + view->getMarginRight() + aurore::dp(GAP);
    return this->getWidth() > 0 && wide > this->getWidth() + 1;
}

// ---- StateRow

StateRow::StateRow(std::shared_ptr<const overview::Reading> what, bool beside_words)
    : aurore::Box(aurore::Axis::ROW), now(std::move(what)), brief(beside_words)
{
    this->setJustifyContent(aurore::JustifyContent::FLEX_END);
    this->setAlignItems(aurore::AlignItems::CENTER);
    this->setHeight(aurore::dp(PILL));   // the same line of text either way
}

void StateRow::show(aurore::View* after)
{
    mosaic_home::Status state = home_tiles::status(*this->now);
    if (this->brief && this->now->unlocked && !ui::known_paused()) state.text = aurore::getStr("playguard/cadran/pill/unlocked");
    const bool opens = ui::known_paused() || state.tone != Tone::ACCENT;
    if (state == this->said && opens == this->pressable && !this->getChildren().empty()) return;
    klog::debug("home", "parental controls now '{}'", state.text);
    this->said      = state;
    this->pressable = opens;
    const bool had_focus = this->isChildFocused();
    this->clearViews();
    if (!state.text.empty()) {
        auto* words = new mosaic::State(opens ? 18 : 20);   // the pill, clear of the largest figure
        words->set(state.text, state.tone);
        if (opens) {
            aurore::Box* pill = mosaic::shortcut("", "", "", PILL);
            pill->clearViews();
            pill->setId("home/state");
            if (this->brief) pill->setMaxWidth(aurore::dp(BRIEF_ROOM));
            pill->addView(words);
            pill->registerClickAction([this](aurore::View*) {
                this->open();
                return true;
            });
            this->addView(pill);
        } else this->addView(words);
    }
    if (had_focus && after && after->getDefaultFocus()) aurore::Application::giveFocus(after);
}

void StateRow::open()
{
    klog::info("home", "the parental controls' state pressed ('{}')", this->said.text);
    if (ui::known_paused()) TitleState::open(TitleState::Kind::PAUSED);
    else if (this->now->unlocked) TitleState::open(TitleState::Kind::UNLOCKED);
    else if (app::read_only()) TitleState::open(TitleState::Kind::READ_ONLY);
    else ui::open_tab(ui::tab::protection);
}

// ---- Glass, Tile

Glass::Glass(aurore::Axis along, float round) : aurore::Box(along), radius(round)
{
    this->setHighlightCornerRadius(aurore::dp(round));
}

void Glass::draw(NVGcontext* vg, float x, float y, float width, float height, aurore::Style style, aurore::FrameContext* ctx)
{
    const bool  light = aurore::Application::getThemeVariant() == aurore::ThemeVariant::LIGHT;
    const float round = aurore::dp(this->radius);
    NVGcolor glass = ctx->theme[light ? "cadran/surf" : "aurore/background"], edge = ctx->theme["cadran/text"];
    glass.a = light ? 0.80f : 0.72f;
    edge.a  = 0.14f;
    nvgBeginPath(vg);
    nvgRoundedRect(vg, x, y, width, height, round);
    nvgFillColor(vg, this->a(glass));
    nvgFill(vg);
    nvgBeginPath(vg);
    nvgRoundedRect(vg, x + 0.5f, y + 0.5f, width - 1, height - 1, round - 0.5f);
    nvgStrokeColor(vg, this->a(edge));
    nvgStrokeWidth(vg, 1);
    nvgStroke(vg);
    aurore::Box::draw(vg, x, y, width, height, style, ctx);
}

Tile::Tile(const std::string& name, const std::string& icon, std::function<void()> open) : Glass(aurore::Axis::ROW, 18)
{
    this->setId("home/" + name);
    this->setFocusable(true);
    this->setHideHighlightBackground(true);
    this->setAlignItems(aurore::AlignItems::CENTER);
    this->setGrow(1);
    this->setWidth(0);
    this->setPadding(0, aurore::dp(14), 0, aurore::dp(16));
    CadranIcon* mark = cadran::kit::icon(icon.c_str(), 20, "cadran/teal");
    mark->setShrink(0);
    mark->setMarginRight(aurore::dp(14));
    this->addView(mark);
    auto* words = new aurore::Box(aurore::Axis::COLUMN);
    words->setGrow(1);
    words->setWidth(0);
    this->title = horizon_scene::words("", 19, "cadran/text", true);
    this->note  = horizon_scene::words("", 17);
    for (aurore::Label* label : { this->title, this->note }) {
        label->setMaxHeight(aurore::View::AUTO);
        label->setShrinkToFitMin(TILE_SMALLEST);
        words->addView(label);
    }
    this->addView(words);
    this->registerClickAction([name, open = std::move(open)](aurore::View*) {
        klog::info("home", "tile '{}' pressed", name);
        open();
        return true;
    });
    this->addGestureRecognizer(new aurore::TapGestureRecognizer(this));
}

void Tile::set(const std::string& what, const std::string& means)
{
    ui::set_text(this->title, what);
    ui::set_text(this->note, means);
    ui::set_visible(this->note, !means.empty());
}

}   // namespace shore_parts

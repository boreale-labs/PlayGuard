// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/message_place.hpp"

#include "action/message_flow.hpp"

namespace
{
constexpr float EDGE = 8;                // over the message
constexpr float TALL = 92, TIGHT = 9;    // one with a picture, and its paddings then
}   // namespace

MessagePlace::MessagePlace(aurore::Box& home, float sides, float bar) : aurore::Box(aurore::Axis::COLUMN), slot(message_flow::slot()), height(bar)
{
    this->header = home.getView("cadran_mark");
    while (this->header && this->header->getParent() != &home) this->header = this->header->getParent();
    this->setAlignItems(aurore::AlignItems::STRETCH);
    this->setShrink(0);
    this->slot->setMargins(aurore::dp(EDGE), aurore::dp(sides), 0, aurore::dp(sides));
    this->addView(this->slot);
}

void MessagePlace::onLayout()
{
    aurore::Box::onLayout();
    if (!this->header) return;
    const auto wanted = this->slot->getVisibility() == aurore::Visibility::VISIBLE ? aurore::Visibility::GONE : aurore::Visibility::VISIBLE;
    const float most  = this->height > 0 ? this->height - 2 * EDGE : TALL;
    const bool  tall  = wanted == aurore::Visibility::GONE && this->slot->getHeight() > aurore::dp(most);
    if (this->header->getVisibility() == wanted && !tall) return;
    aurore::sync([this, guard = std::weak_ptr<bool>(this->alive), wanted, tall]() {
        if (guard.expired()) return;
        this->header->setVisibility(wanted);
        if (this->height > 0) this->setHeight(wanted == aurore::Visibility::GONE ? aurore::dp(this->height) : aurore::View::AUTO);
        // One with a picture keeps what is under it in its place
        if (!tall || this->slot->getChildren().empty()) return;
        auto* card = dynamic_cast<aurore::Box*>(this->slot->getChildren().front());
        if (!card || card == this->tightened) return;
        this->tightened = card;
        card->setPaddingTop(aurore::dp(TIGHT));
        card->setPaddingBottom(aurore::dp(TIGHT));
    });
}

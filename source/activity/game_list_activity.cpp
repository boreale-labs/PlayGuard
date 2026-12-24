// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/game_list_activity.hpp"

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>

#include "util/klog.hpp"

void GameListActivity::onContentAvailable()
{
    klog::debug("game", "figures: {} line(s)", this->lines.size());
    if (auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView())) frame->setTitle(this->title + " · " + this->name);
    if (!this->lines.empty()) {
        // Each line takes the focus: the arrows scroll the list.
        auto* card = new cadran::Card();
        for (const auto& [what, how_long] : this->lines) {
            auto* cell = new aurore::DetailCell();
            cell->setText(what);
            cell->setDetailText(how_long);
            card->addView(cell);
            cadran::List::row(cell);
        }
        root->addView(card);
    }
    if (this->note.empty()) return;
    aurore::Label* why = cadran::kit::label(this->note, 20, "cadran/text3");
    why->setSingleLine(false);
    why->setMarginTop(10);
    root->addView(why);
}

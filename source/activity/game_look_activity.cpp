// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/game_look_activity.hpp"

#include <string>

#include "action/game_cover.hpp"
#include "action/game_icons.hpp"
#include "action/game_rename.hpp"
#include "action/play_data.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

void GameLookActivity::onContentAvailable()
{
    klog::debug("game", "GameLookActivity: opened");
    for (aurore::Label* note : { rename_note.getView(), picture_note.getView() }) note->setSingleLine(false);
    const auto named = ui::guarded(this->alive, [this]() { this->show_name(); });
    const auto drawn = ui::guarded(this->alive, [this]() { this->show_picture(); });
    rename->setDetailText(ui::opens());
    rename->registerClickAction([this, named](aurore::View*) {
        klog::debug("game", "tap: rename");
        game_rename::ask(this->game, named);
        return true;
    });
    picture->setDetailText(ui::opens());
    picture->registerClickAction([this, drawn](aurore::View*) {
        klog::debug("game", "tap: change the picture");
        game_cover::ask(this->game, drawn);
        return true;
    });
    // Next frame for both: the line whose action runs now goes away.
    restore->registerClickAction([this, named](aurore::View*) {
        klog::debug("game", "tap: original name");
        aurore::sync(ui::guarded(this->alive, [this, named]() {
            aurore::Application::giveFocus(rename.getView());
            game_rename::restore(this->game, named);
        }));
        return true;
    });
    picture_restore->registerClickAction([this, drawn](aurore::View*) {
        klog::debug("game", "tap: original picture");
        aurore::sync(ui::guarded(this->alive, [this, drawn]() {
            aurore::Application::giveFocus(picture.getView());
            game_cover::restore(this->game, drawn);
        }));
        return true;
    });
    this->dressed = std::make_unique<cadran::List>(this->getContentView(), true);
    this->dressed->apply({ { "gl_rename", "pencil" }, { "gl_restore", "restore" }, { "gl_picture", "eye" }, { "gl_picture_restore", "restore" } });
    this->show_name();
    this->show_picture();
}

// Its name, and the lines that change it: a title of the console's own keeps
// its own.
void GameLookActivity::show_name()
{
    const std::string shown = play_data::game_name(this->game), own = game_rename::original(this->game);
    const bool renamed = shown != own && !game_rename::chosen(this->game.app_id, play_data::known_name(this->game)).empty();
    klog::debug("game", "name shown: {}", renamed ? "the one chosen" : "its own");
    name->setText(shown);
    restore->setDetailText(own);
    ui::set_visible_all({ { rename.getView(), game_rename::can_rename(this->game.app_id) },
                          { restore.getView(), renamed }, { rename_note.getView(), renamed } });
    this->dressed->sync();
}

void GameLookActivity::show_picture()
{
    const u64 id = this->game.app_id;
    const auto bytes = game_icons::bytes(id);
    const bool offered = game_cover::can_choose(id), chosen = !game_cover::source(id).empty();
    klog::debug("game", "picture shown: {} ({} bytes)", chosen ? "the one chosen" : "its own", bytes ? bytes->size() : 0);
    const bool any = bytes && !bytes->empty();
    if (any) icon->setImageFromMem(bytes->data(), (int)bytes->size());
    ui::set_visible_all({ { icon.getView(), any }, { picture.getView(), offered },
                          { picture_restore.getView(), offered && chosen }, { picture_note.getView(), offered && chosen } });
    this->dressed->sync();
}

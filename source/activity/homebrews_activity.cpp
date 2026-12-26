// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/homebrews_activity.hpp"

#include <algorithm>
#include <string>

#include "action/game_icons.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

void HomebrewsActivity::onContentAvailable()
{
    klog::debug("homebrew", "HomebrewsActivity: opened");
    for (aurore::Label* l : { intro.getView(), empty.getView(), note.getView() }) l->setSingleLine(false);
    this->listener = play_data::listen([this]() { this->fill(); });
    // The ones no account has a figure for: a few requests each, off the UI
    // thread. One given already is always listed.
    auto items = std::make_shared<std::vector<homebrews::Item>>(homebrews::list());
    std::vector<std::vector<uint64_t>> titles;
    for (const homebrews::Item& i : *items) titles.push_back(homebrews::groups().members(i.stat.app_id));
    std::weak_ptr<bool> weak = this->alive;
    ui::in_background("homebrew accounts", [this, weak, items, titles]() {
        std::vector<bool> theirs(items->size(), false);
        for (size_t i = 0; i < items->size() && !ui::quitting(); i++) {
            if (!(*items)[i].account.empty()) continue;
            for (const uint64_t id : titles[i]) {
                if (ui::quitting()) return;
                AccountPlay read[PLAYSTATS_MAX_ACCOUNTS];
                Result rc = 0;
                if (playstats_by_account(id, read, PLAYSTATS_MAX_ACCOUNTS, &rc) > 0) theirs[i] = true;
            }
        }
        if (ui::quitting()) return;
        aurore::sync(ui::guarded(weak, [this, items, theirs]() {
            std::vector<homebrews::Item> left;
            for (size_t i = 0; i < items->size(); i++)
                if (!theirs[i]) left.push_back((*items)[i]);
            klog::debug("homebrew", "{} homebrew(s), {} ask for their account themselves", items->size(), items->size() - left.size());
            this->build(left);
        }));
    });
}

void HomebrewsActivity::build(const std::vector<homebrews::Item>& items)
{
    ui::set_visible(progress.getView(), false);
    ui::set_visible(empty.getView(), items.empty());
    ui::set_visible(note.getView(), !items.empty());
    std::vector<u64> ids;
    for (const homebrews::Item& i : items) {
        Line line;
        line.id      = i.stat.app_id;
        line.total_s = i.stat.total_s;
        line.cell    = new GameCell(game_icons::wanted());
        const std::string name = play_data::game_name(i.stat);
        line.cell->setText(name);
        line.cell->setOpens(true);
        line.cell->set_icon_game(line.id);
        line.cell->registerClickAction([id = line.id, name](aurore::View*) {
            klog::debug("homebrew", "tap: a homebrew");
            homebrews::choose(id, name);
            return true;
        });
        list->addView(line.cell);
        ids.push_back(line.id);
        this->lines.push_back(line);
    }
    this->fill();
    if (!this->lines.empty() && ui::on_top(this)) aurore::Application::giveFocus(this->lines[0].cell);
    this->show_icons();
    if (!ids.empty() && game_icons::wanted()) game_icons::load(ids, ui::guarded(this->alive, [this]() { this->show_icons(); }));
}

void HomebrewsActivity::fill()
{
    for (const Line& l : this->lines)
        l.cell->setDetailText(ui::fmt_duration(l.total_s) + " · " + homebrews::account_name(homebrews::owner(l.id)));
}

HomebrewsActivity::~HomebrewsActivity()
{
    play_data::unlisten(this->listener);
}

void HomebrewsActivity::show_icons()
{
    for (const Line& l : this->lines) {
        bool owned = false;
        if (const int texture = game_icons::texture(l.id, owned)) l.cell->set_icon_texture(texture, owned);
    }
}

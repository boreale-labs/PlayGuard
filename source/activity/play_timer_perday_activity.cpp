// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "ui/keys.hpp"
#include "activity/play_timer_perday_activity.hpp"
#include "activity/linked_consoles_activity.hpp"

#include <algorithm>
#include <utility>

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/pt_flow.hpp"
#include "activity/profiles_activity.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"
#include "util/profiles.hpp"
#include "view/cadran_week.hpp"

using namespace aurore::literals;

PlayTimerPerDayActivity::PlayTimerPerDayActivity(std::string title, const Days& days,
                                                 std::function<bool(const Days&)> on_save)
    : profile_mode(true), profile_title(std::move(title)), on_profile_save(std::move(on_save))
{
    // The profile stands in for the console's state: "unsaved" compares with it.
    this->week.start(days.data());
}

// The cells' actions: the quick fills, the profiles, discard, save.
void PlayTimerPerDayActivity::bind_cells()
{
    const auto on = [](aurore::DetailCell* cell, std::function<void()> press) {
        cell->registerClickAction([cell, press = std::move(press)](aurore::View*) {
            klog::debug("play_timer_perday", "tap: {}", cell->getId());
            press();
            return true;
        });
    };
    on(pt_every_day, [this]() { this->fill_days({ ui::today_weekday(), 0, 1, 2, 3, 4, 5, 6 }, "playguard/play_timer/quick_title"_i18n); });
    on(pt_weekdays, [this]() { this->fill_days({ 1, 2, 3, 4, 5 }, "playguard/play_timer/perday/weekdays"_i18n); });
    on(pt_weekend, [this]() { this->fill_days({ 0, 6 }, "playguard/play_timer/perday/weekend"_i18n); });
    on(pt_profiles, [this]() { this->open_profiles(); });
    on(pt_revert, [this]() { this->week.discard(ui::guarded(this->alive, [this]() { this->rerender(); })); });
    on(pt_save, [this]() { this->save(); });
}

// The screen's buttons: + saves, X reads the console again, B asks before
// dropping edits.
void PlayTimerPerDayActivity::bind_buttons()
{
    // + saves from anywhere on the screen, while there is something to save
    // (show_save). Not Y: Y deleted a profile elsewhere, and a button must not
    // mean both.

    if (!this->profile_mode) this->getContentView()->registerAction("playguard/hints/refresh"_i18n, keys::REFRESH, [this](aurore::View*) {
        this->reload();
        this->rerender();
        return true;
    });

    this->getContentView()->registerAction("hints/back"_i18n, aurore::BUTTON_B, [this](aurore::View*) {
        if (!this->profile_mode) {
            this->week.ask_before_leaving(ui::guarded(this->alive, [this]() { ui::pop_screen(this); }));
            return true;
        }
        if (!this->week.changes()) {
            aurore::Application::popActivity();
            return true;
        }
        ui::confirm("playguard/play_timer/perday/discard_body"_i18n, "playguard/play_timer/perday/discard_confirm"_i18n,
                    [this]() { ui::pop_screen(this); }, nullptr, true);
        return true;
    });
}

void PlayTimerPerDayActivity::onContentAvailable()
{
    linked_screens::shared_line(*this, !this->profile_mode);
    klog::debug("play_timer_perday", "PlayTimerPerDayActivity: opened");
    unavailable->setSingleLine(false);
    this->bind_cells();
    this->bind_buttons();
    this->build_week();

    if (this->profile_mode) {
        // The console's state is not what this screen edits: no header, no other profile.
        ui::set_visible(state_header.getView(), false);
        ui::set_visible(pt_profiles.getView(), false);
        if (auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView())) frame->setTitle(this->profile_title);
    }
    this->reload();
    this->rerender();
}

// Back from the profiles, or from a dialog: the console's week may have changed.
void PlayTimerPerDayActivity::onResume()
{
    aurore::Activity::onResume();
    if (this->profile_mode || !this->cadran_week) return;
    this->reload();
    this->rerender();
}

bool PlayTimerPerDayActivity::may_edit() const
{
    return this->profile_mode || this->week.may_edit();
}

// The week edited in place as on the Play timer (the stick, L, R, Y; X opens
// the day's picker), the quick fills as tiles, the rest in a card; the
// timer's state keeps its warnings only.
void PlayTimerPerDayActivity::build_week()
{
    perf::Timed timed("Play timer week build");   // the diagnostic report's timings
    this->cadran_card = aurore::View::createFromXMLResource("view/cadran_week_card.xml");
    static_cast<aurore::Box*>(this->getContentView()->getView("pt_week_card"))->addView(this->cadran_card);

    auto* w = dynamic_cast<CadranWeekView*>(this->cadran_card->getView("cpt_week"));
    aurore::View* keys_idle = this->cadran_card->getView("cpt_keys_idle");
    aurore::View* keys_edit = this->cadran_card->getView("cpt_keys_edit");
    cadran::kit::wrap(keys_idle);
    this->cadran_week = w;
    w->set_can_edit([this]() { return this->may_edit(); });
    w->set_on_change([this](int day, uint16_t minutes) {
        this->week.set(day, minutes);
        this->rerender();
    });
    w->set_on_pick([this](int day) {
        if (this->may_edit()) this->week.pick(day, ui::guarded(this->alive, [this]() { this->rerender(); }));
    });
    w->set_on_copy([this](int day, bool weekend) {
        this->week.copy(day, weekend);
        this->rerender();
    });
    w->set_on_mode([keys_idle, keys_edit](bool editing) {
        keys_idle->setVisibility(editing ? aurore::Visibility::GONE : aurore::Visibility::VISIBLE);
        keys_edit->setVisibility(editing ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
    });

    this->dressed = std::make_unique<cadran::List>(this->getContentView(), true);
    cadran::List& list = *this->dressed;
    list.tiles({ { "pt_every_day", "refresh" }, { "pt_weekdays", "calendar" }, { "pt_weekend", "moon" } }, false);
    list.apply({ { "pt_profiles", "list" }, { "pt_save", "save" }, { "pt_revert", "restore" } });
}

void PlayTimerPerDayActivity::reload()
{
    if (this->profile_mode) return;   // the profile's days were set at construction
    PtState now;
    pctl_play_timer_query(&now);
    if (!now.valid && this->week.valid()) {
        klog::warn("play_timer_perday", "the console's timer could not be read again: the last reading is kept");
        ui::notify("playguard/play_timer/perday/unavailable"_i18n);
        return;
    }
    this->live = now;
    this->week.read(now);
}

void PlayTimerPerDayActivity::rerender()
{
    const bool valid = this->week.valid();
    if (!this->profile_mode) {
        state_header->show(this->live);
        // The profile these limits are, else how many are saved.
        const std::string current = valid ? profiles::match(this->week.pending()) : "";
        const int         count   = (int)profiles::count();
        pt_profiles->setDetailText(!current.empty() ? current
                                   : count == 1 ? "playguard/play_timer/profiles_count_one"_i18n
                                   : count ? aurore::getStr("playguard/play_timer/profiles_count", count) : "");
    }
    ui::set_visible(unavailable.getView(), !valid);
    ui::set_visible(this->cadran_card, valid);
    if (valid) this->cadran_week->show(this->week.pending(), this->week.saved());
    const int unsaved = this->week.changed();
    this->show_save(unsaved);
    pt_save->setDetailText(this->week.count_text());
    pt_save->detail->setThemeColor("textColor", unsaved ? "cadran/amber" : "cadran/text2");
    aurore::Application::getGlobalHintsUpdateEvent()->fire();
}

// Saving and discarding are there while there is something to save, the focus
// they had going back to the week; a new profile is saved as it is.
void PlayTimerPerDayActivity::show_save(int unsaved)
{
    const bool can_save = unsaved > 0 || this->profile_mode;
    aurore::View* focus = aurore::Application::getCurrentFocus();
    if ((!can_save && focus == pt_save.getView()) || (!unsaved && focus == pt_revert.getView())) aurore::Application::giveFocus(this->cadran_week);
    ui::set_visible_all({ { save_header.getView(), can_save }, { pt_save.getView(), can_save }, { pt_revert.getView(), unsaved > 0 } });
    this->dressed->sync();
    // The footer's + says the count too: it is visible from any row.
    aurore::View* screen = this->getContentView();
    if (can_save && !this->save_action)
        this->save_action = screen->registerAction("", aurore::BUTTON_START, [this](aurore::View*) {
            this->save();
            return true;
        });
    else if (!can_save && this->save_action) screen->unregisterAction(std::exchange(this->save_action, 0));
    if (can_save)
        screen->updateActionHint(aurore::BUTTON_START, unsaved ? aurore::getStr("playguard/play_timer/perday/save_hint", unsaved) : "hints/save"_i18n);
}

// `days` at once; the first one's limit is selected in the list.
void PlayTimerPerDayActivity::fill_days(std::vector<int> days, const std::string& title)
{
    if (!this->may_edit()) return;
    const u16 now = this->week.pending()[days.front()];
    pt_flow::pick_limit(title, now, ui::guarded(this->alive, [this, days = std::move(days)](u16 v) {
        for (int d : days) this->week.set(d, v);
        this->rerender();
    }));
}

// A profile applied there replaces the week: the edits not saved yet are dropped first.
void PlayTimerPerDayActivity::open_profiles()
{
    const auto open = []() {
        klog::debug("play_timer_perday", "profiles screen opened ({} saved)", profiles::count());
        aurore::Application::pushActivity(new ProfilesActivity());
    };
    if (!this->week.changes()) return open();
    this->week.discard(ui::guarded(this->alive, [this, open]() {
        this->rerender();
        open();
    }));
}

void PlayTimerPerDayActivity::save()
{
    klog::info("perday", "save asked ({}, {} day(s) changed)", this->profile_mode ? "profile" : "play timer", this->week.changed());
    if (!this->profile_mode) {
        this->week.save(ui::guarded(this->alive, [this]() {
            this->reload();
            this->rerender();
        }));
        return;
    }
    // Saved as it is, changed or not (a new profile starts unchanged).
    Days snapshot;
    std::copy_n(this->week.pending(), 7, snapshot.begin());
    if (this->on_profile_save && this->on_profile_save(snapshot)) {
        this->week.start(snapshot.data());
        ui::pop_screen(this);
    }
}

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "ui/keys.hpp"
#include "activity/homebrew_menu_activity.hpp"

#include <algorithm>
#include <string>
#include <utility>

#include <aurore/cadran/ui/cadran_kit.hpp>

#include "action/forwarder_flow.hpp"
#include "action/hbmenu_lock.hpp"
#include "action/settings_facts.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "view/setting_help.hpp"

using namespace aurore::literals;
using forwarders_logic::Row;
using forwarders_logic::State;

void HomebrewMenuActivity::onContentAvailable()
{
    klog::debug("forwarders", "HomebrewMenuActivity: opened");
    lock_cell->registerClickAction([this](aurore::View*) {
        klog::debug("forwarders", "tap: lock_cell");
        if (hbmenu_lock::locked()) hbmenu_lock::unlock(this->then_refresh());
        else hbmenu_lock::lock(this->then_refresh());
        return true;
    });
    protect_all->registerClickAction([this](aurore::View*) {
        klog::debug("forwarders", "tap: protect_all");
        if (ui::refuse_read_only()) return true;
        forwarder_flow::protect_all(this->then_refresh());
        return true;
    });
    ui::show_writable(protect_all, !app::read_only());
    // What Atmosphère will read, and how to undo the lock from a computer.
    check_cell->setDetailText(ui::opens());
    check_cell->registerClickAction([this](aurore::View*) {
        klog::debug("forwarders", "tap: check_cell");
        hbmenu_lock::show_check(this->then_refresh());
        return true;
    });
    rescue_cell->setDetailText(ui::opens());
    rescue_cell->registerClickAction([](aurore::View*) {
        klog::debug("forwarders", "tap: rescue_cell");
        hbmenu_lock::show_rescue();
        return true;
    });
    this->dressed = std::make_unique<cadran::List>(this->getContentView(), true);
    this->dressed->apply({ { "hm_lock", "lock" }, { "hm_protect_all", "shield" }, { "hm_check", "list" }, { "hm_rescue", "file" } });
    setting_help::attach(lock_cell.getView(), "playguard/help/homebrew_menu");
    this->getContentView()->registerAction("playguard/forwarders/help"_i18n, aurore::BUTTON_Y, [](aurore::View*) {
        ui::qr_dialog("playguard/forwarders/help_body"_i18n, app::doc_url("features", "forwarders"));
        return true;
    });
    this->refresh();
    aurore::Application::giveFocus(summary.getView());
}

std::function<void(bool)> HomebrewMenuActivity::then_refresh()
{
    std::weak_ptr<bool> weak = this->alive;
    return [this, weak](bool) {
        // Next frame: the dialog that ran this gives the focus back first.
        aurore::sync([this, weak]() {
            if (!weak.expired()) this->refresh();
        });
    };
}

void HomebrewMenuActivity::fixes()
{
    // What the card says is missing or open, each a press away.
    const hbmenu_lock::Summary s = hbmenu_lock::summary();
    const forwarders_logic::LockCheck& c = s.check;
    using Tone = ui::Choice::Tone;
    static const char* const STEP_ICONS[] = { "key", "chip", "home", "lock", "check" };   // SetupStep::Kind's order
    std::vector<ui::Choice> choices;
    const bool writable = !app::read_only();
    if (writable && !s.locked)
        for (const hbmenu_lock::SetupStep& step : hbmenu_lock::setup_steps(c))
            if (!step.done) {
                const hbmenu_lock::SetupStep::Kind kind = step.kind;
                choices.push_back({ step.label, [this, kind]() { hbmenu_lock::run_step(kind, this->then_refresh()); },
                                    STEP_ICONS[kind], "", "", Tone::WARN });
            }
    for (const Row& r : this->homebrews) {
        if (!writable || r.state == State::NotInstalled || r.self) continue;
        const Row copy = r;
        if (r.state == State::Elsewhere)
            choices.push_back({ aurore::getStr("playguard/forwarders/fix_delete", r.name),
                                [this, copy]() { forwarder_flow::remove(copy, this->then_refresh()); }, "trash", "", "", Tone::DANGER });
        else if (!r.pin && (forwarders_logic::is_menu(r.nro) || !s.locked))
            choices.push_back({ aurore::getStr("playguard/forwarders/fix_protect", r.name),
                                [this, copy]() { forwarder_flow::set_pin(copy, true, this->then_refresh()); }, "key" });
    }
    // Built with an older loader: made again, in one go.
    if (writable && !forwarder_flow::to_refresh().empty())
        choices.push_back({ "playguard/forwarders/refresh"_i18n, [this]() { forwarder_flow::refresh(this->then_refresh()); },
                            "refresh" });
    // Made before they carried their rules: made again, in one go.
    if (writable && !forwarder_flow::to_remake().empty())
        choices.push_back({ "playguard/forwarders/fix_remake"_i18n, [this]() { forwarder_flow::remake(this->then_refresh()); },
                            "refresh" });
    if (writable && std::ranges::any_of(this->homebrews, [](const Row& r) { return r.state != State::Elsewhere; }))
        choices.push_back({ "playguard/forwarders/reinstall_all"_i18n, [this]() { forwarder_flow::reinstall_all(this->then_refresh()); },
                            "refresh" });
    if (writable && !s.locked && c.ready())
        choices.push_back({ "playguard/hbmenu/cell"_i18n, [this]() { hbmenu_lock::lock(this->then_refresh()); }, "lock", "", "",
                            Tone::ON });
    // Nothing to do: what the lock rests on (the check and the rescue sheet have their lines).
    if (choices.empty()) return hbmenu_lock::show_check(this->then_refresh());
    ui::pick_actions("playguard/hbmenu/section"_i18n, choices);
}

void HomebrewMenuActivity::refresh()
{
    using ui::Check;
    this->homebrews = forwarder_flow::rows();
    const hbmenu_lock::Summary s = hbmenu_lock::summary();
    const bool on = s.locked;
    lock_cell->setDetailText(on ? "playguard/hbmenu/state_locked"_i18n : "playguard/hbmenu/state_open"_i18n);
    ui::show_writable(lock_cell, !app::read_only(), "cadran/text", on ? "cadran/teal" : "cadran/text2");
    // Without a PIN, no lock but one to undo.
    using settings_rules::Setting;
    settings_rules::Facts facts;
    PctlStatus controls;
    pctl_status_fetch(&controls);
    settings_facts::controls(facts, controls);
    facts.menu_locked   = on;
    facts.open_homebrew = std::ranges::any_of(this->homebrews, [](const Row& r) {
        return !r.self && !r.pin && r.state != State::Elsewhere && r.state != State::NotInstalled;
    });
    klog::debug("forwarders", "homebrew menu: no PIN {}, locked {}, a homebrew does not ask for the PIN {}", facts.no_pin, on,
                facts.open_homebrew);
    ui::set_visible(lock_cell.getView(), settings_rules::applies(Setting::LockMenu, facts));
    // The line in focus goes once it is done: the card first.
    const bool all = settings_rules::applies(Setting::ProtectHomebrew, facts);
    if (!all && aurore::Application::getCurrentFocus() == protect_all.getView()) aurore::Application::giveFocus(check_cell.getView());
    ui::set_visible(protect_all.getView(), all);
    this->dressed->sync();
    // The ways back: PlayGuard's own, the menus seen working, those not started yet.
    const forwarders_logic::LockCheck& c = s.check;
    std::string routes;
    const auto add = [&routes](const std::string& n) { routes += (routes.empty() ? "" : ", ") + n; };
    if (c.self) add("PlayGuard");
    for (const std::string& m : c.menus) {
        const bool seen = std::ranges::contains(c.verified, m);
        add(seen ? m : aurore::getStr("playguard/hbmenu/summary_untried", m));
    }
    const bool both = c.self && !c.verified.empty();
    std::vector<ui::CheckLine> lines = {
        { on ? Check::Ok : Check::Info, on ? "playguard/hbmenu/summary_locked"_i18n : "playguard/hbmenu/summary_open"_i18n },
        { both ? Check::Ok : on ? Check::Bad : Check::Warn,
          aurore::getStr("playguard/hbmenu/summary_routes", routes.empty() ? "playguard/hbmenu/check_none"_i18n : routes) },
    };
    if (c.open_doors.empty()) lines.push_back({ Check::Ok, "playguard/hbmenu/line_no_doors"_i18n });
    else {
        std::string doors;
        for (const std::string& d : c.open_doors) doors += (doors.empty() ? "" : ", ") + d;
        lines.push_back({ Check::Warn, aurore::getStr("playguard/hbmenu/summary_doors", doors) });
    }
    lines.push_back({ Check::Info, s.module ? "playguard/hbmenu/summary_module"_i18n : "playguard/hbmenu/summary_no_module"_i18n });
    // The card is built again: the focus on it, to the new one.
    aurore::View* now = aurore::Application::getCurrentFocus();
    bool on_card = false;
    for (aurore::View* v = now; v; v = v->getParent()) on_card = on_card || v == summary.getView();
    if (on_card) aurore::Application::giveFocus(check_cell.getView());
    ui::batch_layout(summary.getView(), [this, &lines, on]() {
        summary->clearViews();
        // A on it: what to do about what it says (fixes).
        aurore::Box* card = cadran::kit::card(true, false);
        card->setCornerRadius(cadran::kit::corner(cadran::kit::RADIUS_TOP));
        card->setHighlightCornerRadius(cadran::kit::corner(cadran::kit::RADIUS_TOP));
        card->setPadding(22, 26, 22, 26);
        card->registerClickAction([this](aurore::View*) {
            klog::debug("forwarders", "tap: card");
            this->fixes();
            return true;
        });
        card->addGestureRecognizer(new aurore::TapGestureRecognizer(card));
        auto* head = new aurore::Box(aurore::Axis::ROW);
        head->setAlignItems(aurore::AlignItems::CENTER);
        aurore::Box* kick = cadran::kit::kicker(on ? "lock" : "unlock", "playguard/hbmenu/section"_i18n);
        kick->setGrow(1.0f);
        head->addView(kick);
        aurore::Box* a = cadran::kit::key("A", 20);
        a->setMarginRight(6);
        head->addView(a);
        head->addView(cadran::kit::label("playguard/hbmenu/card_fix"_i18n, 15, "cadran/text2"));
        card->addView(head);
        for (const ui::CheckLine& l : lines) {
            aurore::Box* row = ui::check_row(l);
            row->setMarginTop(10);
            card->addView(row);
        }
        summary->addView(card);
    });
    if (on_card) aurore::Application::giveFocus(summary.getView());
}

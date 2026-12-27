// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "ui/keys.hpp"
#include "activity/forwarders_activity.hpp"

#include <algorithm>
#include <utility>
#include <set>

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/cadran_list.hpp>
#include <aurore/cadran/ui/cadran_text.hpp>
#include <aurore/cadran/util/text.hpp>
#include <aurore/cadran/view/cadran_icon.hpp>

#include "action/atlas_cover_flow.hpp"
#include "action/console_actions.hpp"
#include "action/forwarder_flow.hpp"
#include "action/forwarders_text.hpp"
#include "action/game_icons.hpp"
#include "action/hbmenu_lock.hpp"
#include "action/homebrews.hpp"
#include "action/settings_facts.hpp"
#include "activity/forwarders_pickers.hpp"
#include "activity/homebrew_menu_activity.hpp"
#include "activity/icon_sheet.hpp"
#include "activity/protection_screens.hpp"
#include "app.hpp"
#include "kit_text.hpp"
#include "ui/play_text.hpp"
#include "ui/play_ui.hpp"
#include "util/forwarders.hpp"
#include "util/nro.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"
#include "view/game_cell.hpp"
#include "util/klog.hpp"
#include "view/setting_help.hpp"

using namespace aurore::literals;
using forwarders_logic::Row;
using forwarders_logic::State;

namespace
{

using forwarders_text::state_only;

// When its pause ends, for the texts below ("" when not paused).
std::string until(const Row& r)
{
    return r.paused_until ? forwarder_flow::until_label(r.paused_until) : "";
}

std::string state_text(const Row& r, bool full = false)
{
    return forwarders_text::state_text(r, until(r), full);
}

std::string list_text(const Row& r)
{
    return forwarders_text::list_text(r, until(r));
}

// A box of the grouped list: the focus coming from below goes to its last
// line, from above to its first (Aurore's own: the line focused last),
// so the arrows walk the lines in order across the groups.
template <class Base>
class Nearest : public Base
{
  public:
    using Base::Base;
    aurore::View* getDefaultFocus() override
    {
        if (this->getVisibility() != aurore::Visibility::VISIBLE) return nullptr;
        aurore::View* now = aurore::Application::getCurrentFocus();
        const std::vector<aurore::View*>& kids = this->getChildren();
        const bool below = now && !kids.empty() && now->getY() >= this->getY() + this->getHeight();
        if (!below) {
            for (aurore::View* kid : kids)
                if (aurore::View* v = kid->getDefaultFocus()) return v;
            return nullptr;
        }
        for (size_t i = kids.size(); i-- > 0;)
            if (aurore::View* v = kids[i]->getDefaultFocus()) return v;
        return nullptr;
    }
};

}   // namespace

void ForwardersActivity::onContentAvailable()
{
    klog::debug("forwarders", "ForwardersActivity: opened");
    warning->setSingleLine(false);
    cadran::kit::empty_around(empty, "home");
    self_cell->registerClickAction([this](aurore::View*) {
        klog::debug("forwarders", "tap: self_cell");
        if (ui::refuse_read_only()) return true;
        forwarder_flow::create_self(this->then_rebuild());
        return true;
    });
    other->setDetailText(ui::opens());
    other->registerClickAction([this](aurore::View*) {
        klog::debug("forwarders", "tap: other");
        if (ui::refuse_read_only()) return true;
        this->pick_homebrew();
        return true;
    });
    ui::show_writable(other, !app::read_only());
    // Its lock, what is missing or still open, its ways back.
    menu_cell->registerClickAction([this](aurore::View*) {
        klog::debug("forwarders", "tap: menu_cell");
        this->menu_opened = true;
        aurore::Application::pushActivity(new HomebrewMenuActivity());
        return true;
    });
    // The refused PINs, the opening screen, the week's tries.
    rules_cell->registerClickAction([](aurore::View*) {
        klog::debug("forwarders", "tap: rules_cell");
        aurore::Application::pushActivity(new ProtectionScreen(ProtectionScreen::Kind::HOMEBREW_RULES));
        return true;
    });
    set_pin->setDetailText(ui::opens());
    set_pin->registerClickAction([this](aurore::View*) {
        klog::debug("forwarders", "tap: set_pin");
        console_actions::set_pin("", ui::guarded(this->alive, [this]() { this->rebuild(); }));
        return true;
    });
    ui::show_writable(set_pin, !app::read_only());
    this->dressed = std::make_unique<cadran::List>(this->getContentView(), true);
    this->dressed->apply({ { "fw_self", "home" }, { "fw_other", "plus" }, { "fw_set_pin", "key" }, { "fw_menu", "lock" },
                 { "fw_rules", "timer" } });
    // What each line does, on ZL or a touch on its mark (boreale-kit's).
    setting_help::attach(self_cell.getView(), "playguard/help/forwarder", "playguard/forwarders/open"_i18n);
    setting_help::attach(other.getView(), "playguard/help/forwarder", "playguard/forwarders/open"_i18n);
    setting_help::attach(menu_cell.getView(), "playguard/help/homebrew_menu");
    // Without the forwarders' program (a build from elsewhere), nothing can
    // be added: said instead of the two lines.
    if (!forwarder_flow::loader_present()) {
        warning->setText("playguard/forwarders/no_loader"_i18n);
        ui::set_visible(warning.getView(), true);
        ui::set_visible(self_cell.getView(), false);
        ui::set_visible(other.getView(), false);
        ui::set_visible(lock_header.getView(), false);
        ui::set_visible(menu_cell.getView(), false);
        ui::set_visible(rules_cell.getView(), false);
    } else {
        this->show_patches();
    }
    // Y: what this screen does, in the guide (a QR code).
    this->getContentView()->registerAction("playguard/forwarders/help"_i18n, aurore::BUTTON_Y, [](aurore::View*) {
        ui::qr_dialog("playguard/forwarders/help_body"_i18n, app::doc_url("features", "forwarders"));
        return true;
    });
    // The first list at once: the screen is not on top yet while it opens.
    this->build();
}

void ForwardersActivity::offer_undo(std::function<void()> undo)
{
    // ZR, for a few seconds, as the change history's own undo.
    constexpr long OFFER_MS = 8000;
    this->withdraw_undo();
    aurore::View* view = this->getContentView();
    std::weak_ptr<bool> weak = this->alive;
    this->undo_action = view->registerAction("playguard/history/undo_hint"_i18n, keys::UNDO, [this, weak, undo](aurore::View*) {
        if (weak.expired()) return true;
        this->withdraw_undo();
        undo();
        return true;
    });
    aurore::Application::getGlobalHintsUpdateEvent()->fire();
    this->undo_timer = aurore::delay(OFFER_MS, [this, weak]() {
        if (!weak.expired()) this->withdraw_undo();
    });
}

void ForwardersActivity::withdraw_undo()
{
    if (!this->undo_action) return;
    aurore::cancelDelay(this->undo_timer);
    this->getContentView()->unregisterAction(this->undo_action);
    this->undo_action = 0;
    aurore::Application::getGlobalHintsUpdateEvent()->fire();
}

void ForwardersActivity::remove_with_undo(const Row& row)
{
    forwarders::Made m;
    const bool known = forwarders::find(row.id, &m);
    std::weak_ptr<bool> weak = this->alive;
    forwarder_flow::remove(row, [this, weak, known, m](bool ok) {
        aurore::sync([this, weak, known, m, ok]() {
            if (weak.expired()) return;
            this->rebuild();
            // Made here: installed again from its .nro (the same program ID).
            if (ok && known)
                this->offer_undo([this, m]() { forwarder_flow::put_back(m, true, this->then_rebuild(m.id)); });
        });
    });
}

void ForwardersActivity::show_lines()
{
    // Without a PIN nothing here asks for one: the way to set it, and no rules.
    using settings_rules::Setting;
    settings_rules::Facts facts;
    PctlStatus controls;
    pctl_status_fetch(&controls);
    settings_facts::controls(facts, controls);
    facts.pin_homebrew = std::ranges::any_of(this->list_rows, [](const Row& r) { return r.pin; });
    klog::debug("forwarders", "lines: no PIN {}, a homebrew asks for the PIN {}", facts.no_pin, facts.pin_homebrew);
    ui::set_visible(set_pin.getView(), facts.no_pin && forwarder_flow::loader_present());
    ui::set_visible(rules_cell.getView(), forwarder_flow::loader_present() && settings_rules::applies(Setting::HomebrewPin, facts));
    // Locked or open, in amber when its screen has something to say about it.
    const hbmenu_lock::Summary s = hbmenu_lock::summary();
    const bool wrong = hbmenu_lock::needs_care(s);
    klog::debug("forwarders", "homebrew menu: locked {}, something to look at {}", s.locked, wrong);
    menu_cell->setDetailText(ui::opens(s.locked ? "playguard/hbmenu/state_locked"_i18n : "playguard/hbmenu/state_open"_i18n));
    menu_cell->detail->setThemeColor("textColor", wrong ? "cadran/amber" : s.locked ? "cadran/teal" : "cadran/text2");
    this->show_rules();
    this->dressed->sync();
}

// How many refused PINs close a homebrew, in amber when any number may be tried.
void ForwardersActivity::show_rules()
{
    const GatePauseRule rule = forwarder_flow::pause_rule();
    rules_cell->setDetailText(ui::opens(forwarder_flow::pause_label(rule.tries, rule.minutes)));
    rules_cell->detail->setThemeColor("textColor", rule.tries ? "cadran/text2" : "cadran/amber");
}

void ForwardersActivity::onResume()
{
    aurore::Activity::onResume();
    // Back from the homebrew menu's screen, which makes and protects homebrews.
    if (this->menu_opened) {
        this->menu_opened = false;
        this->rebuild(0, menu_cell.getView());
        return;
    }
    this->show_rules();
}

void ForwardersActivity::show_patches()
{
    const std::string problem = forwarder_flow::patches_problem();
    if (!problem.empty()) warning->setText(problem);
    ui::set_visible(warning.getView(), !problem.empty());
}

void ForwardersActivity::show_self()
{
    const Row* own = forwarders_logic::self_row(this->list_rows);
    const bool on = own && own->state != State::NotInstalled;
    // On the HOME menu already: it is in the list, and there is nothing to add.
    ui::set_visible(self_cell.getView(), !on && forwarder_flow::loader_present());
    self_cell->setDetailText("playguard/forwarders/add"_i18n);
    ui::show_writable(self_cell, !app::read_only());
}

std::function<void(bool)> ForwardersActivity::then_rebuild(uint64_t id)
{
    std::weak_ptr<bool> weak = this->alive;
    return [this, weak, id](bool) {
        // Next frame: the dialog that ran this gives the focus back first,
        // to a cell the rebuild then moves it away from before deleting it.
        aurore::sync([this, weak, id]() {
            if (!weak.expired()) this->rebuild(id);
        });
    };
}

void ForwardersActivity::rebuild(uint64_t focus_id, aurore::View* keep)
{
    // Under a dialog (one a change opened after it, the rescue sheet): once
    // it is closed, so the focus is not taken from it.
    if (!ui::on_top(this)) {
        std::weak_ptr<bool> weak = this->alive;
        aurore::delay(150, [this, weak, focus_id, keep]() {
            if (!weak.expired()) this->rebuild(focus_id, keep);
        });
        return;
    }
    this->build(focus_id, keep);
}

void ForwardersActivity::build(uint64_t focus_id, aurore::View* keep)
{
    perf::Timed timed("Forwarders list");   // the diagnostic report's timings
    // The focus to a cell that stays before the old rows go: the first line under
    // the list, where Down leads from it.
    const auto under = [this]() {
        return self_cell->getVisibility() == aurore::Visibility::VISIBLE ? (aurore::View*)self_cell.getView() : (aurore::View*)other.getView();
    };
    aurore::Application::giveFocus(keep ? keep : under());
    this->cells.clear();
    this->list_rows = forwarder_flow::rows();
    // By group: PlayGuard's own, the others made here (protected or not:
    // their icon's badge says it), another app's, no longer on the HOME
    // menu; by name in each (forwarders_logic::merge).
    const auto group_of = [](const Row& r) {
        if (r.state == State::NotInstalled) return 3;
        if (r.state == State::Elsewhere) return 2;
        return r.self ? 0 : 1;
    };
    static const char* const LABELS[] = { nullptr, nullptr, "playguard/forwarders/group_elsewhere",
                                          "playguard/forwarders/group_gone" };
    aurore::View* focus = nullptr;
    aurore::View* first = nullptr;
    ui::batch_layout(list.getView(), [&]() {
        list->clearViews();
        auto* groups_box = new Nearest<aurore::Box>(aurore::Axis::COLUMN);
        groups_box->setAlignItems(aurore::AlignItems::STRETCH);
        list->addView(groups_box);
        for (int g = 0; g < 4; g++) {
            cadran::Card* card = nullptr;
            for (const Row& r : this->list_rows) {
                if (group_of(r) != g) continue;
                if (!card) {
                    if (LABELS[g]) {
                        aurore::Label* label = cadran::kit::label(aurore::getStr(LABELS[g]), 15, "cadran/text3");
                        label->setMarginTop(groups_box->getChildren().empty() ? 0 : 12);
                        label->setMarginBottom(6);
                        label->setMarginLeft(8);
                        groups_box->addView(label);
                    }
                    card = new Nearest<cadran::Card>();
                    if (!groups_box->getChildren().empty()) card->setMarginTop(LABELS[g] ? 0 : 10);
                    groups_box->addView(card);
                }
                auto* cell = new GameCell(game_icons::wanted());
                cell->setText(r.name);
                cell->setDetailText(list_text(r));
                cell->detail->setThemeColor("textColor", r.paused_until || (r.pin && !r.carried) || r.state == State::NroMissing ||
                                                                   r.state == State::GateMissing
                                                               ? "cadran/amber"
                                                           : r.pin ? "cadran/teal"
                                                                   : "cadran/text2");
                // On its icon: protected (a lock; a check for a menu seen
                // working), or made here and starting without the PIN.
                if (r.pin) cell->set_badge(r.verified && forwarders_logic::is_menu(r.nro) ? "check" : "lock");
                else if (!r.self && r.state != State::Elsewhere && r.state != State::NotInstalled)
                    cell->set_badge("unlock", "cadran/amber");
                const Row copy = r;
                cell->registerClickAction([this, copy](aurore::View*) {
                    klog::debug("forwarders", "tap: cell");
                    this->actions(copy);
                    return true;
                });
                card->addView(cell);
                cadran::List::row(cell);
                if (r.state != State::NotInstalled) this->cells.push_back({ r.id, cell });
                if (r.id == focus_id) focus = cell;
                if (!first) first = cell;
            }
        }
    });
    ui::set_visible(list.getView(), !this->list_rows.empty());
    ui::set_visible(empty.getView(), this->list_rows.empty());
    this->show_self();
    this->show_lines();
    this->load_icons();
    // The view kept, else the forwarder asked for, else the first one, else the first line under the list.
    if (keep) focus = keep;
    if (!focus && first && !focus_id) focus = first;
    aurore::Application::giveFocus(focus ? focus : under());
}

void ForwardersActivity::load_icons()
{
    if (!game_icons::wanted()) return;
    // As the HOME menu shows them: their own icon, whatever picture Activity
    // has for them.
    std::vector<u64> ids;
    for (const auto& c : this->cells) {
        bool owned = false;
        const u64 id = game_icons::own(c.first);
        c.second->set_icon_game(id);
        if (const int tex = game_icons::texture(id, owned)) c.second->set_icon_texture(tex, owned);
        else if (!game_icons::known(id)) ids.push_back(id);
    }
    if (ids.empty()) return;
    std::weak_ptr<bool> weak = this->alive;
    game_icons::load(ids, [this, weak]() {
        if (weak.expired()) return;
        for (const auto& c : this->cells) {
            bool owned = false;
            if (const int tex = game_icons::texture(game_icons::own(c.first), owned)) c.second->set_icon_texture(tex, owned);
        }
    });
}

void ForwardersActivity::actions(const Row& row)
{
    const Row r = row;
    // Read-only: its details only (every other line changes the console).
    if (app::read_only()) {
        this->details(r);
        return;
    }
    using Tone = ui::Choice::Tone;
    // By group: the forwarder itself, its protection, installing and deleting.
    const std::string own = "playguard/forwarders/sheet_forwarder"_i18n;
    const std::string guard = "playguard/forwarders/sheet_protection"_i18n;
    const std::string files = "playguard/forwarders/sheet_install"_i18n;
    std::vector<ui::Choice> choices;
    choices.push_back({ "playguard/forwarders/action_details"_i18n, [this, r]() { this->details(r); }, "info", "", own });
    const auto played_by = [](const Row& which) { return [which]() { homebrews::choose(which.id, which.name); }; };
    const auto rebuild = [this, r]() { forwarder_flow::rebuild(r, "", "", this->then_rebuild(r.id)); };
    if (r.state == State::Ready || r.state == State::NroMissing || r.state == State::GateMissing) {
        choices.push_back({ "playguard/forwarders/action_rename"_i18n, [this, r]() { this->rename(r); }, "pencil", "", own });
        choices.push_back({ "playguard/forwarders/action_author"_i18n, [this, r]() { this->change_author(r); }, "user", "", own });
        choices.push_back({ "playguard/forwarders/action_version"_i18n, [this, r]() { this->change_version(r); }, "tag",
                            r.version, own });
        choices.push_back({ "playguard/forwarders/action_own_texts"_i18n,
                            [this, r]() { forwarder_flow::use_own_texts(r, this->then_rebuild(r.id)); }, "restore", "", own });
        choices.push_back({ "playguard/forwarders/action_icon"_i18n, [this, r]() { this->pick_icon(r); }, "sparkle", "", own });
        // Its name under the picture, as PlayGuard's own icon carries its name.
        if (!r.self)
            choices.push_back(ui::Choice("playguard/forwarders/action_label"_i18n,
                                         [this, r]() { forwarder_flow::set_label(r, !r.label, this->then_rebuild(r.id)); }, "pencil",
                                         "", own)
                                  .switched(r.label));
        // How the HOME menu starts it: each switch made again with the PIN.
        const auto option = [this, r](void (*flip)(forwarder_flow::Options&)) {
            return [this, r, flip]() {
                forwarder_flow::Options o = { r.ask_user, r.screenshots, r.video };
                flip(o);
                forwarder_flow::set_options(r, o, this->then_rebuild(r.id));
            };
        };
        const std::string launch = "playguard/forwarders/sheet_launch"_i18n;
        choices.push_back(ui::Choice("playguard/forwarders/action_ask_user"_i18n,
                                     option([](forwarder_flow::Options& o) { o.ask_user = !o.ask_user; }), "user", "", launch)
                              .switched(r.ask_user));
        // Whose play time it is, when the console does not ask.
        if (!r.ask_user && homebrews::can_give(r.id))
            choices.push_back({ "playguard/activity/homebrew/played_by"_i18n, played_by(r), "gamepad",
                                homebrews::account_name(homebrews::owner(r.id, r.name)), launch });
        choices.push_back(ui::Choice("playguard/forwarders/action_screenshots"_i18n,
                                     option([](forwarder_flow::Options& o) { o.screenshots = !o.screenshots; }), "eye", "", launch)
                              .switched(r.screenshots));
        choices.push_back(ui::Choice("playguard/forwarders/action_video"_i18n,
                                     option([](forwarder_flow::Options& o) { o.video = !o.video; }), "tv", "", launch)
                              .switched(r.video));
        if (!r.self)
            choices.push_back(ui::Choice("playguard/forwarders/action_pin"_i18n,
                                         [this, r]() { this->pin(r, !r.pin); }, "key",
                                         "", guard)
                                  .switched(r.pin));
        if (r.paused_until)
            choices.push_back({ "playguard/forwarders/action_lift"_i18n,
                                [this, r]() { forwarder_flow::lift_pause(r, this->then_rebuild(r.id)); }, "pause",
                                forwarder_flow::until_label(r.paused_until), guard, Tone::WARN });
        if (!r.self && r.pin) {
            // What is set now at each line's end.
            const forwarder_flow::Hours free = { r.free_days, r.free_from, r.free_to, r.free2_days, r.free2_from, r.free2_to };
            const std::string off = "playguard/common/off"_i18n;
            choices.push_back({ "playguard/forwarders/action_hours"_i18n, [this, r]() { this->pick_hours(r, false); }, "unlock",
                                r.free_days ? forwarder_flow::hours_label(free) : off, guard,
                                r.free_days ? Tone::ON : Tone::PLAIN });
            choices.push_back({ "playguard/forwarders/action_closed"_i18n, [this, r]() { this->pick_hours(r, true); }, "stop",
                                r.closed_days ? forwarder_flow::hours_label(r.closed_days, r.closed_from, r.closed_to) : off,
                                guard, r.closed_days ? Tone::ON : Tone::PLAIN });
            choices.push_back(ui::Choice("playguard/forwarders/action_limit"_i18n, [this, r]() { this->limit(r, !r.limit); },
                                         "timer", "", guard)
                                  .switched(r.limit));
        }
        choices.push_back({ "playguard/forwarders/action_rebuild"_i18n, rebuild, "refresh", "", files });
        // Kept as a file, or opened in another tool; nothing changes on the console.
        choices.push_back({ "playguard/forwarders/action_export_nsp"_i18n,
                            [r]() { forwarder_flow::export_nsp(r, nullptr); }, "download", forwarder_flow::nsp_folder(), files });
    }
    // Another app's: PlayGuard changes nothing in it, but its time can be given.
    if (r.state == State::Elsewhere && homebrews::can_give(r.id))
        choices.push_back({ "playguard/activity/homebrew/played_by"_i18n, played_by(r), "gamepad",
                            homebrews::account_name(homebrews::owner(r.id, r.name)), own });
    if (r.state == State::NotInstalled) {
        choices.push_back({ "playguard/forwarders/action_rebuild"_i18n, rebuild, "refresh", "", files });
        choices.push_back({ "playguard/forwarders/action_forget"_i18n,
                            [this, r]() {
                                forwarders::Made m;
                                const bool known = forwarders::find(r.id, &m);
                                std::weak_ptr<bool> weak = this->alive;
                                forwarder_flow::forget(r, [this, weak, known, m](bool ok) {
                                    aurore::sync([this, weak, known, m, ok]() {
                                        if (weak.expired()) return;
                                        this->rebuild();
                                        if (ok && known)
                                            this->offer_undo([this, m]() { forwarder_flow::put_back(m, false, this->then_rebuild(m.id)); });
                                    });
                                });
                            },
                            "trash", "", files, Tone::DANGER });
    } else {
        choices.push_back({ kit_text::str("common/delete"), [this, r]() { this->remove_with_undo(r); }, "trash", "", files,
                            Tone::DANGER });
    }
    ui::pick_actions(r.name, choices, state_text(r), this->icon_of(r.id));
}

int ForwardersActivity::icon_of(uint64_t id) const
{
    for (const auto& c : this->cells)
        if (c.first == id) return c.second->icon_texture();
    return 0;
}

void ForwardersActivity::details(const Row& r)
{
    using Tone = ui::Choice::Tone;
    const std::string unknown = "playguard/forwarders/unknown"_i18n;
    const std::string on = "playguard/common/on"_i18n, off = "playguard/common/off"_i18n;
    // Under its name: who made it, and its state.
    std::string made = r.state == State::Elsewhere ? "playguard/forwarders/state_elsewhere"_i18n
                                                   : "playguard/forwarders/made_here"_i18n;
    if (r.state != State::Elsewhere) made += " · " + state_only(r);
    if (r.pin && r.verified && forwarders_logic::is_menu(r.nro)) made += " · " + "playguard/forwarders/state_verified"_i18n;
    if (r.pin && !r.carried) made += " · " + "playguard/forwarders/state_remake"_i18n;
    // Its rules, one a line, each with the icon of its row in the list;
    // then what it is. A rule's line opens its editor, as the actions do (in
    // read-only mode, or for another app's, each line only closes the sheet).
    const bool edit = !app::read_only() && r.state != State::Elsewhere && r.state != State::NotInstalled;
    const auto open = [edit](std::function<void()> run) { return edit ? run : std::function<void()>(); };
    std::vector<ui::Choice> lines;
    const std::string guard = "playguard/forwarders/sheet_protection"_i18n;
    if (!r.self && r.state != State::Elsewhere) {
        lines.push_back({ "playguard/forwarders/state_pin"_i18n, open([this, r]() { this->pin(r, !r.pin); }), "key",
                          r.pin ? on : off, guard, r.pin ? Tone::ON : Tone::PLAIN });
        if (r.pin) {
            const forwarder_flow::Hours free = { r.free_days, r.free_from, r.free_to, r.free2_days, r.free2_from, r.free2_to };
            if (r.paused_until)
                lines.push_back({ "playguard/forwarders/detail_paused"_i18n,
                                  open([this, r]() { forwarder_flow::lift_pause(r, this->then_rebuild(r.id)); }), "pause",
                                  forwarder_flow::until_label(r.paused_until), guard, Tone::WARN });
            lines.push_back({ "playguard/forwarders/action_hours"_i18n, open([this, r]() { this->pick_hours(r, false); }),
                              "unlock", r.free_days ? forwarder_flow::hours_label(free) : off, guard,
                              r.free_days ? Tone::ON : Tone::PLAIN });
            lines.push_back({ "playguard/forwarders/action_closed"_i18n, open([this, r]() { this->pick_hours(r, true); }),
                              "stop",
                              r.closed_days ? forwarder_flow::hours_label(r.closed_days, r.closed_from, r.closed_to) : off,
                              guard, r.closed_days ? Tone::ON : Tone::PLAIN });
            lines.push_back({ "playguard/forwarders/action_limit"_i18n, open([this, r]() { this->limit(r, !r.limit); }),
                              "timer", r.limit ? on : off, guard, r.limit ? Tone::ON : Tone::PLAIN });
        }
    }
    const std::string facts = "playguard/forwarders/sheet_forwarder"_i18n;
    lines.push_back({ "playguard/forwarders/author"_i18n, open([this, r]() { this->change_author(r); }), "user",
                      r.author.empty() ? unknown : r.author, facts });
    if (r.state != State::Elsewhere) {
        const std::string launch = forwarder_flow::options_label({ r.ask_user, r.screenshots, r.video });
        lines.push_back({ "playguard/forwarders/sheet_launch"_i18n, nullptr, "user",
                          launch.empty() ? "playguard/forwarders/options_default"_i18n : launch, facts });
    }
    lines.push_back({ "playguard/tools/version"_i18n, nullptr, "tag", r.version.empty() ? unknown : r.version, facts });
    lines.push_back({ ".nro", nullptr, "file", r.nro.empty() ? unknown : nro::sd_path(r.nro), facts });
    lines.push_back({ "playguard/forwarders/program_id"_i18n, nullptr, "chip", forwarders::hex_id(r.id), facts });
    ui::pick_actions(r.name, lines, made, this->icon_of(r.id));
}

void ForwardersActivity::rename(const Row& row)
{
    const Row r = row;
    ui::prompt_text("playguard/forwarders/name"_i18n, r.name, (int)forwarders::MAX_NAME, [this, r](std::string typed) {
        const std::string name = forwarders::clean_text(typed, forwarders::MAX_NAME);
        if (name.empty() || name == r.name) return;
        forwarder_flow::rebuild(r, name, "", this->then_rebuild(r.id));
    });
}

void ForwardersActivity::change_author(const Row& row)
{
    const Row r = row;
    ui::prompt_text("playguard/forwarders/author"_i18n, r.author, (int)forwarders::MAX_AUTHOR, [this, r](std::string typed) {
        const std::string author = forwarders::clean_text(typed, forwarders::MAX_AUTHOR);
        if (author.empty() || author == r.author) return;
        forwarder_flow::rebuild(r, "", author, this->then_rebuild(r.id));
    });
}

void ForwardersActivity::change_version(const Row& row)
{
    const Row r = row;
    // Emptied: its .nro's own version again.
    ui::prompt_text("playguard/tools/version"_i18n, r.version, (int)forwarders::MAX_VERSION, [this, r](std::string typed) {
        const std::string version = forwarders::clean_version(typed);
        if (version == r.version) return;
        forwarder_flow::set_version(r, version, this->then_rebuild(r.id));
    });
}

void ForwardersActivity::hours(const Row& r, bool closed, const forwarder_flow::Hours& h)
{
    std::weak_ptr<bool> weak = this->alive;
    const auto after = [this, weak, r, closed](bool ok) {
        aurore::sync([this, weak, r, ok, closed]() {
            if (weak.expired()) return;
            this->rebuild(r.id);
            // The hours as they were, without the PIN again.
            if (ok)
                this->offer_undo([this, r, closed]() {
                    if (closed)
                        forwarder_flow::set_closed(r, r.closed_days, r.closed_from, r.closed_to, this->then_rebuild(r.id), false);
                    else
                        forwarder_flow::set_hours(r, { r.free_days, r.free_from, r.free_to, r.free2_days, r.free2_from, r.free2_to },
                                                  this->then_rebuild(r.id), false);
                });
        });
    };
    if (closed) forwarder_flow::set_closed(r, h.days, h.from, h.to, after);
    else forwarder_flow::set_hours(r, h, after);
}

void ForwardersActivity::limit(const Row& r, bool on)
{
    std::weak_ptr<bool> weak = this->alive;
    forwarder_flow::set_limit(r, on, [this, weak, r, on](bool ok) {
        aurore::sync([this, weak, r, ok, on]() {
            if (weak.expired()) return;
            this->rebuild(r.id);
            if (ok) this->offer_undo([this, r, on]() { forwarder_flow::set_limit(r, !on, this->then_rebuild(r.id), false); });
        });
    });
}

void ForwardersActivity::pin(const Row& r, bool on)
{
    std::weak_ptr<bool> weak = this->alive;
    forwarder_flow::set_pin(r, on, [this, weak, r, on](bool ok) {
        aurore::sync([this, weak, r, ok, on]() {
            if (weak.expired()) return;
            this->rebuild(r.id);
            // Put back as it was: asked for again (or no longer) the usual way.
            if (ok) this->offer_undo([this, r, on]() { forwarder_flow::set_pin(r, !on, this->then_rebuild(r.id)); });
        });
    });
}

void ForwardersActivity::pick_icon(const Row& row)
{
    const Row r = row;
    // Its .nro's own first, then PlayGuard's library, the games' covers from
    // Atlas (action/atlas_cover_flow), then the album's
    // screenshots, the newest first (none: the sheet says how to take one),
    // then the pictures dropped in the SD card's icons folder.
    std::vector<std::string> shots = forwarder_flow::album_shots();
    const forwarder_flow::IconFilesFound files = forwarder_flow::icon_files();
    std::weak_ptr<bool> weak = this->alive;
    icon_sheet::open(r, std::move(shots), files, [this, weak, r](const std::string& shot, int x) {
        if (weak.expired()) return;
        if (!atlas_cover_flow::keep(shot)) {
            ui::error("playguard/activity/picture/save_err"_i18n);
            return;
        }
        forwarder_flow::set_icon(r, shot, x, this->then_rebuild(r.id));
    });
}

void ForwardersActivity::pick_hours(const Row& row, bool closed)
{
    const Row r = row;
    forwarders_pickers::hours(r, closed, this->alive, [this, r, closed](const forwarder_flow::Hours& h) { this->hours(r, closed, h); });
}

void ForwardersActivity::pick_homebrew()
{
    const std::vector<std::string> found = forwarder_flow::homebrew();
    if (found.empty()) {
        ui::info("playguard/forwarders/pick_none"_i18n);
        return;
    }
    // The forwarders already made, to say so in the list.
    std::set<std::string> on_home;
    for (const forwarders_logic::Row& r : forwarder_flow::rows())
        if (!r.nro.empty()) on_home.insert(r.nro);
    struct Entry
    {
        std::string path, name, detail;
        std::vector<uint8_t> icon;   // the .nro's own icon (JPEG), empty when it has none
    };
    std::vector<Entry> entries;
    for (const std::string& p : found) {
        nro::Info info;
        nro::read((paths::sd_root() == "/" ? std::string() : paths::sd_root()) + p, info);
        const bool made = on_home.count(nro::sdmc_path(p)) > 0;
        entries.push_back({p, forwarders_logic::default_name(info.name, p),
                           forwarders_logic::pick_detail(info.author, info.version, p, made ? "playguard/forwarders/pick_on_home"_i18n : std::string()),
                           std::move(info.icon)});
    }
    std::stable_sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) {
        return text::lower_ascii(a.name) < text::lower_ascii(b.name);
    });
    std::vector<std::string> names, details, paths;
    ui::PickOptions options;
    options.search = "playguard/forwarders/pick_search"_i18n;
    options.clear = "playguard/forwarders/pick_search_clear"_i18n;
    for (Entry& e : entries) {
        names.push_back(e.name);
        details.push_back(e.detail);
        paths.push_back(e.path);
        options.pictures.push_back(std::move(e.icon));
    }
    std::weak_ptr<bool> weak = this->alive;
    ui::pick("playguard/forwarders/pick_title"_i18n, names, 0, [this, weak, paths](int index) {
        if (weak.expired() || index < 0 || (size_t)index >= paths.size()) return;
        forwarder_flow::create(paths[(size_t)index], this->then_rebuild());
    }, false, details, {}, {}, options);
}

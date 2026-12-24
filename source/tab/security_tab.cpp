// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "tab/security_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>

#include "action/console_actions.hpp"
#include "action/console_lock.hpp"
#include "action/hbmenu_lock.hpp"
#include "action/history_flow.hpp"
#include "action/notices.hpp"
#include "action/pairing_state.hpp"
#include "action/pt_flow.hpp"
#include "action/session_pause.hpp"
#include "action/settings_facts.hpp"
#include "activity/companion_activity.hpp"
#include "activity/forwarders_activity.hpp"
#include "activity/pin_activity.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"
#include "view/setting_help.hpp"

using namespace aurore::literals;

SecurityTab::SecurityTab()
    : TabBase("xml/tab/security.xml"), list(this)
{
    this->enable_auto_refresh(5000);
    // What the notification bell says is to do here, on its row.
    this->mark(pin.getView(), { "pin_missing", "pin_weak", "pin_lock_off" });
    // The PIN and the companion phone app each have a screen of their own.
    pin->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "security: PIN screen opened (shown: {})", this->pin->detail->getFullText());
        aurore::Application::pushActivity(new PinActivity());
        return true;
    });
    companion->registerClickAction([](aurore::View*) {
        klog::debug("tab", "security: companion screen opened");
        aurore::Application::pushActivity(new CompanionActivity());
        return true;
    });
    // The homebrew menu's lock is made on Forwarders, after its checks: a
    // line to it here, by the PIN that guards it, and one to Forwarders
    // itself (homebrew on the HOME menu, protected by the PIN).
    forwarders->setDetailText(ui::opens());
    forwarders->registerClickAction([](aurore::View*) {
        klog::debug("tab", "security: forwarders screen opened (from the Forwarders row)");
        aurore::Application::pushActivity(new ForwardersActivity());
        return true;
    });
    hbmenu_lock->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "security: forwarders screen opened (from the homebrew menu lock, locked {})", this->hbmenu_locked);
        aurore::Application::pushActivity(new ForwardersActivity());
        return true;
    });
    // Every day's limit at 0 (action/console_lock), the previous ones back
    // when it is turned off. The switch shows what is in force: it moves once
    // the change is confirmed and made.
    ui::guard_switch(console_lock_cell);
    console_lock_cell->init("playguard/console_lock/title"_i18n, console_lock::active(), [this](bool on) {
        this->console_lock_cell->setOn(console_lock::active(), false);
        PtState fresh;   // read again: the tab's is up to 5 s old
        pctl_play_timer_query(&fresh);
        klog::info("tab", "security: block all games {} -> {} asked", console_lock::active(), on);
        console_lock::set(on, fresh, this->refresher());
    });
    unlock->registerClickAction([this](aurore::View*) {
        if (ui::refuse_read_only()) {
            klog::info("tab", "security: temporary unlock refused (read-only)");
            return true;
        }
        klog::info("tab", "security: temporary unlock asked, confirmation shown");
        ui::confirm("playguard/security/unlock_body"_i18n, "playguard/security/unlock_confirm"_i18n, [this]() {
            Result rc = pt_flow::unlock_temporarily();
            if (R_SUCCEEDED(rc)) klog::info("tab", "security: temporary unlock done");
            else klog::error("tab", "security: temporary unlock failed, rc 0x{:x}", (unsigned)rc);
            if (R_SUCCEEDED(rc)) history_flow::record_event("unlock");
            else history_flow::record_failure("unlock", rc);
            ui::notify_result(rc, "playguard/security/unlocked"_i18n, "playguard/security/unlock_err"_i18n);
            this->refresh();
        });
        return true;
    });
    // After a change PlayGuard made with a temporary unlock: on at once, or offered.
    ui::guard_switch(auto_relock);
    auto_relock->init("playguard/tools/auto_relock"_i18n, config::get().auto_relock, [](bool on) {
        klog::info("tab", "security: auto relock {} -> {}", config::get().auto_relock, on);
        config::get().auto_relock = on;
        ui::save_config();
    });
    del->registerClickAction([this](aurore::View*) {
        klog::info("tab", "security: delete-all asked (read-only {})", app::read_only());
        console_actions::delete_all("", this->refresher());
        return true;
    });
    this->list.tiles({ { "sc_pin", "key" }, { "sc_companion", "phone" }, { "sc_hbmenu", "home" } }, false);
    this->list.apply({ { "sc_hbmenu_lock", "home" }, { "sc_forwarders", "home" }, { "sc_console_lock", "gamepad" }, { "sc_unlock", "unlock" },
                       { "sc_auto_relock", "refresh" }, { "sc_delete", "trash" } });
    this->mark(console_lock_cell.getView(), { "console_lock_long" });
    setting_help::attach(console_lock_cell.getView(), "playguard/help/console_lock");
    setting_help::attach(hbmenu_lock.getView(), "playguard/help/homebrew_menu");
    setting_help::attach(forwarders.getView(), "playguard/help/forwarder");
    setting_help::attach(auto_relock.getView(), "playguard/help/auto_relock");
    if (cadran::Card* danger = this->list.card_of("sc_delete"))
        danger->setAccent("cadran/coral_line");
}

void SecurityTab::willAppear(bool resetState)
{
    this->hbmenu_locked = hbmenu_lock::locked();
    klog::debug("tab", "security: homebrew menu locked {}", this->hbmenu_locked);
    TabBase::willAppear(resetState);
}

void SecurityTab::refresh()
{
    perf::Timed timed("PIN refresh");   // the diagnostic report's timings
    PctlStatus s;
    pctl_status_fetch(&s);
    ui::note_unlocked(s.temp_unlocked_ok, s.temp_unlocked);
    klog::verbose("tab", "security: refresh (pin length {} ok {}, unlocked {} ok {}, paired {} ok {})", s.pin_length, s.pin_length_ok,
                  s.temp_unlocked, s.temp_unlocked_ok, s.pairing_active, s.pairing_active_ok);
    const std::string na = "cadran/common/unavailable"_i18n;

    if (!s.pin_length_ok) ui::set_detail(pin, na);
    else if (s.pin_length == 0) ui::set_detail(pin, "playguard/common/not_set"_i18n);
    else ui::set_detail(pin, "playguard/dashboard/pin_set"_i18n);   // not its length: it narrows a guess

    // Each tile's state at a glance: its reading in amber, and its outline,
    // when it needs the parent.
    // A PIN that is set but flagged (easy to guess, or the console opens without it)
    // is not a check: the bell's own reason is on the tile, so its mark agrees.
    const bool pin_flagged = notices::count_of({ "pin_missing", "pin_weak", "pin_lock_off" }) > 0;
    ui::tile_tone(pin, s.pin_length_ok && !(s.pin_length && !pin_flagged));
    // Open is how most consoles are, and fine without forwarders: no warning,
    // only a check once it is locked.
    const std::string hb_state = this->hbmenu_locked ? "playguard/hbmenu/state_locked"_i18n : "playguard/hbmenu/state_open"_i18n;
    ui::set_detail(hbmenu, hb_state);
    ui::tile_tone(hbmenu, false);
    hbmenu_lock->setDetailText(ui::opens(hb_state));

    // Companion app: while linked, its next sync overwrites what is set here.
    const bool paired = s.pairing_active_ok && s.pairing_active;
    const bool syncs = pairing_state::syncs(s);
    if (paired && !syncs) klog::warn("tab", "security: companion linked but its sync is blocked (DNS)");
    std::string linked = ui::bool_text(s.pairing_active_ok, s.pairing_active, "cadran/common/yes"_i18n, "cadran/common/no"_i18n);
    if (paired && !syncs) linked += " · " + "playguard/pairing/dns_blocked"_i18n;
    ui::set_detail(companion, linked);
    ui::tile_tone(companion, s.pairing_active_ok && paired && syncs);

    const bool writable = !app::read_only();
    const bool has_pin  = s.pin_length_ok && s.pin_length > 0;
    const bool unlocked = s.temp_unlocked_ok && s.temp_unlocked;
    PtState timer;
    pctl_play_timer_query(&timer);
    using settings_rules::Setting;
    settings_rules::Facts facts;
    settings_facts::controls(facts, s);
    facts.timer       = timer.fw_supported;
    facts.menu_locked = this->hbmenu_locked;
    ui::set_visible(console_lock_cell.getView(), settings_rules::applies(Setting::BlockAll, facts));
    console_lock_cell->setOn(facts.all_blocked, false);
    ui::set_visible(hbmenu_lock.getView(), settings_rules::applies(Setting::LockMenu, facts));
    ui::set_visible(companion.getView(), settings_rules::applies(Setting::PhoneApp, facts));
    // Read-only: the actions stay in sight, greyed (A says why).
    ui::set_visible(unlock.getView(), has_pin && !unlocked);
    for (aurore::DetailCell* c : { (aurore::DetailCell*)unlock.getView(), (aurore::DetailCell*)auto_relock.getView(),
                                 (aurore::DetailCell*)console_lock_cell.getView() })
        ui::show_writable(c, writable);
    auto_relock->setOn(config::get().auto_relock, false);
    ui::show_writable(del, writable, "cadran/coral", "cadran/text2");
    this->list.sync();
    if (unlocked) cadran::set_pill("playguard/cadran/pill/unlocked"_i18n, "unlock", cadran::Tone::WARN);
    else if (has_pin) cadran::set_pill("playguard/cadran/pill/pin_set"_i18n, "key");
    else if (s.pin_length_ok) cadran::set_pill("playguard/cadran/pill/pin_none"_i18n, "key", cadran::Tone::WARN);
    else cadran::set_pill("");
}

aurore::View* SecurityTab::create()
{
    return new SecurityTab();
}

// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "tab/protection_tab.hpp"
#include "action/switch2_writes.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>

#include "action/console_lock.hpp"
#include "action/hbmenu_lock.hpp"
#include "action/history_flow.hpp"
#include "action/notice_sources.hpp"
#include "action/notices.hpp"
#include "action/pairing_state.hpp"
#include "action/pt_flow.hpp"
#include "action/settings_facts.hpp"
#include "activity/companion_activity.hpp"
#include "activity/forwarders_activity.hpp"
#include "activity/pin_activity.hpp"
#include "activity/protection_screens.hpp"
#include "app.hpp"
#include "tab/restrictions_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using settings_lines::Lines;
using settings_rules::Setting;

namespace
{
constexpr const char* CALM = "cadran/text2";
constexpr const char* TODO = "cadran/amber";
}   // namespace

ProtectionTab::ProtectionTab()
    : TabBase("xml/tab/protection.xml"), list(this), rows(this->list.content(), this->lines())
{
    this->enable_auto_refresh(5000);
    this->list.apply(this->rows.icons());
    ui::guard_switch(static_cast<aurore::BooleanCell*>(this->rows.cell("sc_console_lock")));
    // What the notification bell says is to do here, on its row.
    this->mark(this->rows.cell("sc_pin"), { "pin_missing", "pin_weak", "pin_lock_off" });
    this->mark(this->rows.cell("sc_console_lock"), { "console_lock_long" });
}

Lines ProtectionTab::lines()
{
    // What applies now is action/settings_rules' to say, from what refresh() read.
    const auto when = [this](Setting s) { return [this, s]() { return settings_rules::applies(s, this->facts); }; };
    const std::string na = "cadran/common/unavailable"_i18n;

    Line ages = settings_lines::opens("sc_ages", "shield", "playguard/restrictions/title"_i18n, [this, na]() {
        return this->st.safety_level_ok ? ui::level_name(this->st.safety_level) : na;
    }, []() {
        klog::info("tab", "protection: age restrictions opened");
        RestrictionsTab::open_screen();
    });
    ages.help = "playguard/help/restrictions";

    Line pin = settings_lines::opens("sc_pin", "key", "playguard/security/pin"_i18n, [this, na]() {
        if (!this->st.pin_length_ok) return na;
        // What the bell has to say about it (easy to guess, PlayGuard opens
        // without it) rather than a "Set" in amber.
        if (const std::string why = notice_sources::reason_of({ "pin_missing", "pin_weak", "pin_lock_off" }); !why.empty()) return why;
        // Not its length: it narrows a guess.
        return this->st.pin_length ? "playguard/dashboard/pin_set"_i18n : "playguard/common/not_set"_i18n;
    }, []() {
        klog::debug("tab", "protection: PIN screen opened");
        aurore::Application::pushActivity(new PinActivity());
    });
    pin.help = "playguard/help/pin";

    // Every day's limit at 0 (action/console_lock), the previous ones back
    // when it is turned off. The switch shows what is in force: it moves once
    // the change is confirmed and made.
    Line block = settings_lines::toggle("sc_console_lock", "stop", "playguard/console_lock/title"_i18n, []() { return console_lock::active(); }, [this](bool on) {
        PtState fresh;   // read again: the tab's is up to 5 s old
        pctl_play_timer_query(&fresh);
        klog::info("tab", "protection: block all games {} -> {} asked", console_lock::active(), on);
        console_lock::set(on, fresh, this->refresher());
    });
    block.help    = "playguard/help/console_lock";
    block.applies = when(Setting::BlockAll);

    // The homebrews on the HOME menu, and the homebrew menu's own lock, made
    // there after its checks. Without a PIN neither locks anything: no state.
    Line homebrews = settings_lines::opens("sc_homebrews", "home", "playguard/forwarders/title"_i18n, [this]() {
        if (this->hbmenu_locked) return "playguard/hbmenu/menu_locked"_i18n;
        return this->facts.no_pin ? std::string() : "playguard/hbmenu/menu_open"_i18n;
    }, [this]() {
        klog::debug("tab", "protection: protected homebrew opened (menu locked {})", this->hbmenu_locked);
        if (!app::read_only() && switch2_writes::refuse()) return;
        aurore::Application::pushActivity(new ForwardersActivity());
    });
    homebrews.help = "playguard/help/homebrew_menu";
    homebrews.applies = []() { return settings_facts::on_this_model(settings_rules::Setting::Homebrews); };   // Atmosphère's, none there

    // While linked, the phone app's next sync overwrites what is set here.
    Line phone = settings_lines::opens("sc_companion", "phone", "playguard/pairing/tile"_i18n, [this, na]() {
        if (!this->st.pairing_active_ok) return na;
        std::string linked = this->st.pairing_active ? "cadran/common/yes"_i18n : "cadran/common/no"_i18n;
        if (this->st.pairing_active && !pairing_state::syncs(this->st)) linked += " · " + "playguard/pairing/dns_blocked"_i18n;
        return linked;
    }, []() {
        klog::debug("tab", "protection: companion screen opened");
        aurore::Application::pushActivity(new CompanionActivity());
    });
    phone.help    = settings_facts::on_this_model(Setting::UnlinkPhone) ? "playguard/help/phone_app" : "playguard/help/phone_app_switch2";
    phone.applies = when(Setting::PhoneApp);

    Line unlock = settings_lines::value("sc_unlock", "unlock", "playguard/security/unlock"_i18n, {}, [this](std::function<void()>) { this->unlock_now(); });
    unlock.help    = "playguard/help/unlock";
    unlock.applies = [this]() { return this->facts.pin_known && !(this->st.temp_unlocked_ok && this->st.temp_unlocked); };

    // Parental controls left off after a change: the one thing behind it that must be seen from here.
    Line advanced = settings_lines::opens("sc_advanced", "settings", "playguard/play_timer/section_advanced"_i18n, []() {
        return config::get().auto_relock ? std::string() : "playguard/security/stays_off"_i18n;
    }, []() { aurore::Application::pushActivity(new ProtectionScreen(ProtectionScreen::Kind::ADVANCED)); });

    return { ages, pin, block, homebrews, phone, unlock, advanced };
}

void ProtectionTab::unlock_now()
{
    if (ui::refuse_read_only()) {
        klog::info("tab", "protection: temporary unlock refused (read-only)");
        return;
    }
    klog::info("tab", "protection: temporary unlock asked, confirmation shown");
    ui::confirm("playguard/security/unlock_body"_i18n, "playguard/security/unlock_confirm"_i18n, [this]() {
        Result rc = pt_flow::unlock_temporarily();
        if (R_SUCCEEDED(rc)) klog::info("tab", "protection: temporary unlock done");
        else klog::error("tab", "protection: temporary unlock failed, rc 0x{:x}", (unsigned)rc);
        if (R_SUCCEEDED(rc)) history_flow::record_event("unlock");
        else history_flow::record_failure("unlock", rc);
        ui::notify_result(rc, "playguard/security/unlocked"_i18n, "playguard/security/unlock_err"_i18n);
        this->refresh();
    });
}

void ProtectionTab::willAppear(bool resetState)
{
    this->hbmenu_locked = hbmenu_lock::locked();
    klog::debug("tab", "protection: homebrew menu locked {}", this->hbmenu_locked);
    TabBase::willAppear(resetState);
}

void ProtectionTab::refresh()
{
    perf::Timed timed("PIN refresh");   // the diagnostic report's timings
    PctlStatus& s = this->st;
    pctl_status_fetch(&s);
    ui::note_unlocked(s.temp_unlocked_ok, s.temp_unlocked);
    ui::note_restriction(s.restriction_enabled_ok, s.restriction_enabled);
    klog::verbose("tab", "protection: refresh (pin length {} ok {}, unlocked {} ok {}, paired {} ok {})", s.pin_length, s.pin_length_ok,
                  s.temp_unlocked, s.temp_unlocked_ok, s.pairing_active, s.pairing_active_ok);
    PtState timer;
    pctl_play_timer_query(&timer);
    this->facts = {};
    settings_facts::controls(this->facts, s);
    this->facts.timer       = timer.fw_supported;
    this->facts.menu_locked = this->hbmenu_locked;
    this->rows.refresh();

    // A value in amber when it needs the parent. A PIN that is set but flagged (easy to
    // guess, or PlayGuard opens without it) does: the bell's own reason is on the row.
    const bool pin_flagged = notices::count_of({ "pin_missing", "pin_weak", "pin_lock_off" }) > 0;
    const bool syncs = pairing_state::syncs(s);
    if (s.pairing_active_ok && s.pairing_active && !syncs) klog::warn("tab", "protection: companion linked but its sync is blocked (DNS)");
    const auto tone = [this](const char* row, bool todo) { this->rows.cell(row)->detail->setThemeColor("textColor", todo ? TODO : CALM); };
    tone("sc_pin", s.pin_length_ok && (!s.pin_length || pin_flagged));
    tone("sc_companion", syncs);
    tone("sc_advanced", !config::get().auto_relock);
    // Read-only: the actions stay in sight, greyed (A says why).
    const bool writable = !app::read_only();
    for (const char* row : { "sc_console_lock", "sc_unlock" }) ui::show_writable(this->rows.cell(row), writable);
    this->list.sync();

    if (s.temp_unlocked_ok && s.temp_unlocked) cadran::set_pill("");
    else if (this->facts.pin_known) cadran::set_pill("playguard/cadran/pill/pin_set"_i18n, "key");
    else if (s.pin_length_ok) cadran::set_pill("playguard/cadran/pill/pin_none"_i18n, "key", cadran::Tone::WARN);
    else cadran::set_pill("");
}

aurore::View* ProtectionTab::create()
{
    return new ProtectionTab();
}

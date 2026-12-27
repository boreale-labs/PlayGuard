// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "activity/protection_screens.hpp"
#include "action/switch2_writes.hpp"

#include <iterator>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/console_actions.hpp"
#include "action/forwarder_flow.hpp"
#include "action/history_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/pt_flow.hpp"
#include "action/session_pause.hpp"
#include "action/settings_facts.hpp"
#include "activity/forwarders_pickers.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using settings_lines::Lines;

namespace
{
using After = std::function<void()>;

const uint8_t AGES[] = { 0, 3, 4, 6, 7, 8, 10, 12, 13, 14, 15, 16, 17, 18 };

const char* id_of(ProtectionScreen::Kind kind)
{
    switch (kind) {
        case ProtectionScreen::Kind::ADVANCED: return "advanced";
        case ProtectionScreen::Kind::CUSTOM_LEVEL: return "custom level";
        case ProtectionScreen::Kind::HOMEBREW_RULES: break;
    }
    return "homebrew rules";
}
}   // namespace

Lines ProtectionScreen::advanced_lines()
{
    // After a change PlayGuard made with a temporary unlock: on at once, or offered.
    Line relock = settings_lines::toggle("pr_relock", "lock", "playguard/tools/auto_relock"_i18n, []() { return config::get().auto_relock; }, [](bool on) {
        // Off, the console stays unlocked after a change until somebody locks it.
        if (!on && !pin_lock::allow_change()) return ui::refuse(pin_lock::refusal_text());
        klog::info("tab", "protection: auto relock {} -> {}", config::get().auto_relock, on);
        config::get().auto_relock = on;
        ui::save_config();
    });
    relock.help = "playguard/help/auto_relock";
    // Grey once there is nothing left to delete, and it says so; not read, it
    // says that instead and stays usable.
    auto says = [this]() -> std::string {
        switch (this->erasable) {
            case settings_rules::Erasable::NOTHING: return "playguard/security/delete_nothing"_i18n;
            case settings_rules::Erasable::UNKNOWN: return "playguard/security/delete_unknown"_i18n;
            case settings_rules::Erasable::SOMETHING: break;
        }
        return {};
    };
    Line remove = settings_lines::value("pr_delete", "trash", "playguard/security/delete"_i18n, says, [this](After) {
        if (!app::read_only() && this->erasable == settings_rules::Erasable::NOTHING) {
            klog::info("tab", "protection: delete-all refused (nothing to delete)");
            return ui::refuse("playguard/security/delete_nothing_why"_i18n);
        }
        klog::info("tab", "protection: delete-all asked (read-only {})", app::read_only());
        console_actions::delete_all("", this->refresher());
    });
    remove.help = "playguard/help/delete_all";
    return { relock, remove };
}

Lines ProtectionScreen::custom_lines()
{
    Line age = settings_lines::value("rs_age", "calendar", "playguard/restrictions/age"_i18n, [this]() {
        return this->st.settings_ok ? ui::age_text(this->st.settings.rating_age) : "cadran/common/unavailable"_i18n;
    }, [this](After) { this->pick_age(); });
    age.help = "playguard/help/age";
    Line sns = settings_lines::toggle("rs_sns", "user", "playguard/restrictions/sns"_i18n, [this]() { return this->st.settings.sns_post_restriction; }, [this](bool on) {
        klog::info("tab", "restrictions: social posts restriction {} -> {}", this->st.settings.sns_post_restriction, on);
        PctlCustomSettings s = this->st.settings;
        s.sns_post_restriction = on;
        this->write_custom(s, on ? "" : "playguard/restrictions/confirm_sns_off"_i18n);
    });
    sns.help = "playguard/help/sns";
    Line comm = settings_lines::toggle("rs_comm", "phone", "playguard/restrictions/comm"_i18n, [this]() { return this->st.settings.free_communication_restriction; }, [this](bool on) {
        klog::info("tab", "restrictions: free communication restriction {} -> {}", this->st.settings.free_communication_restriction, on);
        PctlCustomSettings s = this->st.settings;
        s.free_communication_restriction = on;
        this->write_custom(s, on ? "" : "playguard/restrictions/confirm_comm_off"_i18n);
    });
    comm.help = "playguard/help/communication";
    return { age, sns, comm };
}

Lines ProtectionScreen::rules_lines()
{
    Line pause = settings_lines::value("fw_pause", "timer", "playguard/forwarders/pause_cell"_i18n, []() {
        const GatePauseRule rule = forwarder_flow::pause_rule();
        return forwarder_flow::pause_label(rule.tries, rule.minutes);
    }, [this](After) {
        if (!ui::refuse_read_only()) forwarders_pickers::pause(this->pickers, this->refresher());
    });
    pause.help = "playguard/help/refused_pins";
    Line wait = settings_lines::value("fw_wait", "bolt", "playguard/forwarders/wait_cell"_i18n, []() { return forwarder_flow::wait_label(forwarder_flow::launch_wait()); }, [this](After) {
        if (!ui::refuse_read_only()) forwarders_pickers::wait(this->pickers, this->refresher());
    });
    wait.help = "playguard/help/opening_screen";
    Line badge = settings_lines::value("fw_badge", "key", "playguard/forwarders/badge_cell"_i18n, []() { return forwarder_flow::badge_label(forwarder_flow::badge_style()); }, [this](After) {
        if (!ui::refuse_read_only()) forwarders_pickers::badge(this->pickers, this->refresher());
    });
    badge.help = "playguard/help/forwarder_badge";
    Line week = settings_lines::opens("fw_week", "calendar", "playguard/forwarders/week_cell"_i18n, {}, []() { forwarder_flow::show_week(); });
    week.help = "playguard/help/week_tries";
    return { pause, wait, badge, week };
}

void ProtectionScreen::onContentAvailable()
{
    klog::info("tab", "protection: screen '{}' opened", id_of(this->kind));
    std::string title;
    Lines       lines;
    switch (this->kind) {
        case Kind::ADVANCED:
            title = "playguard/play_timer/section_advanced"_i18n;
            lines = this->advanced_lines();
            break;
        case Kind::CUSTOM_LEVEL:
            title = "playguard/restrictions/section_custom"_i18n;
            lines = this->custom_lines();
            break;
        case Kind::HOMEBREW_RULES:
            title = "playguard/forwarders/rules"_i18n;
            lines = this->rules_lines();
            break;
    }
    if (auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView())) frame->setTitle(title);
    this->rows = std::make_unique<settings_rows::Rows>(root.getView(), std::move(lines));
    for (const char* id : { "pr_relock", "rs_sns", "rs_comm" })
        if (auto* cell = dynamic_cast<aurore::BooleanCell*>(this->rows->cell(id))) ui::guard_switch(cell);
    // Deleting everything: last, apart, in coral (as Play timer's "Remove the limit").
    aurore::DetailCell* remove = this->rows->cell("pr_delete");
    if (remove) remove->setMarginTop(24);
    cadran::List list(root, root);
    list.apply(this->rows->icons());
    if (cadran::Card* danger = remove ? list.card_of("pr_delete") : nullptr) danger->setAccent("cadran/coral_line");
    this->refresh();
    if (aurore::View* first = root->getDefaultFocus()) aurore::Application::giveFocus(first);
}

void ProtectionScreen::onResume()
{
    aurore::Activity::onResume();
    if (this->rows) this->refresh();
}

void ProtectionScreen::refresh()
{
    if (this->kind == Kind::CUSTOM_LEVEL) {
        pctl_status_fetch(&this->st);
        session_pause::shown_as_locked(&this->st, nullptr);   // the restrictions as they are for the child
    }
    if (this->kind == Kind::ADVANCED) {
        pctl_status_fetch(&this->st);
        PtState pt = {};
        pctl_play_timer_query(&pt);
        settings_rules::Facts facts;
        settings_facts::controls(facts, this->st);
        settings_facts::timer(facts, pt);
        this->erasable = settings_rules::erasable(facts);
        klog::debug("tab", "protection: delete-all has something to delete: {} (0 yes, 1 no, 2 not read)", (int)this->erasable);
    }
    klog::verbose("tab", "protection: screen '{}' refreshed", id_of(this->kind));
    this->rows->refresh();
    // Read-only: what writes stays in sight, greyed (A says why).
    const bool writable = !app::read_only();
    for (const char* id : { "pr_relock", "rs_age", "rs_sns", "rs_comm", "fw_pause", "fw_wait" })
        if (aurore::DetailCell* cell = this->rows->cell(id)) ui::show_writable(cell, writable && (this->kind != Kind::CUSTOM_LEVEL || this->st.settings_ok));
    if (aurore::DetailCell* cell = this->rows->cell("pr_delete")) ui::show_writable(cell, writable && this->erasable != settings_rules::Erasable::NOTHING, "cadran/coral", "cadran/text2");
}

void ProtectionScreen::pick_age()
{
    if (ui::refuse_read_only()) {
        klog::info("tab", "restrictions: age change refused (read-only)");
        return;
    }
    if (!this->st.settings_ok) return;   // not read: what would be written with it is not known
    const uint8_t now = this->st.settings.rating_age;
    klog::debug("tab", "restrictions: age picker opened (now {})", (int)now);
    std::vector<std::string> names;
    int selected = 0;
    for (size_t i = 0; i < std::size(AGES); i++) {
        names.push_back(ui::age_text(AGES[i]));
        if (AGES[i] == now) selected = (int)i;
    }
    ui::pick("playguard/restrictions/age"_i18n, names, selected, [this](int index) {
        PctlCustomSettings s = this->st.settings;
        const uint8_t before = s.rating_age;
        s.rating_age = AGES[index];
        // 0 is no limit: any other change from it is stricter.
        const bool looser = before != 0 && (s.rating_age == 0 || s.rating_age > before);
        klog::info("tab", "restrictions: age picked {} -> {} (looser {})", (int)before, (int)s.rating_age, looser);
        this->write_custom(s, looser ? aurore::getStr("playguard/restrictions/confirm_age", ui::age_text(s.rating_age)) : "");
    });
}

void ProtectionScreen::write_custom(const PctlCustomSettings& s, const std::string& loosens)
{
    if (!this->st.settings_ok) return;
    klog::debug("tab", "restrictions: custom write asked (loosens {}, age {}, sns {}, comm {})", !loosens.empty(), (int)s.rating_age,
                s.sns_post_restriction, s.free_communication_restriction);
    if (loosens.empty()) this->apply_custom(s);
    else ui::confirm(pt_flow::with_link_note(loosens, &this->st), "playguard/play_timer/confirm_set"_i18n, [this, s]() { this->apply_custom(s); }, this->refresher());
}

void ProtectionScreen::apply_custom(const PctlCustomSettings& s)
{
    const std::vector<int> before = history_flow::custom_values(this->st.settings);
    const Result rc = switch2_writes::set_custom_settings(&s);
    if (R_FAILED(rc)) {
        klog::error("tab", "restrictions: custom settings write failed, rc 0x{:x}", (unsigned)rc);
        history_flow::record_failure("custom", rc, before, history_flow::custom_values(s));
    } else {
        klog::info("tab", "restrictions: custom settings written");
        history_flow::record_values("custom", before, history_flow::custom_values(s));
    }
    ui::notify_result(rc, "playguard/restrictions/saved"_i18n, "playguard/restrictions/save_err"_i18n);
    this->refresh();   // re-reads, so a refused change flips the switch back
}

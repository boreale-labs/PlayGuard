// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/firmware_gate_activity.hpp"

#include "action/pt_flow.hpp"
#include "action/update_flow.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/update.hpp"
#include "util/klog.hpp"
#include "core/sys_platform.h"

using namespace aurore::literals;

void FirmwareGateActivity::onContentAvailable()
{
    klog::debug("firmware_gate", "FirmwareGateActivity: opened");
    const std::string fw = fw_gate::firmware();
    for (aurore::Label* l : { headline.getView(), body.getView(), status.getView(), reports_title.getView(), reports.getView(), note.getView() })
        l->setSingleLine(false);
    headline->setText(aurore::getStr("playguard/fw_gate/headline", fw));
    body->setText(aurore::getStr("playguard/fw_gate/body", app::version(), fw_gate::tested_max()));
    reports_title->setText(aurore::getStr("playguard/fw_gate/reports_title", fw));

    // What others say of this firmware on this model, asked beside the update
    // check: neither waits for the other, and the choices are there at once.
    const std::string console = sys_platform_get_is_switch2() ? "switch2" : "switch";
    auto shown = ui::guarded(this->alive, [this, fw](const console_reports::Answer& answer) {
        if (!this->chosen) this->show_reports(answer, fw);
    });
    ui::in_background("console reports", [console, fw, shown]() {
        const console_reports::Answer answer = console_reports::fetch(console, fw);
        aurore::sync([shown, answer]() { shown(answer); });
    });

    // Shown once the check finds a newer release.
    update->setText(update_flow::update_label());
    update->registerClickAction([](aurore::View*) {
        klog::debug("firmware_gate", "tap: update");
        update_flow::update_now();
        return true;
    });
    ui::set_visible(update.getView(), false);

    read_only->registerClickAction([this](aurore::View*) {
        klog::debug("firmware_gate", "tap: read_only");
        this->choose(fw_gate::Choice::ReadOnly);
        return true;
    });
    probe->registerClickAction([this](aurore::View*) {
        klog::debug("firmware_gate", "tap: probe");
        this->choose(fw_gate::Choice::Probe);
        return true;
    });
    risk->registerClickAction([this](aurore::View*) {
        klog::debug("firmware_gate", "tap: risk");
        ui::confirm_danger(aurore::getStr("playguard/fw_gate/risk_body", fw_gate::firmware()),
                           "playguard/fw_gate/risk_confirm"_i18n, [this]() { this->choose(fw_gate::Choice::Risk); });
        return true;
    });
    remember->init("playguard/fw_gate/remember"_i18n, false, [](bool) {});
    quit->registerClickAction([](aurore::View*) {
        klog::debug("firmware_gate", "tap: quit");
        aurore::Application::quit();
        return true;
    });

    // B continues read-only, the safe choice (nothing is remembered unless ticked).
    this->getContentView()->registerAction("playguard/fw_gate/read_only_short"_i18n, aurore::BUTTON_B, [this](aurore::View*) {
        this->choose(fw_gate::Choice::ReadOnly);
        return true;
    });

    update_flow::check_once(ui::guarded(this->alive, [this, fw](const update_flow::Offer& o) {
        if (this->chosen) return;
        const update::Result& r = o.result;
        this->status->setText(update_flow::status_text(r, fw));
        const bool newer = r.verdict == update::Verdict::UpdateSupports || r.verdict == update::Verdict::UpdateNoSupport;
        this->update->setDetailText(newer ? r.latest.version : "");
        ui::set_visible(this->update.getView(), newer);
        // Not from under the "risk" confirmation: its buttons keep the focus.
        if (r.verdict == update::Verdict::UpdateSupports && ui::has_focus(this))
            aurore::Application::giveFocus(this->update.getView());
    }));
}

void FirmwareGateActivity::show_reports(const console_reports::Answer& answer, const std::string& firmware)
{
    using console_reports::Status;
    const console_reports::Tally& t = answer.tally;
    const bool found = answer.status == Status::Found;
    switch (answer.status) {
        case Status::Found: {
            // A count of zero stays grey, so what was reported stands out.
            const auto count = [](aurore::Label* label, int n, const char* tone) {
                label->setText(std::to_string(n));
                label->setThemeColor("textColor", n > 0 ? tone : "cadran/text3");
            };
            count(this->n_changed.getView(), t.changed, "cadran/teal");
            count(this->n_works.getView(), t.works, "cadran/text");
            count(this->n_partly.getView(), t.partly, "cadran/amber");
            count(this->n_fails.getView(), t.fails, "cadran/coral");
            break;
        }
        case Status::None: this->reports->setText(aurore::getStr("playguard/fw_gate/reports_none", firmware)); break;
        case Status::Unreadable: this->reports->setText("playguard/fw_gate/reports_unreadable"_i18n); break;
        case Status::Offline: this->reports->setText("playguard/fw_gate/reports_offline"_i18n); break;
    }
    ui::set_visible(this->reports.getView(), !found);
    ui::set_visible(this->tiles.getView(), found);
    klog::debug("firmware_gate", "reports line shown: status {}, {} report(s)", (int)answer.status, t.total());
}

void FirmwareGateActivity::choose(fw_gate::Choice choice)
{
    if (this->chosen) return;   // a second press while the screen fades out
    this->chosen = true;
    klog::info("fw_gate", "firmware gate: choice {} (remember {})", (int)choice, this->remember->isOn());
    fw_gate::apply(choice, this->remember->isOn());
    aurore::Application::popActivity(aurore::TransitionAnimation::FADE, [choice]() {
        ui::on_mode_changed();
        if (choice == fw_gate::Choice::Risk) {
            // Writable now: what start-up skipped in read-only mode.
            pt_flow::relock_if_interrupted();
            pt_flow::offer_extra_time_restore();
            pt_flow::keep_end_signalled();
        }
    });
}

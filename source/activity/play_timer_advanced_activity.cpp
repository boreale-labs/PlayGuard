// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "activity/play_timer_advanced_activity.hpp"

#include "action/pt_flow.hpp"
#include "app.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/diagnostics.hpp"
#include "util/klog.hpp"
#include "view/setting_help.hpp"

using namespace aurore::literals;

void PlayTimerAdvancedActivity::onContentAvailable()
{
    klog::debug("play_timer_advanced", "PlayTimerAdvancedActivity: opened");

    // Only PlayGuard's own setting: also changed in read-only mode.
    show->init("playguard/tools/advanced"_i18n, config::get().advanced, [this](bool on) {
        config::get().advanced = on;
        ui::save_config();
        this->refresh();
    });

    setting_help::attach(show.getView(), "playguard/help/advanced");

    ui::guard_switch(alarm);
    alarm->init("playguard/play_timer/alarm"_i18n, true, [this](bool on) {
        // The switch shows the console's value until the change is made
        // (after a confirmation, and the unlock when the timer counts down).
        this->alarm->setOn(!on, false);
        pt_flow::set_alarm(on, "", [this]() { this->refresh(); });
    });
    pause->registerClickAction([this](aurore::View*) {
        klog::debug("play_timer_advanced", "tap: pause");
        pt_flow::set_countdown(false, [this]() { this->refresh(); });
        return true;
    });
    resume->registerClickAction([this](aurore::View*) {
        klog::debug("play_timer_advanced", "tap: resume");
        pt_flow::set_countdown(true, [this]() { this->refresh(); });
        return true;
    });
    diag->registerClickAction([](aurore::View*) {
        klog::debug("play_timer_advanced", "tap: diag");
        std::string err;
        const std::string path = diagnostic::save(diagnostic::current_report(), &err);
        if (path.empty()) ui::error(kit_text::str("toast/diag_err"), err);
        else ui::notify(kit_text::str("toast/diag_saved", path));
        return true;
    });
    this->refresh();
}

void PlayTimerAdvancedActivity::refresh()
{
    klog::verbose("play_timer_advanced", "PlayTimerAdvancedActivity: refresh");
    pctl_play_timer_query(&this->pt);
    const bool shown    = config::get().advanced;
    const bool writable = this->pt.fw_supported && !app::read_only();
    show->setOn(shown, false);
    for (aurore::View* v : { (aurore::View*)pause.getView(), (aurore::View*)resume.getView() })
        ui::set_visible(v, shown);
    // Only warning when the time is up: the alarm is all that says so, no
    // switch to turn it off (it stays while off, to turn it on).
    const bool stays = pt_flow::alarm_must_stay(this->pt);
    const bool off   = this->pt.alarm_disabled_valid && this->pt.alarm_disabled;
    ui::set_visible(alarm.getView(), shown && (!stays || off));
    ui::set_text(note, "playguard/play_timer/advanced_note"_i18n +
                           (shown && stays ? "\n\n" + "playguard/play_timer/alarm_stays_on"_i18n : ""));
    ui::set_visible(diag.getView(), app::dev_mode());
    if (this->pt.alarm_disabled_valid) alarm->setOn(!this->pt.alarm_disabled, false);
    ui::show_writable(alarm, writable);
    ui::show_writable(pause, writable);
    ui::show_writable(resume, writable);
}

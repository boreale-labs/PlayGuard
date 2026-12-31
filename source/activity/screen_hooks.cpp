// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/screen_hooks.hpp"

#include <dirent.h>
#include <sys/stat.h>

#include <aurore.hpp>

#include <string>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/cadran_modal.hpp>
#include <aurore/cadran/ui/hooks.hpp>
#include <aurore/cadran/ui/prefs.hpp>

#include "action/component_flow.hpp"
#include "action/switch2_agent.hpp"
#include "action/works_with_flow.hpp"
#include "action/components_setup.hpp"
#include "action/fw_gate.hpp"
#include "action/ha_update_flow.hpp"
#include "action/hbmenu_lock.hpp"
#include "action/pin_lock.hpp"
#include "action/sys_update_flow.hpp"
#include "action/aurore_hooks_flow.hpp"
#include "action/frame_stats_flow.hpp"
#include "action/notice_sources.hpp"
#include "action/pt_log_flow.hpp"
#include "action/shared_look.hpp"
#include "action/start_path.hpp"
#include "action/sync_flow.hpp"
#include "action/upload_flow.hpp"
#include "activity/firmware_gate_activity.hpp"
#include "activity/linked_apps_activity.hpp"
#include "activity/lock_activity.hpp"
#include "activity/main_activity.hpp"
#include "tab/dev_tab.hpp"
#include "util/sync_files.hpp"
#include "app.hpp"
#include "core/sim_env.h"
#include "core/sysinfo.h"
#include "tab/tab_base.hpp"
#include "ui/app_hooks.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "bl_cache.h"
#include "util/paths.hpp"
#include "util/pt_upload.hpp"
#include "util/sync_files.hpp"
#ifndef __SWITCH__
#include "sim/sim_homebrew.hpp"
#endif
#include "view/title_state.hpp"

using namespace aurore::literals;

namespace
{
// PlayGuard's logo (branding/mark.svg), Cadran's mark in the header: the
// icon's shield in the aurora's colours (Aurore's teal to violet) around the
// night, the play sign inside.
void mark(NVGcontext* vg, float w, float h)
{
    nvgScale(vg, w / 256.0f, h / 256.0f);
    nvgTranslate(vg, 128, 130);
    nvgScale(vg, 1.3f, 1.3f);
    nvgTranslate(vg, -128, -130);
    nvgBeginPath(vg);
    nvgMoveTo(vg, 128, 42);
    nvgBezierTo(vg, 154, 54, 180, 60, 204, 60);
    nvgLineTo(vg, 204, 126);
    nvgBezierTo(vg, 204, 172, 174, 200, 128, 218);
    nvgBezierTo(vg, 82, 200, 52, 172, 52, 126);
    nvgLineTo(vg, 52, 60);
    nvgBezierTo(vg, 76, 60, 102, 54, 128, 42);
    nvgClosePath(vg);
    nvgFillColor(vg, nvgRGB(0x0E, 0x1A, 0x33));
    nvgFill(vg);
    nvgStrokeWidth(vg, 16);
    nvgLineJoin(vg, NVG_ROUND);
    nvgStrokePaint(vg, nvgLinearGradient(vg, 52, 42, 204, 218, nvgRGB(0x00, 0xFF, 0xCC), nvgRGB(0x8A, 0x5C, 0xFF)));
    nvgStroke(vg);
    nvgBeginPath(vg);
    nvgMoveTo(vg, 108, 98);
    nvgLineTo(vg, 156, 130);
    nvgLineTo(vg, 108, 162);
    nvgClosePath(vg);
    nvgFillColor(vg, nvgRGB(0xE8, 0xEE, 0xF7));
    nvgFill(vg);
    nvgStrokeWidth(vg, 10);
    nvgStrokeColor(vg, nvgRGB(0xE8, 0xEE, 0xF7));
    nvgStroke(vg);
}

// The header's pill over every screen: PlayGuard's own pause while the
// parent is in it (said calmly, as a state of the tab would be: it ends by
// itself), parental controls unlocked, then read-only; a tap goes where that
// is undone, or says why (view/title_state).
bool pill(cadran::PillMode& mode)
{
    using Kind = TitleState::Kind;
    const bool paused = ui::known_paused();
    const bool unlocked = ui::known_unlocked() && !paused;
    Kind kind;
    if (paused) {
        mode.text = "playguard/cadran/pill/paused"_i18n;
        mode.icon = "pause";
        mode.tone = cadran::Tone::OK;
        kind = Kind::PAUSED;
    } else if (unlocked && !app::read_only()) {
        // No words: the icon beside the bell says it (view/parental_mark),
        // and what the tab asked to say would be wrong.
        mode.text = "";
        return true;
    } else if (app::read_only()) {
        mode.text = "cadran/pill/read_only"_i18n;
        mode.icon = "pencil-off";
        kind = Kind::READ_ONLY;
    } else {
        return false;
    }
    mode.on_tap = [kind]() { TitleState::open(kind); };
    return true;
}

// The look PlayGuard shares with the other Boréale homebrews (config
// look_shared): its words, as config::sanitize keeps them.
shared_look::Look look_of(const config::Config& c)
{
    return { c.look.language, c.look.theme, c.look.text_size, c.look.effects };
}

bool look_ok(const std::string& key, const std::string& value)
{
    config::Config c = config::get();
    std::string*   field = key == "language" ? &c.look.language
                         : key == "theme"    ? &c.look.theme
                         : key == "text_size" ? &c.look.text_size
                         : key == "effects"   ? &c.look.effects
                                              : nullptr;
    if (!field) return false;
    *field = value;
    config::sanitize(c);
    return *field == value;
}

void write_shared(const std::string& text)
{
    std::string error;
    const std::string file = shared_look::file(paths::sd_root());
    if (text.empty()) return;
    if (!paths::ensure_dir(file.substr(0, file.rfind('/'))) || !paths::atomic_write(file, text, &error))
        aurore::Logger::warning("shared look: {} not written: {}", file, error);
}

// At start: the shared look's values replace PlayGuard's, before the first
// screen is drawn.
void follow_shared_look()
{
    config::Config& c = config::get();
    if (!c.look_shared) return;
    std::string text;
    paths::read_file(shared_look::file(paths::sd_root()), text);
    shared_look::Look look = look_of(c);
    write_shared(shared_look::follow(text, look, look_ok));
    c.look.language = look.language;
    c.look.theme = look.theme;
    c.look.text_size = look.text_size;
    c.look.effects = look.effects;
}

// After a change saved: the others take it at their next start.
void share_look()
{
    const config::Config& c = config::get();
    if (!c.look_shared) return;
    std::string text;
    paths::read_file(shared_look::file(paths::sd_root()), text);
    write_shared(shared_look::publish(text, look_of(c)));
}

// The screen names of the main screen's tabs, and their sidebar positions.
const std::pair<const char*, int> TABS[] = {
    { "tab/dashboard", ui::tab::dashboard },       { "tab/activity", ui::tab::activity },
    { "tab/play_timer", ui::tab::play_timer },     { "tab/protection", ui::tab::protection },
    { "tab/console", ui::tab::console },           { "tab/connections", ui::tab::connections },
    { "tab/backups", ui::tab::backups },           { "tab/preferences", ui::tab::preferences },
    { "tab/about", ui::tab::about },
    { "home", ui::tab::home },   // the main screen in tiles
};
}   // namespace

void install_screen_hooks()
{
    // The kit's linked apps: every agreement given or taken back asks the
    // parent's code; its agent is a sysmodule, a kaiHEN plugin on a Switch 2.
    LinkedAppsActivity::Hooks& apps = LinkedAppsActivity::hooks();
    apps.allowed = []() {
        if (pin_lock::confirm()) return true;
        klog::info("link", "linked apps: change refused: no PIN");
        ui::refuse(pin_lock::refusal_text());
        return false;
    };
    apps.open_agent = []() {
        if (app::switch2()) return switch2_agent::open();
        component_flow::open(component_flow::agent_entry().component.id);
    };
    works_with_flow::set_app({ .integration = []() { return !ha_update_flow::installed().empty(); } });

    ui::hooks::Hooks& h = ui::hooks::get();

    h.is_main = [](aurore::Activity* a) { return dynamic_cast<MainActivity*>(a) != nullptr; };
    h.open_tab = [](aurore::Activity* main, int position, const std::string& row) {
        static_cast<MainActivity*>(main)->open_tab(position, row);
    };
    h.update_title = [](aurore::Activity* main) { static_cast<MainActivity*>(main)->update_title(); };
    h.push_main = [](int position, const std::string& row) {
        auto* main = new MainActivity();
        aurore::Application::pushActivity(main, aurore::TransitionAnimation::NONE);
        main->open_tab(position, row);
    };

    h.refresh_shown = []() {
        TabBase::refresh_shown();
        MainActivity::refresh_home();
    };
    h.shown_screen = []() { return MainActivity::home_on_top() || start_path::running() ? std::string("home") : TabBase::shown_screen(); };
    h.main_screen = []() { return TabBase::main_screen(); };
    h.is_tab = [](aurore::View* v) { return dynamic_cast<TabBase*>(v) != nullptr; };
    h.tab_position = [](const std::string& screen) {
        for (const auto& [name, position] : TABS)
            if (screen == name) return position;
        return -1;
    };
    h.settings_tab = []() { return ui::tab::preferences; };
    // By position, main.xml's order: a separator has none.
    h.rail_icons = []() {
        std::vector<std::string> icons;
        for (int position = 0; position <= ui::tab::about; position++) icons.push_back(ui::tab::icon(position));
        return icons;
    };
    // The lines of PlayGuard's own screens that Cadran dresses, and their icons.
    h.screen_icons = []() {
        return std::vector<std::pair<const char*, const char*>>{
            // First steps
            { "ob_pin", "key" }, { "ob_limit", "timer" }, { "ob_clock", "globe" }, { "ob_unlink", "phone" },
            { "ob_alarm", "bell" }, { "ob_protect", "lock" }, { "ob_at_start", "sparkle" }, { "ob_close", "check" },
            // A firmware not checked yet
            { "fg_update", "download" }, { "fg_read_only", "eye" }, { "fg_probe", "tools" }, { "fg_risk", "alert" },
            { "fg_remember", "save" }, { "fg_quit", "stop" },
            // Recovery
            { "rc_reset_pin", "key" }, { "rc_delete", "trash" }, { "rc_continue", "chevron-right" },
            // A game
            { "ga_today", "today" }, { "ga_week", "calendar" }, { "ga_total", "history" },
            { "ga_launches", "gamepad" }, { "ga_first", "flag" }, { "ga_last", "timer" }, { "ga_rating", "shield" },
            { "ga_sessions", "list" }, { "gss_sessions", "list" }, { "gss_longest", "timer" },
            { "ga_owner", "user" }, { "ga_rename", "pencil" }, { "ga_restore", "restore" },
            { "ga_picture", "sparkle" }, { "ga_picture_restore", "restore" },
        };
    };

    h.send_report = []() { upload_flow::choose(); };

    // PlayGuard itself, for the header: its version and commit, its logo,
    // its pill's states, the console's clock, a tab's name.
    h.version = []() { return app::display_version(); };
    h.commit = []() { return app::badge_commit(); };
    h.is_release = []() { return app::is_release(); };
    h.read_only = []() { return app::read_only(); };
    h.pill = pill;
    h.today = []() { return ui::today_date(); };
    h.mark = mark;
    h.tab_title = [](const std::string& screen) {
        return screen.starts_with("tab/") ? aurore::getStr("playguard/tabs/" + screen.substr(4)) : std::string();
    };
    // The look's preferences live in config.json, and in the look the
    // Boréale homebrews share while Preferences says so (action/shared_look);
    // the simulators' flags are PLAYGUARD_SIM_* (core/sim_env.h).
    h.save_prefs = []() {
        const bool saved = ui::save_config();
        share_look();
        return saved;
    };
    // Preferences › Palette lists the themes PlayGuard comes with first (the kit's looks/landscape),
    // then Aurore's presets and the user's theme files.
    h.app_themes_dir = []() { return std::string("@res/themes"); };
    h.themes_dir = []() { return paths::themes_dir(); };
    h.env_flag = [](const char* name) { return sim_env_flag((std::string("PLAYGUARD_SIM_") + name).c_str()); };
    follow_shared_look();
    ui::use_prefs(config::get().look);

    // The notes PlayGuard adds to its dialogs, drawn small at the bottom with
    // their icon: the linked phone app and its help before unlinking, what
    // the DNS's blocking changes, the unlock, a game about to be suspended.
    cadran::add_note("playguard/pairing/note", "phone");
    cadran::add_note("playguard/pairing/decode_note", "code");
    cadran::add_note("playguard/cadran/today/dns_sync_note", "phone");
    cadran::add_note("playguard/cadran/today/dns_time_note", "globe");
    cadran::add_note("playguard/play_timer/gate/body", "unlock");
    cadran::add_note("playguard/cadran/dialog/unlock_short", "unlock");
    cadran::add_note("playguard/play_timer/suspend_warning", "alert", true);

    // What PlayGuard's own ui/ and view/ ask (ui/app_hooks.hpp).
    ui::app_hooks::Hooks& a = ui::app_hooks::get();
    a.open_firmware_screen = []() { aurore::Application::pushActivity(new FirmwareGateActivity()); };
    // The hook is boreale-kit's name for "the screen of the developer switches".
    a.make_dev_tab = []() -> aurore::View* { return new DevTab(); };
    a.note_write = [](const char* what, bool ok) { notice_sources::note_write(what, ok); };
    a.lock_screen_up = []() {
        for (aurore::Activity* act : aurore::Application::getActivitiesStack())
            if (dynamic_cast<LockActivity*>(act)) return true;
        return false;
    };
    a.error_key = [](const std::string& key) -> std::string {
        // Read-only for a firmware not checked yet: the firmware screen turns
        // it off, not the developer switch.
        return key == "read_only" && fw_gate::needed() ? "read_only_fw" : "";
    };
    a.may_replace_self = [](bool hand_over) {
        if (hand_over) return pin_lock::before_handing_over(hbmenu_lock::locked());
        // Replacing PlayGuard can undo everything it guards: the PIN is asked
        // whenever one is set, whatever Protect PlayGuard with the PIN says
        // (unless it was entered since PlayGuard opened).
        if (pin_lock::confirm()) return true;
        ui::refuse(pin_lock::refusal_text());
        return false;
    };
    a.also_check = []() {
        sys_update_flow::check_now();   // Atmosphère, hekate, firmware: in the notification bell
        ha_update_flow::check_now();    // the Home Assistant integration, once known: there too
    };
    a.also_at_start = []() {
        sys_update_flow::at_start();
        ha_update_flow::at_start();
        if (app::switch2()) return;     // no module to offer there
        components_setup::install();
        component_flow::at_start();     // the agent, the recovery module: there too
    };
    a.report_files = []() -> std::function<ui::app_hooks::Hooks::ReportFiles()> {
        // The recorder's file only while it records: the developer is after it.
        const bool pt_log = config::get().pt_log;
        return [pt_log]() { return pt_upload::debug_files(pt_log); };
    };
    // The shared icon cache (boreale-link's bl_cache, config/boreale/cache/icons):
    // what the diagnostic report's "caches" section counts, in developer mode.
    a.icon_cache_stats = [](uint64_t* files, uint64_t* bytes) {
        std::string dir = paths::sd_root();
        if (dir.empty()) return false;
        if (dir.back() != '/') dir += '/';
        dir += BL_CACHE_ICONS_DIR;
        DIR* d = opendir(dir.c_str());
        if (!d) return false;
        *files = 0;
        *bytes = 0;
        while (const dirent* e = readdir(d)) {
            if (e->d_name[0] == '.') continue;
            struct stat st;
            if (stat((dir + "/" + e->d_name).c_str(), &st) != 0 || !S_ISREG(st.st_mode)) continue;
            (*files)++;
            *bytes += (uint64_t)st.st_size;
        }
        closedir(d);
        return true;
    };
    // The journal screen (boreale-kit): the agent's file and what it answers over IPC,
    // the settings written into agent.conf, and the table export of the lines shown.
    a.agent_log_file = []() { return sync_files::agent_log_file(); };
    a.agent_log_lines = []() { return sync_flow::log_lines(); };
    a.save_agent_log = [](const std::string& level, int max_kb, int keep_files, bool* changed, std::string* error) {
        return sync_files::save_agent_log(level, max_kb, keep_files, changed, error);
    };
    a.save_agent_ntp = [](const std::string& host, bool* changed, std::string* error) {
        return sync_files::save_agent_ntp(host, changed, error);
    };
#ifndef __SWITCH__
    // The simulated SD card's files first (PLAYGUARD_SIM_FORWARDERS puts the
    // patches forwarders need there).
    a.before_patch_report = []() {
        if (sim_env_flag("PLAYGUARD_SIM_FORWARDERS")) sim_homebrew::seed(paths::sd_root());
    };
#endif
    a.mode_changed = []() {
        pt_log_flow::apply();
        frame_stats_flow::apply();
        aurore_hooks_flow::apply();
        sync_flow::changed();   // read-only mode is in the remote link's state
        SysInfo si;             // and in what the agent may do
        sysinfo_get(&si);
        char fw[16];
        sysinfo_version_string(si.hos_version, fw, sizeof(fw));
        sync_files::set_console(fw, app::read_only());
        sync_files::export_nro_state();
    };
}

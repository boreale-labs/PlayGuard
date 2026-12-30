// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/notice_sources.hpp"
#include "core/fw_policy.h"
#include "util/validated_fw.hpp"
#include <algorithm>
#include <aurore.hpp>
#include <chrono>
#include <cstdio>
#include <format>
#include <iterator>
#include <utility>
#include <sys/statvfs.h>
#include <aurore/cadran/util/text.hpp>
#include "action/agent_watch.hpp"
#include "action/backup_flow.hpp"
#include "action/clock_flow.hpp"
#include "action/companion_flow.hpp"
#include "action/component_flow.hpp"
#include "action/console_actions.hpp"
#include "action/game_rename.hpp"
#include "action/maintenance_flow.hpp"
#include "action/nintendo_dns.hpp"
#include "action/notice_rules.hpp"
#include "action/notices.hpp"
#include "action/outside_watch.hpp"
#include "action/pairing_state.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/pt_flow.hpp"
#include "action/session_pause.hpp"
#include "action/sys_update_flow.hpp"
#include "action/upload_flow.hpp"
#include "activity/companion_activity.hpp"
#include "activity/console_screens.hpp"
#include "activity/onboarding_activity.hpp"
#include "activity/pin_activity.hpp"
#include "app.hpp"
#include "core/sim_env.h"
#include "tab/clock_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/activity_summary.hpp"
#include "util/backup.hpp"
#include "util/config.hpp"
#include "util/log_files.hpp"
#include "util/paths.hpp"
using namespace aurore::literals;

namespace notice_sources
{
using notices::Level;
using notices::clear;
using notices::toggle;
using notices::toggle_or_resolve;

namespace
{
// The last readings refresh_status() was given, for the minute's sweep.
PctlStatus                            s_status{};
std::chrono::steady_clock::time_point s_status_at;
bool                                  s_status_known = false;

// "Open <tab>", the tab named as in the catalogs.
std::string open_label(const char* tab)
{
    return notices::open_label(aurore::getStr(std::string("playguard/tabs/") + tab));
}

// Free space on the SD card, bytes; false when it cannot be read. On the
// desktop build, PLAYGUARD_SIM_SD_FREE_MB only (the computer's disk says
// nothing about a console).
bool sd_free(uint64_t* bytes)
{
#ifndef __SWITCH__
    const long long mb = sim_env_int("PLAYGUARD_SIM_SD_FREE_MB", -1, 0, 1LL << 40);
    if (mb < 0) return false;
    *bytes = (uint64_t)mb << 20;
    return true;
#else
    struct statvfs st;
    if (statvfs(paths::sd_root().c_str(), &st) != 0) return false;
    *bytes = (uint64_t)st.f_bavail * st.f_frsize;
    return true;
#endif
}

// sd_free(), asked again at most once a minute, or after a backup written
// (sd_written()): Today refreshes every 5 s.
notice_rules::Every s_free_every(60 * 1000);

bool sd_free_kept(uint64_t* bytes)
{
    static bool     known = false;
    static uint64_t kept  = 0;
    const int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
                            std::chrono::steady_clock::now().time_since_epoch()).count();
    if (s_free_every.due(now)) {
        known = sd_free(&kept);
        s_free_every.taken(now);
    }
    *bytes = kept;
    return known;
}

// What leaves the parental controls open: no PIN, a temporary unlock,
// PlayGuard itself without its PIN, the phone app linked, the console lock
// left on.
void note_security(const PctlStatus& s, bool writable)
{
    // Nothing set up yet: no PIN, so nothing is protected.
    toggle(s.pin_length_ok && s.pin_length == 0, "pin_missing", Level::Action, "playguard/notices/pin_missing"_i18n,
           "playguard/notices/pin_missing_detail"_i18n, "playguard/onboarding/open"_i18n,
           []() { aurore::Application::pushActivity(new OnboardingActivity()); });

    // Unlocked temporarily: no limit at all until locked again. Not
    // PlayGuard's own pause while the parent is in it (it ends as it is left).
    const bool unlocked = s.temp_unlocked_ok && s.temp_unlocked && !session_pause::active();
    toggle(unlocked, "unlocked", Level::Action, "playguard/notices/unlocked"_i18n, "playguard/notices/unlocked_detail"_i18n,
           writable ? "playguard/security/banner_action"_i18n : "", []() {
               console_actions::relock("", []() {
                   sweep();
                   ui::refresh_shown_tab();
               });
           });

    // A linked phone app overwrites what is set here at its next sync (not
    // when Atmosphère's DNS blocks its server).
    toggle(pairing_state::syncs(s), "pairing", Level::Info, "playguard/notices/pairing"_i18n,
           "playguard/notices/pairing_detail"_i18n, notices::open_label("playguard/pairing/tile"_i18n),
           []() { aurore::Application::pushActivity(new CompanionActivity()); }, "linked");

    const auto& cfg = config::get();
    const bool has_pin = s.pin_length_ok && s.pin_length > 0;

    // A PIN on the console, but PlayGuard itself opens and changes without it.
    toggle_or_resolve(s.pin_length_ok, has_pin && cfg.pin_lock == "off", "pin_lock_off", Level::Action,
                      "playguard/notices/pin_lock_off"_i18n, "playguard/notices/pin_lock_off_detail"_i18n,
                      "playguard/notices/pin_lock_choose"_i18n, []() { pin_lock::choose([]() { sweep(); }); });

    // The console lock on for a week or more.
    toggle(notice_rules::console_lock_long(cfg.console_lock, cfg.console_lock_since, ui::today_date()),
           "console_lock_long", Level::Info, aurore::getStr("playguard/notices/console_lock_long", cfg.console_lock_since),
           "playguard/notices/console_lock_long_detail"_i18n, open_label("protection"),
           []() { open_tab(ui::tab::protection, "sc_console_lock"); }, cfg.console_lock_since);
}

// What the play timer counts on: its limits back to usual, its alarm, the
// changes seen outside PlayGuard, the network clock.
void note_timer(const PtState& pt, Result accuracy_rc, bool accurate, bool writable)
{
    // Extra time added on an earlier day still raises a limit: to do, the
    // child has more than usual. Or "No more play today" still lowers one
    // (the preference to put it back with no question off): only said, the
    // limit being stricter than usual protects the child no less.
    const bool raised = pt_flow::restore_lowers();
    toggle(pt_flow::restore_pending(pt), "extra_restore", raised ? Level::Action : Level::Info, pt_flow::restore_label(),
           raised ? "playguard/notices/extra_restore_detail"_i18n
                  : aurore::getStr("playguard/notices/stop_restore_detail", "playguard/dashboard/stop_title"_i18n),
           "playguard/dashboard/extra_restore"_i18n, []() {
               pt_flow::offer_extra_time_restore([]() {
                   sweep();
                   ui::refresh_shown_tab();
               }, true);
           }, config::get().extra_date + " " + std::to_string(config::get().extra_value));

    // The "Time's up" alarm off: nothing says when time is up. Read as on
    // (or the timer off): fixed, told again if it goes off again.
    const bool alarm_known = pt.fw_supported && pt.enabled_valid && (!pt.enabled || pt.alarm_disabled_valid);
    toggle_or_resolve(alarm_known, pt_flow::alarm_off(pt), "alarm_off", Level::Action, "playguard/notices/alarm_off"_i18n,
                      "playguard/notices/alarm_off_detail"_i18n,
                      writable ? "playguard/notices/alarm_on"_i18n : open_label("play_timer"), [writable]() {
                          if (writable) pt_flow::turn_alarm_on("notices", []() { sweep(); });
                          else open_tab(ui::tab::play_timer);
                      });

    // Changes seen outside PlayGuard today (Today says them too).
    const std::vector<std::string> outside = outside_watch::notice_lines();
    toggle(!outside.empty(), "outside", Level::Action, "playguard/notices/outside"_i18n, text::join(outside, "\n"),
           "playguard/dashboard/outside_dismiss"_i18n, []() {
               outside_watch::dismiss();
               clear("outside");
               ui::refresh_shown_tab();   // Today's notice goes too
           });

    // The network clock the play timer counts on.
    // (clock_check's measure at start-up is an entry of its own, clock_off.)
    if (R_SUCCEEDED(accuracy_rc))
        toggle(!accurate, "clock", Level::Action, "playguard/notices/clock"_i18n,
               nintendo_dns::time_blocked() ? "playguard/notices/clock_detail_dns"_i18n : "playguard/notices/clock_detail"_i18n,
               writable ? "playguard/notices/clock_fix"_i18n : open_label("clock"), [writable]() {
                   if (writable) clock_flow::guided([]() { sweep(); });
                   else ClockTab::open_screen();
               });
}

// The system: what Today shows in amber, and the other system's
// parental controls.
void note_system(const SysInfo& si)
{
    toggle(sysinfo_compat(&si) != SysCompat_Ok && !validated_fw::in_effect(), "compat", Level::Info, "playguard/notices/compat"_i18n,
           ui::fw_text(si) + " · " + ui::compat_text(si), open_label("console"), []() { console_screens::open_info("cn_compat"); },
           std::format("{} {}", si.hos_version, (int)sysinfo_compat(&si)));
    toggle(ui::serial_warning(si), "serial", Level::Info, "playguard/notices/serial"_i18n,
           "playguard/notices/serial_detail"_i18n, open_label("console"), []() { console_screens::open_info("cn_serial"); }, "shown");
    const patches::Report& report = ui::patch_report();
    bool warn = false;
    toggle(ui::patches_warning(report), "patches", Level::Action, "playguard/notices/patches"_i18n,
           ui::patches_text(report) + "\n" + ui::patches_note(report, si, &warn), open_label("console"),
           []() { console_screens::open_info("cn_patches"); });

    // The other system (sysMMC / emuMMC) has parental controls of its own.
    const std::string other = ui::other_storage_note(si);
    toggle(!other.empty(), "other_system", Level::Info, "playguard/notices/other_system"_i18n, other, open_label("console"),
           []() { console_screens::open_info("cn_storage"); }, sysinfo_storage(&si) == SysStorage_EmuMMC ? "sysMMC" : "emuMMC");
}

// The agent that was on the SD card and is not any more, though it was not
// removed here: Atmosphère's files extracted again, another tool.
void note_agent()
{
    if (component_flow::busy()) return;   // its file is being replaced
    auto& cfg = config::get();
    const agent_watch::Reading r = agent_watch::read(cfg.agent_seen, ui::today_date());
    if (r.seen != cfg.agent_seen) {
        cfg.agent_seen = r.seen;   // once a day while it is there
        ui::save_config();
    }
    // The day in the text: marked as read, it is told again if the agent
    // comes back and goes another time.
    toggle(r.gone, "agent_gone", Level::Info, "playguard/notices/agent_gone"_i18n,
           aurore::getStr("playguard/notices/agent_gone_detail", r.seen), open_label("connections"),
           []() { open_tab(ui::tab::connections, "bh_components"); }, r.seen);
}

// The SD card: the settings backups, its free space.
void note_storage()
{
    // No settings backup yet, or none for 30 days (listed once, then after
    // each backup saved: backup_flow).
    const std::vector<std::string>& backups = backup_flow::names();
    const std::string last = backups.empty() ? "" : notice_rules::backup_date(backups.front());
    toggle(notice_rules::backup_due(backups, ui::today_date()), "backup", Level::Info,
           backups.empty() ? "playguard/notices/backup_none"_i18n : aurore::getStr("playguard/notices/backup_old", last),
           "playguard/notices/backup_detail"_i18n, "playguard/notices/backup_now"_i18n, []() {
               backup_flow::save_now();
               sweep();
           }, last.empty() ? "none" : last);

    // The SD card nearly full: PlayGuard's own writes start failing.
    uint64_t free_b = 0;
    const bool free_known = sd_free_kept(&free_b);   // before the text below, which shows it
    toggle_or_resolve(free_known, notice_rules::sd_space_low(free_known, free_b), "sd_space", Level::Action,
                      "playguard/notices/sd_space"_i18n,
                      aurore::getStr("playguard/notices/sd_space_detail", (int)(free_b >> 20)));
}

// Who plays and how much: an account never seen before, the week's summary,
// the limit passed while the console only warns.
void note_play_data(const PtState& pt)
{
    // A user account never seen before (flagged in the Activity tab too).
    std::string who;
    const std::vector<std::string> accounts = outside_watch::new_account_lines(&who);
    toggle(!accounts.empty(), "new_account", Level::Info, "playguard/notices/new_account"_i18n, text::join(accounts, "\n"),
           open_label("activity"), []() { open_tab(ui::tab::activity); }, who);

    // The play data (read in the background for Today).
    const auto stats = play_data::latest("");
    if (!stats || !stats->windows_ok) return;
    // The week, once every 7 days until read.
    const auto& cfg = config::get();
    const activity_summary::Summary week = activity_summary::summarize(*stats, activity_summary::Week);
    if (notice_rules::week_due(week.known, week.total_s, cfg.summary_seen, ui::today_date())) {
        std::string detail = aurore::getStr("playguard/notices/week_detail", ui::fmt_duration(week.per_day_s));
        // Against the 7 days before, as on Activity.
        using activity_summary::Trend;
        const auto trend = activity_summary::week_trend(*stats);
        if (trend.known)
            detail += " " + (trend.trend == Trend::More   ? aurore::getStr("playguard/notices/week_more", ui::fmt_limit(trend.amount_min))
                             : trend.trend == Trend::Less ? aurore::getStr("playguard/notices/week_less", ui::fmt_limit(trend.amount_min))
                                                          : "playguard/notices/week_same"_i18n);
        if (week.top >= 0 && (stats->games[week.top].name[0] || !game_rename::chosen(stats->games[week.top].app_id, play_data::known_name(stats->games[week.top])).empty()))
            detail += "\n" + aurore::getStr("playguard/notices/week_top", play_data::game_name(stats->games[week.top]),
                                          ui::fmt_duration(week.top_s));
        notices::set("week", Level::Info, aurore::getStr("playguard/notices/week", ui::fmt_duration(week.total_s)), detail,
            open_label("activity"), []() {
                config::get().summary_seen = ui::today_date();
                ui::save_config();
                clear("week");
                open_tab(ui::tab::activity);
            }, notice_rules::week_print(cfg.summary_seen, ui::today_date()));
    } else {
        clear("week");
    }
    // The console only warning at the limit, and the limit passed on
    // several of the last 7 days.
    const int over = notice_rules::over_limit_days(pt, *stats);
    toggle(over >= 2, "over_limit", Level::Info, aurore::getStr("playguard/notices/over_limit", over),
           "playguard/notices/over_limit_detail"_i18n, open_label("play_timer"),
           []() { open_tab(ui::tab::play_timer); }, std::to_string(over));
}
}   // namespace

void start()
{
    notices::Setup setup;
    setup.rules = notice_rules::table();
    // Each tab counts its own entries to do on a badge: where to look, without opening the list.
    int n = 0;
    for (const char* tab : config::START_TABS) setup.tabs.push_back({ ui::tab::of(n++), tab });
    // Preferences › Notifications: the system's news, the play summaries, the reminders.
    setup.kind_shown = [](const std::string& kind) {
        const auto& cfg = config::get();
        if (kind == notice_rules::KIND_SYSTEM) return cfg.notices_system;
        if (kind == notice_rules::KIND_SUMMARY) return cfg.notices_summary;
        return kind != notice_rules::KIND_REMINDERS || cfg.notices_reminders;
    };
    // Ignoring something to do lowers the protection: the PIN first.
    setup.may_ignore = []() {
        if (pin_lock::confirm()) return true;
        ui::refuse(pin_lock::refusal_text());
        return false;
    };
    setup.refresh = []() {
        sweep();
        sys_update_flow::refresh_entries();
        maintenance_flow::say_again();
        companion_flow::say_again();
    };
    notices::start(std::move(setup));
}

std::string reason_of(const std::vector<std::string>& ids)
{
    const std::string id = notices::first_of(ids);
    return id.empty() ? "" : aurore::getStr("playguard/notices/short/" + id);
}

void refresh_status(const PctlStatus& s, const PtState& pt, const SysInfo& si, Result accuracy_rc, bool accurate)
{
    const bool writable = !app::read_only();
    s_status = s;
    s_status_at = std::chrono::steady_clock::now();
    s_status_known = true;
    ui::SameTime same;   // the date and the weekday of every entry below, read once

    // By topic; the bell lists them in its own order (notice_rules' table).
    note_security(s, writable);
    note_timer(pt, accuracy_rc, accurate, writable);
    note_system(si);
    note_agent();
    note_storage();
    note_play_data(pt);
}

void note_pin_strength(const PctlStatus& s)
{
    // Read once per start, and again when the PIN's length changes (a new PIN).
    static int checked_len = -1;
    if (!s.pin_length_ok) return;
    if ((int)s.pin_length == checked_len) return;
    bool weak = false;
    const bool known = s.pin_length > 0 && R_SUCCEEDED(pctl_pin_weak(&weak));
    // Marked checked only once the console has answered: a failed read is tried
    // again at the next scan, not taken for a PIN that is fine.
    if (s.pin_length == 0 || known) checked_len = (int)s.pin_length;
    else klog::debug("notices", "PIN strength not read: tried again at the next scan");
    // A PIN harder to guess, or none: fixed, told again if a weak one comes back.
    // Ignored, it stays ignored for a PIN of the same length (`print`, never the PIN).
    toggle_or_resolve(known || s.pin_length == 0, known && weak, "pin_weak", Level::Action, "playguard/notices/pin_weak"_i18n,
                      "playguard/notices/pin_weak_detail"_i18n, notices::open_label("playguard/security/pin"_i18n),
                      []() { aurore::Application::pushActivity(new PinActivity()); }, std::to_string(s.pin_length));
}

void note_timer_stalled(bool stalled)
{
    toggle(stalled, "not_counting", Level::Action, "playguard/notices/not_counting"_i18n,
           "playguard/play_timer/not_counting"_i18n, open_label("play_timer"), []() { open_tab(ui::tab::play_timer); });
}

StartScan scan_start(const std::string& crash_seen)
{
    StartScan out;
    const std::vector<std::string> crashes = log_files::list(paths::crashes_dir(), log_files::CRASH);
    if (!crashes.empty()) {
        out.newest = crashes.front();
        // The file's line: when, the version, what was thrown; only for a
        // crash that will be told about.
        if (out.newest != crash_seen && !crash_seen.empty()) {
            std::string text;
            if (paths::read_file(paths::crashes_dir() + "/" + out.newest, text)) out.crash_line = text.substr(0, text.find('\n'));
        }
    }
    aurore::Logger::debug("notices: start-up reading done ({} crash files, newest '{}')", crashes.size(), out.newest);
    return out;
}

void note_crash(const StartScan& found)
{
    if (found.newest.empty()) return;
    auto& cfg = config::get();
    const std::string newest = found.newest;
    if (newest == cfg.crash_seen) return;
    const bool first = cfg.crash_seen.empty();
    cfg.crash_seen = newest;
    ui::save_config();
    if (first) return;
    const std::string text = found.crash_line;
    notices::set("crash", Level::Info, "playguard/notices/crash"_i18n, text, "cadran/notices/send_report"_i18n, []() {
        notices::dismiss("crash");
        upload_flow::choose();
    }, newest);
}

void note_write(const char* what, bool ok, const std::string& error)
{
    const std::string id = std::string("sd_") + what;
    if (ok) {
        clear(id);
        return;
    }
    const std::string file = std::string(what) == "config" ? "config.json" : std::string(what) + ".json";
    notices::set(id, Level::Action, "playguard/notices/sd_write"_i18n,
        aurore::getStr("playguard/notices/sd_write_detail", file) + (error.empty() ? "" : " (" + error + ")"));
}

void sweep_if_stale()
{
    // Today read the same a moment ago (every 5 s while it is shown):
    // nothing new to ask the console.
    if (s_status_known && std::chrono::steady_clock::now() - s_status_at < std::chrono::seconds(10)) {
        note_pin_strength(s_status);
        return;
    }
    sweep();
}

void sweep()
{
    ui::SameTime same;
    PctlStatus s;
    PtState    pt;
    pctl_overview_fetch(&s, &pt);
    bool accurate = false;
    const Result accuracy_rc = time_network_accuracy(&accurate);
    SysInfo si;
    sysinfo_get(&si);
    outside_watch::observe(pt);
    refresh_status(s, pt, si, accuracy_rc, accurate);
    note_pin_strength(s);
}

void sd_written()
{
    s_free_every.forget();
}

void open_tab(int position, const std::string& row)
{
    ui::open_tab(position, row);
}

}   // namespace notice_sources

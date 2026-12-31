// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "action/settings_facts.hpp"
#include "ui/keys.hpp"
#include "tab/clock_tab.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <optional>
#include <vector>

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/cadran_modal.hpp>

#include "action/clock_logic.hpp"
#include "action/nintendo_dns.hpp"
#include "action/ntp_pick_flow.hpp"
#include "action/notices.hpp"
#include "action/offline_clock_logic.hpp"
#include "action/settings_rules.hpp"
#include "app.hpp"
#include "core/sim_env.h"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/ntp_servers.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"
#include "view/setting_help.hpp"

using namespace aurore::literals;
using ntp_pick::host_icon;
using ntp_pick::region_icon;
using ntp_pick::region_label;

namespace
{
constexpr auto SNAPSHOT_EVERY = std::chrono::seconds(10);

// "2026-10-08 16:00:00" -> { "2026-10-08", "16:00:00" }; else { "", text }.
std::pair<std::string, std::string> split_time(const std::string& text)
{
    const size_t space = text.find(' ');
    if (space == std::string::npos || space != 10) return { "", text };
    return { text.substr(0, space), text.substr(space + 1) };
}

bool plausible_host(const std::string& h)
{
    if (h.empty() || h.size() > 253) return false;
    for (char c : h)
        if (!(std::isalnum((unsigned char)c) || c == '.' || c == '-' || c == ':' || c == '_')) return false;
    return !h.contains("://");
}
}   // namespace

ClockTab::ClockTab()
    : TabBase("xml/tab/clock.xml"), list(this, true)
{
    namespace kit = cadran::kit;
    dns_note->setSingleLine(false);
    // Nintendo's time server blocked here: the clock will not set itself.
    ui::set_visible(dns_note.getView(), nintendo_dns::time_blocked());
    result->setSingleLine(false);
    result_title->setSingleLine(false);
    warning->setSingleLine(false);
    // Only a notification at start-up (it never sets the clock): PlayGuard's own setting.
    check_at_start->init("playguard/tools/clock_check"_i18n, config::get().clock_check, [](bool on) {
        klog::info("tab", "clock: check at start-up {} -> {}", config::get().clock_check, on);
        config::get().clock_check = on;
        ui::save_config();
    });
    setting_help::attach(measure_cell.getView(), settings_facts::on_this_model(settings_rules::Setting::ClockWrite) ? "playguard/help/clock_measure" : "playguard/help/clock_measure_switch2");
    setting_help::attach(check_at_start.getView(), "playguard/help/clock_start");

    this->server = ntp_pick::current_server();
    this->region_id = ntp::region_of(this->server);
    klog::debug("tab", "clock: server {} (region {})", this->server, this->region_id);
    // A state of System Settings, which an application cannot open: say where it is.
    autosync->registerClickAction([](aurore::View*) {
        klog::debug("tab", "clock: automatic sync explanation shown");
        ui::info("playguard/clock/auto_how"_i18n);
        return true;
    });
    region->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "clock: region picker opened (now {})", this->region_id);
        this->choose_region();
        return true;
    });
    server_cell->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "clock: server picker opened (now {})", this->server);
        this->choose_server();
        return true;
    });
    custom->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "clock: custom server entry opened");
        this->enter_custom();
        return true;
    });
    measure_cell->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "clock: measure pressed (busy {})", this->busy);
        this->measure();
        return true;
    });
    apply_cell->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "clock: set pressed (measurement ok {})", this->last.ok);
        if (!ui::refuse_read_only()) this->apply();
        return true;
    });
    // A long title and no value: the title gets the whole width (an empty
    // detail label still reserves its space).
    copy_cell->detail->setVisibility(aurore::Visibility::GONE);
    copy_cell->registerClickAction([this](aurore::View*) {
        klog::debug("tab", "clock: copy of the console clock pressed (offline {})", this->offline);
        if (!ui::refuse_read_only()) this->copy();
        return true;
    });
    ui::set_visible(warning.getView(), false);
    // Clocks tick and a measurement expires: keep the screen current.
    this->enable_auto_refresh(1000);
    // Ⓧ reads the clocks again at once (the timer moves them forward between reads).
    this->registerAction("playguard/hints/refresh"_i18n, keys::REFRESH, [this](aurore::View*) {
        klog::debug("tab", "clock: clocks read again (X)");
        this->snap_ok = false;
        this->refresh();
        return true;
    });
    // The console's time large and the time servers' beside it (show_server).
    if (aurore::Box* column = this->list.content()) {
        auto* row = new aurore::Box(aurore::Axis::ROW);
        row->setAlignItems(aurore::AlignItems::STRETCH);
        row->setMarginBottom(12);

        aurore::Box* console = kit::top_card(true);
        console->setMarginRight(12);
        console->addView(kit::kicker("gamepad", "playguard/cadran/clock/console"_i18n));
        this->user_time = new CadranDigits();
        this->user_time->setFontSize(46);
        this->user_time->setMarginTop(10);
        console->addView(this->user_time);
        this->user_date = kit::label("", 15.5f, "cadran/text2");
        this->user_date->setMarginTop(4);
        console->addView(this->user_date);
        this->console_card = console;
        row->addView(console);

        this->network_card = kit::top_card(true);
        this->network_head = kit::kicker("globe", "playguard/cadran/clock/network"_i18n);
        this->network_card->addView(this->network_head);
        this->single_head = kit::kicker("gamepad", "playguard/cadran/clock/console"_i18n);
        this->network_card->addView(this->single_head);
        this->network_time = new CadranDigits();
        this->network_time->setFontSize(46);
        this->network_time->setMarginTop(10);
        this->network_card->addView(this->network_time);
        auto* state = new aurore::Box(aurore::Axis::ROW);
        state->setAlignItems(aurore::AlignItems::CENTER);
        state->setMarginTop(4);
        this->network_dot = new aurore::Rectangle();
        this->network_dot->setThemeColor("color", "cadran/teal_fill");
        this->network_dot->setWidth(9);
        this->network_dot->setHeight(9);
        this->network_dot->setCornerRadius(4.5f);
        this->network_dot->setMarginRight(8);
        state->addView(this->network_dot);
        this->network_state = kit::label("", 15.5f, "cadran/teal");
        state->addView(this->network_state);
        this->network_card->addView(state);
        this->network_drift = kit::label("", 15.5f, "cadran/text2");
        this->network_drift->setMarginTop(5);
        this->network_card->addView(this->network_drift);
        ui::set_visible(this->network_drift, false);
        row->addView(this->network_card);

        this->server_card = kit::top_card(true);
        this->server_card->setMarginLeft(12);
        this->server_card->addView(kit::kicker("server", "playguard/clock/section_server"_i18n));
        this->server_time = new CadranDigits();
        this->server_time->setFontSize(46);
        this->server_time->setMarginTop(10);
        this->server_card->addView(this->server_time);
        this->server_from = kit::label("", 15.5f, "cadran/text2");
        this->server_from->setSingleLine(true);
        this->server_from->setMarginTop(4);
        this->server_card->addView(this->server_from);
        row->addView(this->server_card);

        // Under the section's title.
        const auto& lines = column->getChildren();
        const auto at = std::find(lines.begin(), lines.end(), autosync.getView());
        column->addView(row, at == lines.end() ? 0 : (size_t)(at - lines.begin()));
    }
    this->list.apply({ { "ck_auto", "refresh" }, { "ck_zone", "pin" }, { "ck_region", "globe" }, { "ck_server", "server" },
                       { "ck_custom", "pencil" }, { "ck_measure", "timer" }, { "ck_apply", "check" }, { "ck_copy", "today" },
                       { "ck_check_at_start", "bolt" } });
}

void ClockTab::refresh()
{
    perf::Timed timed("Network clock refresh");   // the diagnostic report's timings
    const auto now = std::chrono::steady_clock::now();
    if (!this->snap_ok || now - this->snap_at >= SNAPSHOT_EVERY || now < this->snap_at) {
        time_clock_snapshot(&this->snap);
        klog::verbose("tab", "clock: snapshot (user rc 0x{:x}, network rc 0x{:x}, accurate {}, automatic {})", (unsigned)this->snap.user_rc,
                      (unsigned)this->snap.network_rc, this->snap.accuracy, this->snap.automatic);
        this->snap_at = now;
        this->snap_ok = true;
    }
    const TimeSnapshot& s = this->snap;
    uint64_t ticked = (uint64_t)std::chrono::duration_cast<std::chrono::seconds>(now - this->snap_at).count();
#ifndef __SWITCH__
    // Desktop simulation: a console time frozen by PLAYGUARD_SIM_NOW stays
    // frozen here too, or a screenshot would depend on when it was taken.
    if (sim_env_int("PLAYGUARD_SIM_NOW", 0, 0, INT64_MAX)) ticked = 0;
#endif
    const std::string na = "cadran/common/unavailable"_i18n;
    // The screen's own fresh measurement, else the one made in the background
    // (start-up check, shared through clock_logic): the bell's entry and this
    // screen must tell the same.
    // Said with what it was compared to: the two clocks above agree with each
    // other, so a gap alone reads as one between them.
    std::optional<int64_t> offset;
    std::string drift, from;
    if (this->last.ok && this->last.offset_known) {
        offset = this->last.offset;
        drift = aurore::getStr("playguard/clock/drift_servers", clock_flow::offset_text(*offset));
        from = aurore::getStr("playguard/clock/dialog_asked", (int)this->answered(this->last), (int)this->last.lines.size());
    } else if (const auto kept = clock_logic::background((int64_t)std::time(nullptr))) {
        offset = kept->offset;
        drift = aurore::getStr("playguard/clock/drift_server", clock_flow::offset_text(*offset), kept->server);
        from = kept->server;
    }
    this->show_clocks(R_SUCCEEDED(s.user_rc) ? ui::time_text(s.user_time + ticked) : na,
                      R_SUCCEEDED(s.network_rc) ? ui::time_text(s.network_time + ticked) : na,
                      clock_logic::network_state(R_SUCCEEDED(s.accuracy_rc), s.accuracy, offset), drift,
                      offset && clock_logic::drifted(*offset));
    // The network clock as it ticks, put right by the gap: they tick together.
    const bool one = R_SUCCEEDED(s.user_rc) && R_SUCCEEDED(s.network_rc) && R_SUCCEEDED(s.automatic_rc) &&
                     clock_logic::one_clock(s.automatic, s.user_time, s.network_time);
    this->show_server(offset && R_SUCCEEDED(s.network_rc) ? ui::time_text((uint64_t)((int64_t)(s.network_time + ticked) + *offset)) : std::string(),
                      from, one);
    ui::set_detail(autosync, ui::bool_text(R_SUCCEEDED(s.automatic_rc), s.automatic,
                                           "playguard/common/on"_i18n, "playguard/common/off"_i18n));
    this->autosync_off = R_SUCCEEDED(s.automatic_rc) && !s.automatic;
    autosync->detail->setThemeColor("textColor", this->autosync_off ? "cadran/amber" : "cadran/text2");
    ui::set_detail(zone, R_SUCCEEDED(s.location_rc) && s.location[0] ? std::string(s.location) : na);

    ui::set_detail(region, region_label(this->region_id));
    ui::set_detail(server_cell, this->server);

    // "Set the network clock" only exists while a fresh measurement does.
    if (this->last.ok) {
        const int64_t left = clock_flow::seconds_left(this->last);
        if (left <= 0) {
            klog::info("tab", "clock: measurement expired before it was applied");
            this->last = clock_flow::Measurement{};
            this->show_result("playguard/clock/expired"_i18n);
            ui::set_visible(warning.getView(), false);
        } else {
            // Counts down every second (the tab refreshes itself each second).
            // "1 min 45 s": "1:45" read like the hours:minutes typed elsewhere.
            const std::string span = left >= 60 ? aurore::getStr("playguard/common/min_sec", (int)(left / 60), (int)(left % 60))
                                                : aurore::getStr("playguard/common/sec", (int)left);
            ui::set_detail(apply_cell, aurore::getStr("playguard/clock/valid_for", span));
        }
    }
    // Measuring only reads: also in read-only mode, where setting is greyed.
    // Not following the Internet's time, the console refuses it: the note above says where to turn it on.
    settings_rules::Facts facts;
    facts.internet_time = !autosync_off;
    facts.switch2 = app::switch2();
    ui::set_visible(apply_cell.getView(), this->last.ok && settings_rules::applies(settings_rules::Setting::SetClock, facts));
    ui::show_writable(apply_cell, !app::read_only());
    // No server answered: the console clock instead (its time is at the top).
    ui::set_visible(copy_cell.getView(), this->offline && settings_facts::on_this_model(settings_rules::Setting::ClockWrite));
    ui::show_writable(copy_cell, !app::read_only());
    this->list.sync();
}

void ClockTab::set_server(const std::string& host, const std::string& reg)
{
    klog::info("tab", "clock: server {} ({}) -> {} ({})", this->server, this->region_id, host, reg);
    this->server = host;
    this->region_id = reg;
    this->last = clock_flow::Measurement{};
    this->offline = false;
    this->show_result("");
    ui::set_visible(warning.getView(), false);
    auto& cfg = config::get();
    cfg.ntp_server = host;
    ui::save_config();
    // The agent checks the clock against the same server.
    ntp_pick::follow_agent(host);
    this->refresh();
}

void ClockTab::show_clocks(const std::string& user_text, const std::string& network_text,
                           clock_logic::NetworkState network_is, const std::string& drift, bool drifted)
{
    namespace kit = cadran::kit;
    if (!this->user_time) return;
    const auto user = split_time(user_text);
    const auto network = split_time(network_text);
    this->user_time->setText(user.second);
    this->user_date->setText(user.first.empty() ? "" : kit::long_date(user.first));
    this->network_time->setText(network.second);

    using clock_logic::NetworkState;
    const bool known = network_is != NetworkState::Unknown;
    const bool bad = network_is == NetworkState::Unsynced || network_is == NetworkState::Off;
    std::string state = !known                                ? "cadran/common/unavailable"_i18n
                        : network_is == NetworkState::Unsynced ? (settings_facts::on_this_model(settings_rules::Setting::ClockWrite) ? "playguard/cadran/clock/inaccurate"_i18n
                                                                   : "playguard/cadran/clock/inaccurate_switch2"_i18n)
                        : network_is == NetworkState::Off      ? "playguard/dashboard/clock_bad"_i18n
                                                              : "playguard/cadran/clock/accurate"_i18n;
    if (known && !network.first.empty() && network.first != user.first) state += " · " + kit::long_date(network.first);
    this->network_state->setText(state);
    this->network_state->setThemeColor("textColor", !known ? "cadran/text3" : bad ? "cadran/amber" : "cadran/teal");
    // The gap on a line of its own, amber only when it matters: a few seconds do not.
    ui::set_text(this->network_drift, drift);
    this->network_drift->setThemeColor("textColor", drifted ? "cadran/amber" : "cadran/text2");
    ui::set_visible(this->network_drift, !drift.empty());
    this->network_dot->setThemeColor("color", !known ? "cadran/text3" : bad ? "cadran/amber_fill" : "cadran/teal_fill");
    this->network_time->setThemeColor("textColor", bad ? "cadran/amber" : "cadran/text");
    this->network_card->setThemeColor("backgroundColor", bad ? "cadran/amber_surf" : "cadran/surf");
    this->network_card->setThemeColor("borderColor", bad ? "cadran/amber_line" : "cadran/line");
}

void ClockTab::show_server(const std::string& text, const std::string& from, bool one)
{
    if (!this->server_card) return;
    const bool measured = !text.empty();
    this->server_time->setText(measured ? split_time(text).second : "—");
    this->server_time->setThemeColor("textColor", measured ? "cadran/text" : "cadran/text3");
    this->server_from->setText(measured ? from : this->server);
    // The console clock following the network clock is the same time twice: one card.
    ui::set_visible(this->console_card, !one);
    ui::set_visible(this->network_head, !one);
    ui::set_visible(this->single_head, one);
    if (one && !this->user_date->getFullText().empty())
        cadran::kit::set_kicker(static_cast<aurore::Label*>(this->single_head->getChildren()[1]),
                                "playguard/cadran/clock/console"_i18n + " · " + this->user_date->getFullText());
    // With three cards, the network clock keeps the room its longer lines need.
    this->network_card->setGrow(measured && !one ? 1.75f : 1.0f);
    ui::set_visible(this->server_card, measured || one);
}

void ClockTab::choose_region()
{
    std::vector<std::string> ids, labels;
    for (const auto& r : ntp::regions()) { ids.push_back(r.id); labels.push_back(region_label(r.id)); }
    if (!config::get().custom_servers.empty()) { ids.push_back("custom"); labels.push_back(region_label("custom")); }
    std::vector<std::string> icons;
    for (const std::string& region_key : ids) icons.push_back(region_icon(region_key));
    int selected = (int)(std::find(ids.begin(), ids.end(), this->region_id) - ids.begin());
    if (selected >= (int)ids.size()) selected = 0;
    ui::pick("kit/clock/region"_i18n, labels, selected, [this, ids](int index) {
        const std::string region_key = ids[index];
        if (region_key == "custom") {
            this->set_server(config::get().custom_servers.front(), region_key);
            return;
        }
        for (const auto& r : ntp::regions())
            if (region_key == r.id) this->set_server(r.hosts.front(), region_key);
    }, true, {}, icons);
}

void ClockTab::choose_server()
{
    std::vector<std::string> hosts;
    if (this->region_id == "custom") hosts = config::get().custom_servers;
    else
        for (const auto& r : ntp::regions())
            if (this->region_id == r.id) hosts.assign(r.hosts.begin(), r.hosts.end());
    if (hosts.empty()) return;
    int selected = (int)(std::find(hosts.begin(), hosts.end(), this->server) - hosts.begin());
    if (selected >= (int)hosts.size()) selected = 0;
    std::vector<std::string> icons;
    for (const std::string& h : hosts) icons.push_back(host_icon(h));
    ui::pick("kit/clock/server"_i18n, hosts, selected, [this, hosts](int index) {
        this->set_server(hosts[index], this->region_id);
    }, true, {}, icons);
}

void ClockTab::enter_custom()
{
    ui::prompt_text("playguard/clock/custom_header"_i18n, this->server, 253, [this](std::string host) {
        klog::info("tab", "clock: custom server entered ({} chars)", host.size());
        if (!plausible_host(host)) {
            klog::warn("tab", "clock: custom server refused, not a plausible host name");
            ui::refuse(NXM_RC_INVALID_ARGUMENT);
            return;
        }
        auto& servers = config::get().custom_servers;
        std::erase(servers, host);
        klog::debug("tab", "clock: custom servers kept {}", servers.size() + 1);
        servers.insert(servers.begin(), host);
        if (servers.size() > 10) servers.resize(10);
        this->set_server(host, ntp::region_of(host));
    });
}

void ClockTab::measure()
{
    if (this->busy) {
        klog::debug("tab", "clock: measure ignored, one is running");
        ui::notify("playguard/clock/busy"_i18n);
        return;
    }
    this->busy = true;
    klog::info("tab", "clock: measuring against {}", this->server);
    this->last = clock_flow::Measurement{};
    this->offline = false;
    ui::set_visible(apply_cell.getView(), false);
    ui::set_visible(copy_cell.getView(), false);
    ui::set_visible(warning.getView(), false);
    this->show_result("");
    // A spinner says it is working, the text with whom; Cancel (or B) drops
    // the late answer.
    auto cancelled = std::make_shared<bool>(false);
    auto* progress = new aurore::Dialog(cadran::wait_body(aurore::getStr("playguard/clock/measuring", this->server)));
    ui::add_cancel(progress, [cancelled, idle = ui::guarded(this->alive, [this]() { this->busy = false; })]() {
        klog::info("tab", "clock: measurement cancelled");
        *cancelled = true;
        idle();
    });
    progress->open();

    // Nothing once the tab is gone meanwhile.
    clock_flow::measure(this->server, ui::guarded(this->alive, [this, progress, cancelled](const clock_flow::Measurement& m) {
        if (*cancelled) {   // the dialog was closed meanwhile
            klog::debug("tab", "clock: late answer dropped (cancelled)");
            return;
        }
        *cancelled = true;
        this->busy = false;
        this->last = m;
        this->offline = offline_clock_logic::offer(m.ok, this->snap) != offline_clock_logic::Offer::None;
        if (m.ok) klog::info("tab", "clock: measured, offset {} s (known {}), {} of {} servers answered", (long long)m.offset, m.offset_known,
                             this->answered(m), m.lines.size());
        else klog::warn("tab", "clock: no server answered ({} asked), console clock offered {}", m.lines.size(), this->offline);
        if (!m.warning.empty()) klog::warn("tab", "clock: measurement warning shown (servers disagree or write refused)");
        // On the screen, the outcome in one line (the details are the dialog's).
        if (m.ok) {
            const std::string offset = m.offset_known ? clock_flow::offset_text(m.offset) : "cadran/common/unavailable"_i18n;
            this->show_result(aurore::getStr("playguard/clock/last_result", offset, (int)this->answered(m), (int)m.lines.size()));
        } else {
            this->show_result(m.report, this->offline);
        }
        // The servers disagreeing, and a write that would be refused, in amber.
        std::string warn = m.warning;
        if (m.ok && this->autosync_off && settings_facts::on_this_model(settings_rules::Setting::ClockWrite)) warn += (warn.empty() ? "" : "\n") + "playguard/clock/autosync_off_note"_i18n;
        ui::set_text(warning, warn);
        ui::set_visible(warning.getView(), !warn.empty());
        this->refresh();   // shows "Set the network clock"
        progress->close([show = ui::guarded(this->alive, [this, m, warn]() { this->show_measurement(m, warn); })]() {
            aurore::sync(show);
        });
    }));
}

size_t ClockTab::answered(const clock_flow::Measurement& m)
{
    return (size_t)std::count_if(m.lines.begin(), m.lines.end(), [](const clock_flow::ServerLine& l) { return l.ok; });
}

void ClockTab::show_measurement(const clock_flow::Measurement& m, const std::string& warn)
{
    namespace kit = cadran::kit;
    // A few seconds change nothing to a limit or a bedtime (clock_logic, as at start-up).
    const bool on_time = m.ok && m.offset_known && !clock_logic::drifted(m.offset);
    // Setting it starts today's play time over: only pushed when it is off, or
    // when the console does not count the clock as synced.
    const bool nothing_to_set = on_time && (R_FAILED(this->snap.accuracy_rc) || this->snap.accuracy);
    klog::debug("tab", "clock: result dialog (ok {}, on time {}, nothing to set {}, warning {})", m.ok, on_time, nothing_to_set, !warn.empty());
    const char* tone = !m.ok ? "cadran/amber" : on_time ? "cadran/teal" : m.offset_known ? "cadran/amber" : "cadran/text2";

    auto* body = new aurore::Box(aurore::Axis::COLUMN);
    body->setAlignItems(aurore::AlignItems::STRETCH);
    body->setPadding(30, 40, 22, 40);

    // The answer first, large: how far off the network clock is.
    auto* head = new aurore::Box(aurore::Axis::ROW);
    head->setAlignItems(aurore::AlignItems::CENTER);
    aurore::Box* badge = !m.ok    ? cadran::dialog_badge("alert", "cadran/amber", "cadran/amber_surf")
                       : on_time ? cadran::dialog_badge("check", "cadran/teal", "cadran/teal_soft")
                                 : cadran::dialog_badge("timer", tone, m.offset_known ? "cadran/amber_surf" : "cadran/surf2");
    badge->setMarginRight(18);
    head->addView(badge);
    auto* words = new aurore::Box(aurore::Axis::COLUMN);
    words->setGrow(1.0f);
    words->setWidth(0);
    aurore::Label* kicker = kit::label("", kit::TEXT_KICKER, "cadran/text2");
    kit::set_kicker(kicker, "playguard/clock/dialog_kicker"_i18n);
    words->addView(kicker);
    std::string headline = !m.ok            ? "playguard/clock/dialog_none"_i18n
                           : m.offset_known ? clock_flow::offset_text(m.offset)
                                            : "cadran/common/unavailable"_i18n;
    aurore::Label* title = kit::display(headline, m.ok ? 34 : kit::TEXT_TITLE, tone);
    title->setMarginTop(4);
    words->addView(title);
    head->addView(words);
    body->addView(head);

    // A rounded panel of rows: a key, a value (and, quieter, what follows it).
    auto panel = [&](const std::string& name) {
        if (!name.empty()) {
            aurore::Label* label = kit::label("", kit::TEXT_KICKER, "cadran/text2");
            kit::set_kicker(label, name);
            label->setMarginTop(20);
            label->setMarginBottom(8);
            body->addView(label);
        }
        auto* table = new aurore::Box(aurore::Axis::COLUMN);
        table->setAlignItems(aurore::AlignItems::STRETCH);
        table->setThemeColor("backgroundColor", "cadran/surf2");
        table->setCornerRadius(kit::corner(kit::RADIUS_ROW));
        table->setPadding(6, 20, 6, 20);
        if (name.empty()) table->setMarginTop(20);
        body->addView(table);
        return table;
    };
    auto row = [&](aurore::Box* table, const char* mark, const std::string& key, const std::string& value,
                   const char* value_key, const std::string& extra) {
        if (!table->getChildren().empty()) {
            aurore::View* above = table->getChildren().back();
            above->setLineBottom(1);
            above->setThemeColor("lineColor", "cadran/line");
        }
        auto* line = new aurore::Box(aurore::Axis::ROW);
        line->setAlignItems(aurore::AlignItems::CENTER);
        line->setPaddingTop(9);
        line->setPaddingBottom(9);
        if (mark) {
            auto* dot = new kit::Mark(mark);
            dot->setMarginRight(12);
            line->addView(dot);
        }
        aurore::Label* k = kit::label(key, kit::TEXT_BODY, "cadran/text2");
        k->setGrow(1.0f);
        k->setWidth(0);
        k->setMarginRight(16);
        line->addView(k);
        aurore::Label* v = kit::label(value, kit::TEXT_BODY, value_key);
        v->setHorizontalAlign(aurore::HorizontalAlign::RIGHT);
        v->setShrink(0);
        line->addView(v);
        if (!extra.empty()) {
            aurore::Label* e = kit::label(extra, kit::TEXT_META, "cadran/text3");
            e->setMinWidth(64);
            e->setHorizontalAlign(aurore::HorizontalAlign::RIGHT);
            e->setMarginLeft(12);
            e->setShrink(0);
            line->addView(e);
        }
        table->addView(line);
    };
    // A time with its date only when it is not the console's day.
    const std::string today = split_time(ui::time_text(this->snap.user_time)).first;
    auto when = [&today](uint64_t t) {
        const auto parts = split_time(ui::time_text(t));
        return parts.first.empty() || parts.first == today ? parts.second : parts.first + " " + parts.second;
    };

    if (m.ok) {
        // The two times side by side: what the servers say, what the network clock says.
        aurore::Box* compare = panel("");
        row(compare, nullptr, "playguard/clock/dialog_servers_time"_i18n, when(m.unix_seconds), "cadran/text", "");
        if (m.offset_known)
            row(compare, nullptr, "playguard/clock/dialog_network_time"_i18n, when(m.network_seconds),
                on_time ? "cadran/text" : "cadran/amber", "");
    }
    // Each server asked: its time, or why it did not answer.
    aurore::Box* servers = panel(aurore::getStr("playguard/clock/dialog_asked", (int)this->answered(m), (int)m.lines.size()));
    for (const auto& l : m.lines) {
        if (l.ok) row(servers, "cadran/teal", l.host, when(l.unix_seconds), "cadran/text", l.offset);
        else row(servers, "cadran/amber", l.host, l.error, "cadran/amber", "");
    }

    // What needs the parent, in an amber card: the servers disagreeing, a
    // write that would be refused, no server (and the console clock instead).
    std::string notes = warn;
    if (!m.ok) notes = this->offline ? "playguard/clock/offline_hint"_i18n : "";
    if (!notes.empty()) {
        auto* card = new aurore::Box(aurore::Axis::ROW);
        card->setAlignItems(aurore::AlignItems::FLEX_START);
        card->setThemeColor("backgroundColor", "cadran/amber_surf");
        card->setThemeColor("borderColor", "cadran/amber_line");
        card->setBorderThickness(1);
        card->setCornerRadius(kit::corner(kit::RADIUS_ROW));
        card->setPadding(12, 18, 12, 16);
        card->setMarginTop(16);
        CadranIcon* icon = kit::icon("alert", 20, "cadran/amber");
        icon->setMarginTop(2);
        icon->setMarginRight(12);
        icon->setShrink(0);
        card->addView(icon);
        aurore::Label* label = kit::label(notes, 17, "cadran/amber");
        label->setGrow(1.0f);
        label->setWidth(0);
        card->addView(label);
        body->addView(card);
    }
    // How long the result can be used to set the clock.
    const bool can_set = m.ok && !this->autosync_off && !app::read_only() && settings_facts::on_this_model(settings_rules::Setting::ClockWrite);
    if (can_set) {
        aurore::Label* note = kit::label(aurore::getStr("playguard/clock/dialog_valid", (int)(clock_flow::LIFETIME_S / 60)),
                                       kit::TEXT_META, "cadran/text3");
        note->setMarginTop(14);
        body->addView(note);
    }

    auto* dialog = ui::box_dialog(body);
    if (can_set) {
        // On time: closing is the answer, setting stays offered.
        dialog->addButton(nothing_to_set ? "hints/ok"_i18n : "hints/cancel"_i18n, []() {});
        dialog->addButton(nothing_to_set ? "playguard/clock/dialog_set_anyway"_i18n : "playguard/clock/apply_confirm"_i18n,
                          [apply = ui::guarded(this->alive, [this]() { this->apply(); })]() { aurore::sync(apply); });
        dialog->setCancelable(true);
        cadran::style_dialog(dialog, nothing_to_set ? cadran::Emphasis::NONE : cadran::Emphasis::PRIMARY);
    } else if (!m.ok && this->offline && !app::read_only() && settings_facts::on_this_model(settings_rules::Setting::ClockWrite)) {
        dialog->addButton("hints/cancel"_i18n, []() {});
        dialog->addButton("playguard/clock/guided_copy"_i18n,
                          [copy = ui::guarded(this->alive, [this]() { this->copy(); })]() { aurore::sync(copy); });
        dialog->setCancelable(true);
        cadran::style_dialog(dialog, cadran::Emphasis::PRIMARY);
    } else {
        dialog->addButton("hints/ok"_i18n, []() {});
        dialog->setCancelable(true);
        cadran::style_dialog(dialog, cadran::Emphasis::NONE);
    }
    dialog->open();
}

void ClockTab::show_result(const std::string& text, bool no_answer)
{
    std::string title, body = text;
    if (no_answer) {
        // The report's last line ("No server answered…") is what matters.
        const size_t last_line = text.find_last_of('\n');
        title = last_line == std::string::npos ? text : text.substr(last_line + 1);
        body = (last_line == std::string::npos ? "" : text.substr(0, last_line) + "\n\n") + (settings_facts::on_this_model(settings_rules::Setting::ClockWrite) ? "playguard/clock/offline_hint"_i18n : std::string());
    }
    ui::set_text(result_title, title);
    ui::set_visible(result_title.getView(), !title.empty());
    ui::set_text(result, body);
    result->setThemeColor("textColor", no_answer ? "cadran/text2" : "cadran/text");
    result_card->setThemeColor("backgroundColor", no_answer ? "cadran/amber_surf" : "cadran/none");
    result_card->setThemeColor("borderColor", "cadran/amber_line");
    result_card->setBorderThickness(no_answer ? 1 : 0);
    const float pad = no_answer ? 18 : 0;
    result_card->setPadding(pad - 4, pad, pad - 4, pad);
}

void ClockTab::apply()
{
    klog::info("tab", "clock: network clock set asked (offset {} s)", (long long)this->last.offset);
    clock_flow::apply(this->last, [this](const std::string& message) {
        klog::info("tab", "clock: set finished");
        this->last = clock_flow::Measurement{};
        this->clock_set();
        this->show_result(message);
        ui::set_visible(warning.getView(), false);
        this->snap_ok = false;   // the network clock just changed: read it again
        this->refresh();
    });
}

// The network clock was just set: the earlier background reading and its bell entry are void.
void ClockTab::clock_set()
{
    clock_logic::clear_background();
    klog::debug("tab", "clock: background reading and bell entry cleared");
    notices::resolved("clock_off");
}

void ClockTab::copy()
{
    klog::info("tab", "clock: network clock set from the console clock asked");
    clock_flow::apply_console_clock([this](const std::string& message) {
        klog::info("tab", "clock: copy of the console clock finished");
        this->offline = false;
        this->clock_set();
        this->show_result(message);
        ui::set_visible(warning.getView(), false);
        this->snap_ok = false;   // the network clock just changed: read it again
        this->refresh();
    });
}

void ClockTab::open_screen()
{
    ui::open_screen(new ClockTab(), "playguard/tabs/clock"_i18n);
}

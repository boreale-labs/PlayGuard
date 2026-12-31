// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/sync_activity.hpp"

#include <cstring>
#include <format>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/ha_update_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/settings_facts.hpp"
#include "action/sync_conf_edit.hpp"
#include "action/sync_flow.hpp"
#include "activity/link_conf_activity.hpp"
#include "activity/log_activity.hpp"
#include "bl_net.h"
#include "core/platform.h"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/pctl_ops_c.hpp"
#include "util/sync_files.hpp"
#include "view/ha_links.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using settings_lines::Lines;
using settings_rules::Setting;

namespace
{
using After = std::function<void()>;

const SyncPolicy POLICIES[] = { SyncPolicy_Ask, SyncPolicy_Auto, SyncPolicy_Off };

std::string policy_text(SyncPolicy p)
{
    return aurore::getStr(std::string("playguard/sync/policies/") + sync_policy_name(p));
}

// When `then_ms` (the link's clock) was: "14:03" today, else the date and
// time; "" when unknown.
std::string since_text(uint64_t then_ms)
{
    if (!then_ms) return "";
    const uint64_t now = bl_now_ms();
    const uint64_t ago_s = now > then_ms ? (now - then_ms) / 1000 : 0;
    u64 posix = 0;
    if (!time_local_now(&posix, nullptr) || !posix) return "";
    const std::string text = ui::time_text(posix - ago_s);   // "2026-10-08 14:03:12"
    const std::string today = ui::today_date() + " ";
    if (text.size() >= today.size() + 5 && text.starts_with(today))
        return text.substr(today.size(), 5);
    return ui::moment_text(text);
}

// The settings' problem, worded ("" when ready).
std::string problem_text(const SyncConf& c)
{
    const char* p = sync_conf_problem(&c);
    if (!p) return "";
    if (!c.host[0]) return "playguard/sync/problem_host"_i18n;
    if (!c.username[0] && !c.allow_anonymous) return "playguard/sync/problem_user"_i18n;
    if (!sync_conf_id_valid(c.console_id)) return "playguard/sync/problem_console"_i18n;
    return p;
}

// What a link without TLS means here, in sentences; "" with TLS.
std::string clear_words(const sync_flow::Status& st)
{
    if (!st.unencrypted) return "";
    std::string said = kit_text::str("clear/broker_sentence");
    if (st.guarded) said += " " + kit_text::str("clear/sync_stopped");
    if (st.agent_old) said += " " + kit_text::str("clear/agent_old");
    return said;
}

// How the link stands, in a line, and its colour's theme key.
std::string status_text(const SyncConf& conf, const char*& color)
{
    const sync_flow::Status st = sync_flow::status();
    std::string text;
    color = "cadran/text2";
    if (sync_files::written_by_newer()) {
        text = "playguard/sync/state_newer"_i18n;
        color = "cadran/amber";
    } else if (!conf.enabled) {
        text = "playguard/sync/state_off"_i18n;
    } else if (!st.ready) {
        text = aurore::getStr("playguard/sync/state_incomplete", problem_text(conf));
        color = "cadran/amber";
    } else if (st.agent_refused) {
        text = aurore::getStr("playguard/sync/state_agent_refused", st.agent_version);
        color = "cadran/amber";
    } else if (!st.running) {
        text = "playguard/sync/state_stopped"_i18n;
        color = "cadran/amber";
    } else {
        switch (st.link.state) {
            case SyncLink_Online: {
                const std::string since = since_text(st.link.online_since_ms);
                text = since.empty() ? "playguard/sync/state_online"_i18n
                                     : aurore::getStr("playguard/sync/state_online_since", since);
                color = "cadran/teal";
                break;
            }
            case SyncLink_Connecting: text = "playguard/sync/state_connecting"_i18n; break;
            case SyncLink_Waiting:
                text = st.link.error[0] ? aurore::getStr("playguard/sync/state_retry", st.link.error)
                                        : "playguard/sync/state_waiting"_i18n;
                color = "cadran/amber";
                break;
            default: text = "playguard/sync/state_off"_i18n; break;
        }
        if (st.agent) text = aurore::getStr("playguard/sync/state_agent", text);
    }
    if (st.unencrypted) {
        text += " · " + kit_text::str("clear/pill");
        color = "cadran/amber";
    }
    return text;
}

bool applies(Setting s, const SyncConf& conf)
{
    settings_rules::Facts facts;
    settings_facts::link(facts, conf);
    return settings_rules::applies(s, facts);
}

bool discovery_from_ha(const SyncConf& conf)
{
    settings_rules::Facts facts;
    settings_facts::link(facts, conf);
    return settings_rules::discovery_from_ha(facts);
}

// What the kit's screen of the broker's settings asks of PlayGuard, once.
void install_broker_hooks()
{
    static bool done = false;
    if (done) return;
    done = true;
    LinkConfActivity::Hooks& h = LinkConfActivity::hooks();
    // The link can change the console: the same PIN as a console change.
    h.allowed = []() {
        if (pin_lock::allow_change()) return true;
        ui::notify(pin_lock::refusal_text());
        return false;
    };
    h.advanced_elsewhere = true;   // with PlayGuard's own, on Advanced
    // The broker's settings were saved: the console gets its id once the link
    // is on, then the link (and the agent) read the settings again.
    h.changed = []() {
        uint8_t random[4] = { 0, 0, 0, 0 };
        const bool have_random = platform_random(random, sizeof(random));
        ui::write_later("sync.conf", [random, have_random]() {
            SyncConf c = sync_files::load();
            std::string error;
            const bool needs_id = c.enabled && !sync_conf_id_valid(c.console_id);
            const bool no_random = needs_id && !have_random;
            bool failed = false;
            if (needs_id && have_random) {
                sync_files::ensure_id(c, random);
                failed = !sync_files::save(c, &error);
            }
            aurore::sync([no_random, failed, error]() {
                if (no_random) ui::error("playguard/sync/no_random"_i18n);
                else if (failed) ui::error("playguard/sync/save_err"_i18n + " — " + error);
                sync_files::export_nro_state();
                sync_flow::reload();
            });
        }, "sync.conf");
    };
}

void open_broker()
{
    install_broker_hooks();
    aurore::Application::pushActivity(new LinkConfActivity());
}

const char* id_of(SyncActivity::Kind kind)
{
    switch (kind) {
        case SyncActivity::Kind::PUBLISHED: return "published";
        case SyncActivity::Kind::ORDERS: return "orders";
        case SyncActivity::Kind::ADVANCED: return "advanced";
        case SyncActivity::Kind::LINK: break;
    }
    return "link";
}

std::function<void()> opens_screen(SyncActivity::Kind kind)
{
    return [kind]() { aurore::Application::pushActivity(new SyncActivity(kind)); };
}
}   // namespace

Lines SyncActivity::link_lines()
{
    const auto on = [this]() { return applies(Setting::Link, this->conf); };
    Line connect    = settings_lines::opens("sy_connect", "bolt", "playguard/sync/connect"_i18n, {}, open_broker);
    connect.applies = [on]() { return !on(); };
    Line broker     = settings_lines::opens("sy_broker", "bolt", "playguard/sync/connection"_i18n, [this]() { return this->status_line; }, open_broker);
    broker.applies  = on;
    Line published    = settings_lines::opens("sy_published", "upload", "playguard/sync/published_data"_i18n, [this]() {
        // What is not on its screen is not counted either.
        const settings_lines::Count of = settings_lines::switches(this->published_lines());
        return aurore::getStr("playguard/sync/published_count", (int)of.on, (int)of.total);
    }, opens_screen(Kind::PUBLISHED));
    published.applies = on;
    Line orders    = settings_lines::opens("sy_orders", "download", "playguard/sync/policy"_i18n, [this]() { return policy_text(this->conf.policy); }, opens_screen(Kind::ORDERS));
    orders.help    = "playguard/help/orders";
    orders.applies = on;
    Line now    = settings_lines::value("sy_sync_now", "refresh", "playguard/sync/sync_now"_i18n, {}, [](const After&) {
        if (!sync_flow::status().running) return ui::notify("playguard/sync/not_running"_i18n);
        sync_flow::sync_now();
        ui::notify("playguard/sync/sync_now_done"_i18n);
    });
    now.applies = on;
    // No setting changes here: shown whatever the link's state (the integration is
    // installed before the link works), without the PIN check. Once the integration
    // said which version Home Assistant runs, and there is a newer one: its screen.
    Line install = settings_lines::opens("sy_ha_install", "home", "playguard/sync/ha_connect"_i18n, []() {
        const std::string newer = ha_update_flow::newer();
        return newer.empty() ? std::string() : aurore::getStr("playguard/tools/available", ha_update_flow::installed(), newer);
    }, []() {
        if (!ha_update_flow::newer().empty()) ha_update_flow::open();
        else ha_links::show(sync_flow::device_id());
    });
    Line advanced    = settings_lines::opens("sy_advanced", "settings", "playguard/play_timer/section_advanced"_i18n, {}, opens_screen(Kind::ADVANCED));
    advanced.applies = on;
    return { connect, broker, published, orders, now, install, advanced };
}

Lines SyncActivity::published_lines()
{
    const auto flag = [this](const char* id, const char* icon, const char* name, bool SyncConf::*field) {
        return settings_lines::toggle(id, icon, aurore::getStr(name), [this, field]() { return this->conf.*field; }, [this, field](bool now) {
            SyncConf next = this->conf;
            next.*field = now;
            if (settings_rules::fallback(next)) klog::info("sync", "the games are not published any more: nor are their icons");
            this->commit(next);
        });
    };
    Line activity       = flag("pb_activity", "activity", "playguard/sync/publish_activity", &SyncConf::publish_activity);
    activity.help       = "playguard/help/published";
    activity.help_title = "playguard/sync/published_data"_i18n;
    // The games' icons go with the games, the serial number with the hardware.
    Line icons     = flag("pb_icons", "eye", "playguard/sync/publish_icons", &SyncConf::publish_icons);
    icons.applies  = [this]() { return applies(Setting::PublishIcons, this->conf); };
    Line serial    = flag("pb_serial", "tag", "playguard/sync/serial", &SyncConf::publish_serial);
    serial.applies = [this]() { return applies(Setting::PublishSerial, this->conf); };
    return { activity,
             flag("pb_games", "gamepad", "playguard/sync/publish_games", &SyncConf::publish_games),
             icons,
             flag("pb_console", "server", "playguard/sync/publish_console", &SyncConf::publish_console),
             flag("pb_network", "globe", "playguard/sync/publish_network", &SyncConf::publish_network),
             flag("pb_hardware", "chip", "playguard/sync/publish_hardware", &SyncConf::publish_hardware),
             serial,
             flag("pb_report", "info", "playguard/sync/report", &SyncConf::publish_report) };
}

Lines SyncActivity::orders_lines()
{
    Line policy = settings_lines::value("sy_policy", "download", "playguard/sync/policy"_i18n, [this]() { return policy_text(this->conf.policy); }, [this](const After&) {
        std::vector<std::string> labels;
        int selected = 0;
        for (size_t i = 0; i < std::size(POLICIES); i++) {
            labels.push_back(policy_text(POLICIES[i]));
            if (POLICIES[i] == this->conf.policy) selected = (int)i;
        }
        ui::pick("playguard/sync/policy"_i18n, labels, selected, [this](int index) {
            SyncConf next = this->conf;
            next.policy = POLICIES[index];
            this->commit(next);
        });
    });
    policy.help = "playguard/help/orders";
    Line timer  = settings_lines::toggle("sy_timer", "timer", "playguard/sync/timer_writes"_i18n, [this]() { return this->conf.remote_timer_writes; }, [this](bool on) {
        const auto write = [this, on]() {
            SyncConf next = this->conf;
            next.remote_timer_writes = on;
            this->commit(next);
        };
        // On once the parent confirms: until then the switch shows what is saved.
        if (on) ui::confirm("playguard/sync/timer_writes_body"_i18n, "playguard/sync/timer_writes_confirm"_i18n, write, nullptr, true);
        else write();
    });
    timer.applies = [this]() { return applies(Setting::OrdersTimer, this->conf); };
    Line requests = settings_lines::toggle("sy_time_requests", "timer", "playguard/sync/time_requests"_i18n, [this]() { return this->conf.time_requests; }, [this](bool on) {
        const auto write = [this, on]() {
            SyncConf next = this->conf;
            next.time_requests = on;
            klog::info("ask", "time requests turned {}", on ? "on" : "off");
            this->commit(next);
        };
        if (!on) return write();
        // The answers then apply without a confirmation: the parent's PIN first.
        if (!pin_lock::confirm()) {
            klog::warn("ask", "time requests not turned on: the PIN was not entered");
            ui::notify(pin_lock::refusal_text());
            return this->refresh();
        }
        ui::confirm("playguard/sync/time_requests_body"_i18n, "playguard/sync/time_requests_confirm"_i18n, write, nullptr, true);
    });
    requests.help = "playguard/help/time_requests";
    return { policy, timer, requests };
}

Lines SyncActivity::advanced_lines()
{
    Line status = settings_lines::value("sy_status", "info", "playguard/sync/status"_i18n, {}, [this](const After&) { this->show_status(); });
    Line log    = settings_lines::opens("sy_log", "list", "playguard/sync/log"_i18n, {}, []() { aurore::Application::pushActivity(new LogActivity()); });
    Line id     = settings_lines::value("sy_id", "tag", "playguard/sync/id"_i18n, []() {
        const std::string device = sync_flow::device_id();
        return device.empty() ? "playguard/sync/none"_i18n : device;
    }, [this](const After&) {
        // This system's (an emuMMC is a device of its own), as it is on the broker.
        const std::string device = sync_flow::device_id();
        if (!device.empty()) ui::info(aurore::getStr("playguard/sync/id_body", device, std::format("{}/{}", this->conf.topic_prefix, device)));
    });
    Line discovery = settings_lines::toggle("sy_discovery", "home", "playguard/sync/discovery"_i18n, [this]() { return this->conf.ha_discovery; }, [this](bool on) {
        const auto write = [this, on]() {
            SyncConf next = this->conf;
            next.ha_discovery = on;
            this->commit(next);
        };
        if (!discovery_from_ha(this->conf)) return write();
        // Greyed: where it is chosen. Still possible here, for an integration
        // that went without a word (Home Assistant installed again).
        klog::info("sync", "discovery: Home Assistant's integration decides, change here offered");
        this->refresh();   // the switch as saved, and grey again
        ui::confirm("playguard/sync/discovery_from_ha"_i18n, "playguard/sync/discovery_anyway"_i18n, write);
    });
    discovery.help = "playguard/help/discovery";
    // The broker's own, the kit's; the prefix Home Assistant looks under only
    // while the console introduces itself there.
    install_broker_hooks();
    Lines out = { status, log, id };
    for (Line& line : LinkConfActivity::advanced_lines()) {
        if (line.id == "lc_discovery_prefix") {
            out.push_back(discovery);
            line.applies = [this]() { return applies(Setting::DiscoveryPrefix, this->conf); };
        }
        out.push_back(std::move(line));
    }
    return out;
}

void SyncActivity::onContentAvailable()
{
    klog::info("sync", "Home Assistant: screen '{}' opened", id_of(this->kind));
    this->conf = sync_conf_edit::current();
    std::string name;
    Lines       wanted;
    switch (this->kind) {
        case Kind::LINK:
            name   = "playguard/sync/title"_i18n;
            wanted = this->link_lines();
            break;
        case Kind::PUBLISHED:
            name   = "playguard/sync/published_data"_i18n;
            wanted = this->published_lines();
            break;
        case Kind::ORDERS:
            name   = "playguard/sync/policy"_i18n;
            wanted = this->orders_lines();
            break;
        case Kind::ADVANCED:
            name   = "playguard/play_timer/section_advanced"_i18n;
            wanted = this->advanced_lines();
            break;
    }
    if (auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView())) frame->setTitle(name);
    title->setText("playguard/sync/off_title"_i18n);
    text->setSingleLine(false);
    this->rows = std::make_unique<settings_rows::Rows>(lines.getView(), std::move(wanted));
    // A line of the kit's saved the broker's settings: they are part of `conf`.
    this->rows->set_on_change([this]() {
        this->conf = sync_conf_edit::current();
        this->refresh();
    });
    cadran::List(lines, lines).apply(this->rows->icons());
    this->refresh();
    if (aurore::View* first = lines->getDefaultFocus()) aurore::Application::giveFocus(first);
    if (this->kind != Kind::LINK) return;
    this->status_timer.setCallback([this]() { this->refresh_status(); });
    this->status_timer.start(1000);
}

void SyncActivity::onResume()
{
    aurore::Activity::onResume();
    klog::verbose("sync", "Home Assistant: screen '{}' resumed", id_of(this->kind));
    if (this->rows) {
        // Back from a screen behind one of the lines: its settings may have changed.
        this->conf = sync_conf_edit::current();
        this->refresh();
    }
    ui::keep_focus(this);   // after a dialog whose opener went (ui.hpp)
}

void SyncActivity::commit(SyncConf next)
{
    sync_conf_edit::commit(this->conf, next, this->alive, [this](const SyncConf& shown) {
        this->conf = shown;
        this->refresh();
    });
}

void SyncActivity::refresh()
{
    klog::verbose("sync", "Home Assistant: screen '{}' refreshed (link {}, orders {})", id_of(this->kind), this->conf.enabled, sync_policy_name(this->conf.policy));
    if (this->kind == Kind::LINK) {
        const bool newer = sync_files::written_by_newer();
        const bool off   = !applies(Setting::Link, this->conf);
        ui::set_visible(title.getView(), off && !newer);
        ui::set_visible(text.getView(), off || newer);
        text->setText(newer ? "playguard/sync/state_newer"_i18n : "playguard/sync/off_text"_i18n);
        text->setThemeColor("textColor", newer ? "cadran/amber" : "cadran/text2");
        this->clear_said.clear();
        this->status_line.clear();
        this->refresh_status();
    }
    this->rows->refresh();
    // Decided in Home Assistant: in sight, greyed (A says where).
    if (aurore::DetailCell* cell = this->rows->cell("sy_discovery")) ui::show_writable(cell, !discovery_from_ha(this->conf));
}

void SyncActivity::refresh_status()
{
    const char*       color = nullptr;
    const std::string now   = status_text(this->conf, color);
    if (aurore::DetailCell* cell = this->rows->cell("sy_ha_install")) {
        const std::string newer = ha_update_flow::newer();
        cell->setDetailText(newer.empty() ? std::string() : aurore::getStr("playguard/tools/available", ha_update_flow::installed(), newer));
        cell->detail->setThemeColor("textColor", "cadran/amber");
    }
    // Above the lines while the link is on without TLS: the reminder, never blocking.
    if (applies(Setting::Link, this->conf) && !sync_files::written_by_newer()) {
        const std::string said = clear_words(sync_flow::status());
        if (said != this->clear_said) {
            this->clear_said = said;
            text->setText(said);
            text->setThemeColor("textColor", "cadran/amber");
            ui::set_visible(text.getView(), !said.empty());
        }
    }
    if (now == this->status_line) return;
    klog::debug("sync", "Home Assistant: {}", now);
    this->status_line = now;
    aurore::DetailCell* cell = this->rows->cell("sy_broker");
    cell->setDetailText(now);
    cell->detail->setThemeColor("textColor", color);
}

// The status in full: who holds the link, what went through, the last error.
void SyncActivity::show_status()
{
    const char* color = nullptr;
    std::string all   = status_text(this->conf, color);
    const sync_flow::Status st = sync_flow::status();
    const std::string clear = clear_words(st);
    if (!clear.empty()) all += "\n\n" + clear;
    const SyncStatus& l = st.link;
    if (st.agent) {
        all += "\n\n" + aurore::getStr("playguard/sync/status_agent", st.agent_version);
        if (st.agent_read_only) all += "\n" + "playguard/sync/status_agent_read_only"_i18n;
    }
    if (st.running) {
        all += "\n\n" + aurore::getStr("playguard/sync/status_counts", (int)l.publishes, (int)l.orders,
                                      (int)l.rejected, (int)st.pending);
        if (l.protocol)
            all += "\n" + aurore::getStr("playguard/sync/status_protocol", l.protocol == MQTT_V5 ? "5.0" : "3.1.1");
        if (l.last_result[0]) all += "\n" + aurore::getStr("playguard/sync/status_last", l.last_result);
        if (l.error[0]) all += "\n" + aurore::getStr("playguard/sync/status_error", l.error);
    }
    ui::info(all);
}

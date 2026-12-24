// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/published_activity.hpp"

#include "action/settings_facts.hpp"
#include "action/sync_conf_edit.hpp"
#include "ui/play_ui.hpp"
#include "util/sync_files.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

namespace
{
// The switches, in the order of the screen; the count of the link's screen
// is over this list.
constexpr bool SyncConf::* const FLAGS[] = {
    &SyncConf::publish_activity, &SyncConf::publish_games,    &SyncConf::publish_icons,
    &SyncConf::publish_console,  &SyncConf::publish_network,  &SyncConf::publish_hardware,
    &SyncConf::publish_serial,   &SyncConf::publish_report,
};

// The games' icons go with the games, the serial number with the hardware.
bool shown(const SyncConf& conf, bool SyncConf::*flag)
{
    settings_rules::Facts facts;
    settings_facts::link(facts, conf);
    if (flag == &SyncConf::publish_icons) return settings_rules::applies(settings_rules::Setting::PublishIcons, facts);
    if (flag == &SyncConf::publish_serial) return settings_rules::applies(settings_rules::Setting::PublishSerial, facts);
    return true;
}
}   // namespace

std::string PublishedActivity::summary(const SyncConf& conf)
{
    // What is not on the screen is not counted either.
    int on = 0, of = 0;
    for (bool SyncConf::*flag : FLAGS) {
        if (!shown(conf, flag)) continue;
        of++;
        on += (conf.*flag) ? 1 : 0;
    }
    return aurore::getStr("playguard/sync/published_count", on, of);
}

void PublishedActivity::onContentAvailable()
{
    klog::debug("published", "PublishedActivity: opened");
    note->setSingleLine(false);
    this->conf = sync_files::load();

    // The serial number is off by default and goes to the broker only, never
    // into a report; it is shown with the versions and hardware.
    for (const Item& p : this->items()) {
        aurore::BooleanCell* cell = p.cell;
        bool SyncConf::*flag = p.flag;
        cell->init(aurore::getStr(p.title), conf.*flag, [this, cell, flag](bool on) {
            SyncConf next = this->conf;
            next.*flag = on;
            if (!this->commit(next)) cell->setOn(this->conf.*flag, false);
        });
    }
    this->refresh();
}

PublishedActivity::~PublishedActivity()
{
    *alive = false;
}

bool PublishedActivity::commit(SyncConf next)
{
    if (settings_rules::fallback(next)) klog::info("published", "the games are not published any more: nor are their icons");
    return sync_conf_edit::commit(this->conf, next, this->alive, [this](const SyncConf& shown) {
        this->conf = shown;
        this->refresh();
    });
}

void PublishedActivity::refresh()
{
    klog::verbose("published", "PublishedActivity: refresh");
    for (const Item& p : this->items()) {
        p.cell->setOn(conf.*p.flag, false);
        ui::set_visible(p.cell, shown(conf, p.flag));
    }
    note->setText("playguard/sync/published_note"_i18n);
}

std::vector<PublishedActivity::Item> PublishedActivity::items()
{
    return {
        { pub_activity, "playguard/sync/publish_activity", &SyncConf::publish_activity },
        { pub_games, "playguard/sync/publish_games", &SyncConf::publish_games },
        { pub_icons, "playguard/sync/publish_icons", &SyncConf::publish_icons },
        { pub_console, "playguard/sync/publish_console", &SyncConf::publish_console },
        { pub_network, "playguard/sync/publish_network", &SyncConf::publish_network },
        { pub_hardware, "playguard/sync/publish_hardware", &SyncConf::publish_hardware },
        { serial, "playguard/sync/serial", &SyncConf::publish_serial },
        { report, "playguard/sync/report", &SyncConf::publish_report },
    };
}

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/settings_rules.hpp"

namespace settings_rules
{

bool applies(Setting s, const Facts& f)
{
    switch (s) {
        case Setting::DayLimits: return f.timer;
        // Every day at 0: there is no week to hold until the games are unblocked.
        case Setting::WeekLimit: return f.timer && !f.all_blocked;
        case Setting::BedtimeEnd: return f.any_bedtime;
        case Setting::TimeUp: return f.timer && f.timer_read && f.configured;
        // Suspending the game at the end would stop it at each pause. Set all the
        // same: shown, to say why they do nothing.
        case Setting::Pauses: return f.timer && (!(f.timer_read && f.configured && f.suspends) || f.pauses_on);
        // Only warning when the time is up, the alarm is all that says so: no
        // switch to turn it off (it is there while off, to turn it on).
        case Setting::Alarm: return f.advanced && (!(f.timer_read && f.configured && !f.suspends) || f.alarm_off);
        // Blocked, every day is at 0: Protection puts the limits back, this would forget them.
        case Setting::RemoveLimit: return f.timer_read && f.any_limit && !f.all_blocked;

        // Nothing gates play without a PIN; on, it is there to be turned off.
        case Setting::BlockAll: return f.all_blocked || (f.pin_known && f.timer);
        case Setting::ProtectApp: return !f.no_pin;
        case Setting::AskAgain: return !f.no_pin && f.protects;
        case Setting::LockMenu: return !f.no_pin || f.menu_locked;
        case Setting::ProtectHomebrew: return !f.no_pin && f.open_homebrew;
        case Setting::HomebrewPin: return !f.no_pin && f.pin_homebrew;
        case Setting::PhoneApp: return !f.no_phone_app;

        case Setting::LevelDetails: return f.custom_level;

        case Setting::Link: return f.link;
        case Setting::OrdersTimer: return f.link && f.orders;
        case Setting::AgentChecks: return f.agent;
        case Setting::PublishIcons: return f.games_sent;
        case Setting::PublishSerial: return f.hardware_sent;
        case Setting::DiscoveryPrefix: return f.link && f.discovery;

        // The console refuses it while it does not follow the Internet's time.
        case Setting::SetClock: return !f.switch2 && f.internet_time;

        case Setting::ClockWrite:
        case Setting::UnlinkPhone:
        case Setting::ChangeGames:
        case Setting::Homebrews:
        case Setting::Components:
        case Setting::SystemNotices:
        case Setting::ConsoleStorage:
        case Setting::GamePatches:
        case Setting::NintendoDns: return !f.switch2;
        case Setting::KaihenPlugin: return f.switch2;
        case Setting::COUNT: break;
    }
    return true;
}

bool discovery_from_ha(const Facts& f)
{
    return f.link && f.integration;
}

Agent agent_state(bool set, const Facts& f)
{
    return f.agent ? Agent::Works : set ? Agent::Kept : Agent::Install;
}

std::vector<uint16_t> week_limit_choices(const std::vector<uint16_t>& quick, uint16_t now, const Facts& f)
{
    if (f.agent) return quick;
    return now ? std::vector<uint16_t>{ now } : std::vector<uint16_t>{};
}

bool fallback(SyncConf& conf)
{
    // The icons are those of the games' list. The serial number needs nothing:
    // the link itself leaves it out with the hardware (sync_conf_publishes).
    if (conf.publish_games || !conf.publish_icons) return false;
    conf.publish_icons = false;
    return true;
}

Erasable erasable(const Facts& f)
{
    if (f.pin_known || f.level_set || (f.timer_read && f.configured)) return Erasable::SOMETHING;
    return f.no_pin && f.no_level && f.timer_read ? Erasable::NOTHING : Erasable::UNKNOWN;
}

}   // namespace settings_rules

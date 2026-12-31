// settings_rules — which settings mean something now, what is left to choose of
// them, and what a value that no longer goes with the others becomes. One table,
// read by the screens (a line that does not apply is not shown), by what is
// loaded from the SD card and by the orders. Pure: no console, no UI
// (tests/settings_rules). What it is asked with is read by action/settings_facts.
//
// A limit, a lock or the PIN is never changed here: a value that acts on nothing
// is kept, and the screen says so (Agent::Kept). fallback() only ever gives less
// (what is published), never more play or access to a child.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <vector>

#include "sync/sync_conf.h"

namespace settings_rules
{

// What the settings depend on. Something that could not be read counts as not
// known, and hides nothing: each default is the one that shows the most.
struct Facts
{
    // The play timer.
    bool timer        = true;    // the firmware has it (21.0.0+)
    bool timer_read   = true;
    bool configured   = true;    // a limit or a bedtime is set
    bool any_limit    = true;
    bool any_bedtime  = true;
    bool suspends     = false;   // the game stops when the time is up (not only a warning)
    bool alarm_off    = false;
    bool pauses_on    = false;   // the eye-care pauses are set
    bool all_blocked  = false;   // "Block all games" is on
    bool advanced     = true;    // the advanced actions are shown
    bool agent        = true;    // the Boréale agent is installed
    // The parental controls.
    bool no_pin       = false;   // read, and there is none
    bool pin_known    = true;    // read, and there is one
    bool protects     = true;    // PlayGuard asks for the PIN ("Protect PlayGuard" is not Never)
    bool menu_locked  = false;   // the homebrew menu is locked
    bool pin_homebrew = true;    // a homebrew asks for the PIN
    bool open_homebrew = true;   // one made here starts without it
    bool no_phone_app = false;   // read, and the phone app is not linked
    bool custom_level = true;    // the restriction level is Custom
    // The link with Home Assistant.
    bool link         = true;    // it is on
    bool orders       = true;    // the orders are not all refused
    bool games_sent   = true;    // the games are published
    bool hardware_sent = true;   // the console's hardware is
    bool discovery    = true;    // the console introduces itself to Home Assistant
    bool integration  = false;   // the integration is there (Home Assistant said its version)
    // The console's clock.
    bool internet_time = true;   // System Settings' "Synchronize clock via Internet"
    // The Custom or a preset level: set, or read as none. Neither: not read.
    bool level_set = false;
    bool no_level  = false;
    // The model: what is only one console's is not shown on the other.
    bool switch2 = false;
};

// What deleting the console's parental controls would find: a PIN, a level or
// a play-time limit (SOMETHING), none of the three, all read (NOTHING), or one
// of them not read and nothing seen in the others (UNKNOWN: never guessed).
enum class Erasable { SOMETHING, NOTHING, UNKNOWN };
Erasable erasable(const Facts& f);

enum class Setting
{
    // Play timer
    DayLimits,
    WeekLimit,
    BedtimeEnd,
    TimeUp,
    Pauses,
    Alarm,
    RemoveLimit,
    // Protection
    BlockAll,
    ProtectApp,        // "Protect PlayGuard with the PIN" and its pause of the parental controls
    AskAgain,          // the 5 minutes after which it asks again
    LockMenu,          // the homebrew menu's lock
    ProtectHomebrew,   // "Protect them all"
    HomebrewPin,       // the rules: the refused PINs, the opening screen, the week's openings
    PhoneApp,
    // Restrictions
    LevelDetails,      // the age and the two restrictions of the Custom level
    // Home Assistant
    Link,              // everything but how to connect
    OrdersTimer,       // "Orders may change the play time"
    AgentChecks,
    PublishIcons,
    PublishSerial,
    DiscoveryPrefix,   // where Home Assistant looks for what introduces itself
    // Clock
    SetClock,          // from a measurement
    // What is only one model's. On a Switch 2, what stays refused there
    // (action/switch2_writes) is not shown either; the refusal stays behind it.
    ClockWrite,        // any way of writing the network clock
    UnlinkPhone,       // unlinking the phone app
    ChangeGames,       // removing a game, an update or an add-on; accepting a version
    Homebrews,         // Atmosphère's forwarders and homebrew menu lock
    Components,        // the sysmodules' screen
    KaihenPlugin,      // the agent as a kaiHEN plugin (Switch 2 only)
    SystemNotices,     // the Atmosphère, hekate and firmware releases
    ConsoleStorage,    // sysMMC / emuMMC
    GamePatches,       // sigpatches and sys-patch
    NintendoDns,       // Atmosphère's redirection of Nintendo's servers
    COUNT,
};

// Whether the setting has any effect, or is worth showing to be undone.
bool applies(Setting s, const Facts& f);

// Whether Home Assistant decides if the console introduces itself: the
// integration turns it on or off after its own option, over what is chosen here.
bool discovery_from_ha(const Facts& f);

// A setting the Boréale agent carries out (the weekly limit, the pauses).
enum class Agent
{
    Works,     // the agent is there: the setting as usual
    Install,   // nothing set and no agent: the line offers to install it
    Kept,      // set, and nothing carries it out: said, and kept for the agent's return
};
Agent agent_state(bool set, const Facts& f);

// The weekly limits offered: every one of `quick` with the agent; without it
// none can be chosen, only the one set (`now`) kept or turned off.
std::vector<uint16_t> week_limit_choices(const std::vector<uint16_t>& quick, uint16_t now, const Facts& f);

// What is published once what it goes with is not: off. False when `conf`
// already says so.
bool fallback(SyncConf& conf);

}   // namespace settings_rules

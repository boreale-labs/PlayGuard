// Host tests for source/action/settings_rules.cpp: which settings apply, what is
// left to choose, and what a value that does not go with the others becomes.
#include "check.h"

#include <cstring>
#include <set>

#include "action/settings_rules.hpp"

using namespace settings_rules;

namespace
{
// `s` with one fact changed from the defaults (everything read, set and on).
bool with(Setting s, bool Facts::*fact, bool value)
{
    Facts f;
    f.*fact = value;
    return applies(s, f);
}

void test_nothing_known_hides_nothing()
{
    const Facts f;
    for (int s = 0; s < (int)Setting::COUNT; s++)
        CHECK(applies((Setting)s, f) || (Setting)s == Setting::Alarm || (Setting)s == Setting::KaihenPlugin);
}

// The entries of one model are not shown on the other: a new Setting has to be
// given its place here.
void test_each_model_lists_its_own()
{
    using S = Setting;
    const std::set<S> switch1_only = { S::SetClock, S::ClockWrite, S::UnlinkPhone, S::ChangeGames, S::Homebrews, S::Components,
                                       S::SystemNotices, S::ConsoleStorage, S::GamePatches, S::NintendoDns };
    const std::set<S> switch2_only = { S::KaihenPlugin };
    // Alarm needs a fact of its own to show (test_pauses_and_alarm).
    for (bool switch2 : { false, true }) {
        Facts f;
        f.switch2 = switch2;
        for (int i = 0; i < (int)S::COUNT; i++) {
            const S s = (S)i;
            if (s == S::Alarm) continue;
            CHECK(applies(s, f) == !(switch2 ? switch1_only : switch2_only).count(s));
        }
    }
}

void test_timer()
{
    for (Setting s : { Setting::DayLimits, Setting::WeekLimit, Setting::TimeUp, Setting::Pauses, Setting::BlockAll })
        CHECK(!with(s, &Facts::timer, false));
    CHECK(!with(Setting::WeekLimit, &Facts::all_blocked, true));
    CHECK(with(Setting::DayLimits, &Facts::all_blocked, true));   // it says they are blocked
    CHECK(!with(Setting::RemoveLimit, &Facts::all_blocked, true));
    CHECK(!with(Setting::RemoveLimit, &Facts::any_limit, false));
    CHECK(!with(Setting::BedtimeEnd, &Facts::any_bedtime, false));
    CHECK(!with(Setting::TimeUp, &Facts::configured, false));
    CHECK(!with(Setting::TimeUp, &Facts::timer_read, false));
}

void test_pauses_and_alarm()
{
    Facts f;
    f.suspends = true;
    CHECK(!applies(Setting::Pauses, f));
    f.pauses_on = true;   // set: shown, to say why they do nothing
    CHECK(applies(Setting::Pauses, f));
    f = {};
    f.suspends = true;
    f.configured = false;   // nothing suspends anything yet
    CHECK(applies(Setting::Pauses, f));

    f = {};
    CHECK(!applies(Setting::Alarm, f));   // only a warning: the alarm stays
    f.alarm_off = true;
    CHECK(applies(Setting::Alarm, f));    // to turn it back on
    f = {};
    f.suspends = true;
    CHECK(applies(Setting::Alarm, f));
    f.advanced = false;
    CHECK(!applies(Setting::Alarm, f));
}

void test_pin()
{
    Facts f;
    f.no_pin    = true;
    f.pin_known = false;
    for (Setting s : { Setting::BlockAll, Setting::ProtectApp, Setting::AskAgain, Setting::LockMenu, Setting::ProtectHomebrew,
                       Setting::HomebrewPin })
        CHECK(!applies(s, f));
    // What is on stays in sight, to be turned off.
    f.all_blocked = f.menu_locked = true;
    CHECK(applies(Setting::BlockAll, f));
    CHECK(applies(Setting::LockMenu, f));
    // Not read: nothing is hidden, but nothing new is offered that blocks play.
    f = {};
    f.pin_known = false;
    CHECK(applies(Setting::ProtectApp, f));
    CHECK(applies(Setting::LockMenu, f));
    CHECK(!applies(Setting::BlockAll, f));

    CHECK(!with(Setting::AskAgain, &Facts::protects, false));
    CHECK(with(Setting::ProtectApp, &Facts::protects, false));
    CHECK(!with(Setting::HomebrewPin, &Facts::pin_homebrew, false));
    CHECK(with(Setting::ProtectHomebrew, &Facts::pin_homebrew, false));
    // Every one protected already: nothing left to protect, the rules stay.
    CHECK(!with(Setting::ProtectHomebrew, &Facts::open_homebrew, false));
    CHECK(with(Setting::HomebrewPin, &Facts::open_homebrew, false));
    CHECK(!with(Setting::PhoneApp, &Facts::no_phone_app, true));
    CHECK(!with(Setting::LevelDetails, &Facts::custom_level, false));
}

void test_link_and_clock()
{
    CHECK(!with(Setting::Link, &Facts::link, false));
    CHECK(!with(Setting::OrdersTimer, &Facts::link, false));
    CHECK(!with(Setting::OrdersTimer, &Facts::orders, false));
    CHECK(with(Setting::Link, &Facts::orders, false));
    CHECK(!with(Setting::AgentChecks, &Facts::agent, false));
    CHECK(with(Setting::AgentChecks, &Facts::link, false));   // the agent checks without the link too
    CHECK(!with(Setting::PublishIcons, &Facts::games_sent, false));
    CHECK(!with(Setting::PublishSerial, &Facts::hardware_sent, false));
    CHECK(!with(Setting::DiscoveryPrefix, &Facts::discovery, false));
    CHECK(!with(Setting::SetClock, &Facts::internet_time, false));

    // The integration decides on the discovery, while the link reaches it.
    Facts f;
    CHECK(!settings_rules::discovery_from_ha(f));
    f.integration = true;
    CHECK(settings_rules::discovery_from_ha(f));
    CHECK(settings_rules::applies(Setting::DiscoveryPrefix, f));
    f.link = false;
    CHECK(!settings_rules::discovery_from_ha(f));
}

void test_agent()
{
    Facts f;
    CHECK(agent_state(false, f) == Agent::Works && agent_state(true, f) == Agent::Works);
    CHECK(week_limit_choices({ 180, 300 }, 600, f) == std::vector<uint16_t>({ 180, 300 }));
    f.agent = false;
    CHECK(agent_state(false, f) == Agent::Install);
    CHECK(agent_state(true, f) == Agent::Kept);
    // The limit set is never dropped, only kept or turned off by the parent.
    CHECK(week_limit_choices({ 180, 300 }, 600, f) == std::vector<uint16_t>({ 600 }));
    CHECK(week_limit_choices({ 180, 300 }, 0, f).empty());
}

void test_erasable()
{
    using settings_rules::Erasable;
    Facts f;
    // Nothing read, as settings_facts says it. The defaults of Facts say the
    // opposite (a PIN and a limit), to hide no setting.
    f.pin_known = f.timer_read = f.configured = false;
    CHECK(erasable(f) == Erasable::UNKNOWN);
    f.no_pin = f.no_level = f.timer_read = true;
    CHECK(erasable(f) == Erasable::NOTHING);
    // Any one of the three is something to delete.
    f.configured = true;
    CHECK(erasable(f) == Erasable::SOMETHING);
    f.configured = false;
    f.no_level = false, f.level_set = true;
    CHECK(erasable(f) == Erasable::SOMETHING);
    f.level_set = false;
    CHECK(erasable(f) == Erasable::UNKNOWN);   // the level not read
    f.no_level = true, f.no_pin = false;
    CHECK(erasable(f) == Erasable::UNKNOWN);   // the PIN not read
    f.pin_known = true, f.timer_read = false;
    CHECK(erasable(f) == Erasable::SOMETHING);   // one seen is enough
}

void test_fallback()
{
    SyncConf c;
    std::memset(&c, 0, sizeof(c));
    c.publish_games = c.publish_icons = c.publish_serial = true;
    CHECK(!fallback(c) && c.publish_icons);
    c.publish_games = false;
    CHECK(fallback(c) && !c.publish_icons);
    CHECK(c.publish_serial && !c.publish_games);   // the rest as it was
    CHECK(!fallback(c));                           // once
}
}   // namespace

int main()
{
    test_nothing_known_hides_nothing();
    test_each_model_lists_its_own();
    test_timer();
    test_pauses_and_alarm();
    test_pin();
    test_link_and_clock();
    test_agent();
    test_erasable();
    test_fallback();
    return CHECK_DONE("settings_rules");
}

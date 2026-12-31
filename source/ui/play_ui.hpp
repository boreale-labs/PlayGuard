// ui — what PlayGuard adds to the kit's ui/ui.hpp (helpers shared by every
// app), in the same namespace: the PIN and minutes dialogs, the text of the
// console's compatibility, serial and patches, the main screen's tab
// positions, the unlock the title says, and PlayGuard's palette.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <optional>
#include <cstdint>
#include <functional>
#include <iterator>
#include <string>

#include "ui/play_text.hpp"
#include "ui/ui.hpp"
#include "util/patches.hpp"
#include "util/pctl_ops_c.hpp"
#include "util/prodinfo.hpp"

namespace ui
{
// An action tile's reading (cadran::List::tiles(…, false)) in the tone of its
// state: amber, and an amber outline, when it needs the user; calm otherwise.
inline void tile_tone(aurore::DetailCell* cell, bool warn)
{
    cell->detail->setThemeColor("textColor", warn ? "cadran/amber" : "cadran/text2");
    cell->setThemeColor("borderColor", warn ? "cadran/amber_line" : "cadran/line");
}


// PlayGuard is open over a game (the Album in its place): nothing goes over the
// network by itself then, nor comes up.
bool game_behind();

// Reads the stored PIN (pctl_get_pin) and shows it in large digits, or a
// dialog with the error. The app's copies are wiped as soon as the label
// holds the text. True when it was shown; `on_close` then runs once it is
// closed (OK or B). Used by PIN › Show the PIN.
bool show_pin_dialog(std::function<void()> on_close = nullptr);

// Closes `screen`, one frame later, only if it is still the top of the stack.
// A bare popActivity() would close whatever is on top by then: the lock
// screen the focus return pushed in between, which would go without the PIN.
void pop_screen(aurore::Activity* screen);

// A duration set with the stick (15 min a step, 5 with L and R, up to
// 24:00; "no limit" starts at 1 h). The callback only on confirm.
void prompt_minutes(const std::string& header, uint16_t current, std::function<void(uint16_t)> on_value);

// The first day of the week PlayGuard draws, 0 Sunday to 6 Saturday: the one
// chosen in Preferences, else CLDR's for the language in use (util/week_start).
int week_first();

// Compatibility with the firmware, shown beside the firmware text.
std::string compat_text(const SysInfo& info, const char** color = nullptr);

// The other system (sysMMC from emuMMC, or an emuMMC set up on the card from
// sysMMC) has its own parental controls, out of PlayGuard's sight; "" if none.
std::string other_storage_note(const SysInfo& info);
// The serial-number warning only applies on emuMMC: on sysMMC the real serial
// is normal (online play), blanking it would cut Nintendo's services.
bool        serial_warning(const SysInfo& info);
// The console's real serial number: the system's when Atmosphère does not
// blank it, else read from its PRODINFO backup on the SD card
// (util/prodinfo.hpp). `note` says where it comes from, the whole number in
// it ("" serial: not found, and why). Looked up once per run.
struct RealSerial
{
    std::string      serial;
    std::string      note;
    prodinfo::Source source = prodinfo::Source::None;   // when blanked
};
const RealSerial& real_serial(const SysInfo& info);
// real_serial() with the middle masked ("XAW1000•••••01"), or "Unavailable".
std::string serial_text(const SysInfo& info);
bool        patches_warning(const patches::Report& report);
std::string patches_text(const patches::Report& report, const char** color = nullptr);
// Explanation under the Game patches line ("" when there is nothing to say);
// *warn tells whether it is a warning (amber) or a plain note.
std::string patches_note(const patches::Report& report, const SysInfo& info, bool* warn);

// Sidebar positions of the main screen tabs, in the order of
// resources/xml/activity/main.xml (separators count as positions).
namespace tab
{
constexpr int dashboard    = 0;
constexpr int activity     = 1;   // play time per game
constexpr int play_timer   = 3;   // the limits, bedtime, breaks, the network clock
constexpr int protection   = 4;   // age restrictions, PIN, unlock, companion app, forwarders, delete
constexpr int console      = 5;   // installed games, firmware, storage, serial, patches
constexpr int connections  = 6;   // Home Assistant, Lantern server, components, the Boréale homebrews
constexpr int backups      = 7;   // the settings backups and the change history
constexpr int preferences  = 9;   // the app's settings
constexpr int about        = 10;  // help, updates, version, credits
constexpr int home         = 100; // no tab: the main screen itself, when it is in tiles (activity/home_tiles)
// The n-th tab (0 = Today) as a sidebar position (separators count).
constexpr int of(int n)
{
    constexpr int positions[] = { dashboard, activity, play_timer, protection, console, connections, backups, preferences, about };
    return n >= 0 && n < (int)std::size(positions) ? positions[n] : dashboard;
}
// One of the seven sections of the settings: the others are what play was.
constexpr bool is_section(int position) { return position != dashboard && position != activity && position != home; }
// A tab's icon, the same in every look.
constexpr const char* icon(int position)
{
    switch (position) {
        case dashboard: return "today";
        case activity: return "activity";
        case play_timer: return "timer";
        case protection: return "shield";
        case console: return "gamepad";
        case connections: return "server";
        case backups: return "save";
        case preferences: return "settings";
        case about: return "info";
        default: return "";
    }
}
}   // namespace tab

// Temporary unlock as last read by any tab (`valid` false: the read failed,
// keep the previous value). The main screen's title says it while unlocked.
void note_unlocked(bool valid, bool unlocked);
bool known_unlocked();
// That unlock is PlayGuard's own pause while the parent is in it
// (action/session_pause), not one to turn back on: said calmly.
void note_paused(bool paused);
bool known_paused();
// Parental controls on or off, as last read by any tab (no value yet, or
// `valid` false: the read failed, keep the previous one).
void note_restriction(bool valid, bool enabled);
std::optional<bool> known_restriction();
// Fired when what the three above say changes (view/parental_mark).
aurore::VoidEvent* parental_changed();

// PlayGuard's own theme keys (ui/palette.hpp) in both variants, with the
// pairs they keep readable: before the window, whose theme file then
// changes them like any other key.
void install_palette();

// A moment of the console's: "Wed 7 Oct · 14:00" this year, its date alone
// ("7 October 2025") before; "—" for 0. In a screen: a file keeps time_text().
std::string when_text(uint64_t posix);

}   // namespace ui

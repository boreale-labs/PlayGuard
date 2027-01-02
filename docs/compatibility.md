# Compatibility

Supported firmware, Atmosphère and launchers, emuMMC and sysMMC, and how PlayGuard compares with a replacement sysmodule. Back to the [README](../README.md).

## Supported versions

**Tested on a console** — PlayGuard was run on these:

- **Firmware 23.6.0** — Atmosphère 1.12.x
- **Firmware 23.0.1** — Atmosphère 1.12.1
- **Firmware 22.0.0, 22.1.0, 22.5.0** — Atmosphère 1.11.x
- hbmenu, sphaira and the Homebrew App Store

**Should work, untested** — nothing in PlayGuard rules these out, but no one has reported them yet ([reports welcome](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)). Each firmware needs an Atmosphère that boots it: the one listed or any newer one. The website's compatibility page shows these reports with those left on PlayGuard's [Bivouac sheet](https://bivouac.boreale.dev/app/playguard/).

- **Firmware 23.0.0** — Atmosphère 1.12.0. Same commands as 23.0.1 in the [switchbrew](https://switchbrew.org/wiki/Parental_Control_services) table.
- **Firmware 21.0.0 → 21.2.0** — Atmosphère 1.10.x. Every feature.

**Before 21.0.0, everything but the play timer** — restrictions, PIN, temporary unlock, activity, network clock, companion app and history work. The play timer's settings block (0x44 bytes) only has this layout since 21.0.0, so PlayGuard turns off what lives in it: the daily limits, the bedtime alarm, extra time and *Block all games*.

- **Firmware 20.0.0 → 20.5.0** — Atmosphère 1.9.x
- **Firmware 19.0.x** — Atmosphère 1.8.0
- **Firmware 18.0.0 → 18.1.0** — Atmosphère 1.7.x
- **Firmware 17.0.x** — Atmosphère 1.6.x
- **Firmware 16.0.0 → 16.1.0** — Atmosphère 1.5.x
- **Firmware 15.0.x** — Atmosphère 1.4.x
- **Firmware 14.x** — Atmosphère 1.3.x
- **Firmware 13.x** — Atmosphère 1.1.0 → 1.2.6
- **Firmware 12.x and older** — Atmosphère 1.0.0 and older

PlayGuard checks that Atmosphère runs, not which version: what counts is the firmware it boots. *Console* shows both.

## Things to know

### Launchers

Launching over a game (title override) is recommended. The app says whether it runs as an application (over a game, or from its own forwarder on the HOME menu) or as an applet (album). Over a game, the console counts PlayGuard's time as that game's. In the activity, it goes to the user picked at launch: open it with a parent's user, not a child's. The play timer is the console's, the same for every user: it counts that time whoever opened PlayGuard, unless the timer is off or the PIN has paused parental controls ([details](features.md#the-pin-pauses-parental-controls-while-you-are-in-playguard)).

### Replacement HOME menus

The HOME menu is what checks the console's limits before a game starts, so a replacement HOME menu has to do it too. [SwitchU](https://github.com/PoloNX/SwitchU) does from version 1.4.2: its author tested it with PlayGuard, and it respects the play-time limits, the launch and resume restrictions, the parent's unlock with the PIN and the lock when time is up. Other replacement menus have not been tested ([reports welcome](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)).

### Nintendo Switch 2

Experimental, from 1.5.0, and far less tried than on a Switch: keep a copy of your SD card. Releases carry `playguard-switch2.zip` for a Switch 2 under kaiHEN; there is no Atmosphère for it. It writes as on a Switch 1, without developer mode: the PIN (on the console's own screen), the level and its restrictions, the play timer, extra time, remote orders and the deletion of parental controls. The console's clock, unlinking the phone app and removing games are not available there. A console probe checked most of these writes on firmware 23.0.1; PlayGuard's own have not been checked on a console, and on another firmware it asks before writing. Nothing about Atmosphère (its versions, signature patches, forwarders, DNS redirection) is checked or shown there. *Connections › Boreale Link* installs, starts, stops and removes the agent there, as a kaiHEN plugin; Pulka carries the same plugin and shows the same screen, and neither puts its copy over a newer one; it needs kaiHEN 1.0.0 or later (ouncebrew/kaihen) — under an older one it says so, or asks to restart the console when the card is already up to date, and the rest of PlayGuard keeps working. It has not been tried on a console either. On a Switch 2, the agent can also show a short card over the game (10 minutes left, time added, limit or bedtime with the alarm off): off by default, turned on in the agent's screen, and not tried on a console yet. Its shared agent is a kaiHEN plugin that starts with kaiHEN, which its screen lets you turn off. In developer mode, *Connections › Components* also offers the Switch 2 build of Boréale's console probe; neither the Switch agent nor the recovery module is listed there. If the console freezes at kaiHEN's launch, delete the `kaihen/plugins/boreale-link/` folder from the SD card, or put an empty `flags/manual.flag` file back in it.

### Newer firmware

Above the newest firmware tested on a console, PlayGuard opens **read-only** and checks whether a newer release supports it. If one does, it offers to update (in PlayGuard itself, through sphaira or the Homebrew App Store). Otherwise you choose: read-only, read-only with the developer tools (to investigate the firmware), or every feature at your own risk. The choice can be remembered for that firmware and app version; *Console › Compatibility* brings the screen back. On that screen it also counts other players' reports for this firmware and console model (how many say it works, with or without a parental control setting changed, how many had problems): they only inform, and nothing is unlocked by them. They are read from a file on GitHub as the screen opens; offline, the screen says so and everything else works the same.

**Validated firmware.** When enough players report that changing a parental control setting works on a newer firmware, with no failure, PlayGuard's author may add it to a public [validated list](../validated-firmware.json) for that console model. At each start on a newer firmware, PlayGuard reads that list from GitHub (nothing is kept on the console): if your firmware is on it, for your version of PlayGuard or an older one, every feature is available as on a tested firmware, without the screen. A choice you asked it to remember still applies. Offline, or if the list cannot be read, PlayGuard is read-only and you choose, as above. A firmware removed from the list is read-only again at the next start; until then the agent goes on as PlayGuard last left it.

### emuMMC and sysMMC

Each has its own parental controls, and PlayGuard only sees those of the system it runs on. On emuMMC, *Console* and *First steps* say so; on sysMMC too, when an emuMMC is set up on the SD card. Set the controls on both, or hide the hekate boot menu so that a child cannot pick the other system. PlayGuard keeps each system's history, backups and state apart (the sysMMC and the emuMMC, in `nand/`); the preferences and profiles are shared.

### Can it get the console banned?

PlayGuard never contacts Nintendo: online, it only reaches public time servers, GitHub (other players' reports on a newer firmware, updates, and the reports you send), switchbrew (the latest firmware and its release notes) and the Homebrew App Store's CDN, `switch.cdn.fortheusers.org` (the version of PlayGuard it lists). What gets consoles banned is custom firmware or an emuMMC going online to Nintendo ([switchbrew FAQ](https://switchbrewdocs.readthedocs.io/en/latest/faq.html)). No ban tied to parental-control or clock changes is documented; that is not a guarantee.

### A console without Internet

That is what PlayGuard is for, and the play timer still needs a network clock that has been set. With no time server to ask, *Play timer › Network clock › Measure* offers to set it to the console clock instead: check the console clock first, with *Synchronize Clock via Internet* off, and turn that setting on only afterwards (see [network clock](features.md#no-server-answers)).

### Phone notifications

Since 22.0.0, a console still linked to the phone app may notify the parent when the PIN is entered on the console ([switchbrew](https://switchbrew.org/wiki/22.0.0)). Whether PlayGuard's own unlocks trigger it is unknown.

## Why PlayGuard

Children love video games, and video games mean screens: a limit is part of looking after them. On an unmodified Switch, Nintendo's phone app took care of it. Once the console runs custom firmware, a whole new world opens up — and parental control goes out of the window, because the phone app no longer reaches the console. Knowing how long they played, setting a limit, getting the game stopped without a fight or one more "five more minutes" became hard.

The few tools that existed did not do the job: activity reports that were barely maintained and not very detailed, parental controls that were rough and unfinished. And I did not want a custom replacement either, or a sysmodule always running in the background. The idea was to **reuse the console's own parental controls as much as possible**, with everything they already do — the limit, the PIN, the warnings, the suspension — and to bring their settings back onto the console. That is PlayGuard.

Driving the console's own controls also opens the door to much more: reporting play time to a home server, taking orders from it, Home Assistant, automations. The first step is here, an optional link to Home Assistant over MQTT ([guide](home-assistant.md)); where it could go next is in the [roadmap's horizon](../ROADMAP.md#horizon).

## PlayGuard or a replacement sysmodule?

PlayGuard drives the parental controls built into the console (the `pctl` service), offline. The other approach replaces them with a sysmodule, for instance [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) (a sysmodule and a Tesla / Ultrahand overlay).

| | PlayGuard | A replacement sysmodule |
|---|---|---|
| **Play-time limit** | One for the console (the console's own timer) | One per user account |
| **PIN, warnings, suspension** | The console's | Its own |
| **In the background** | Nothing (the optional recovery sysmodule only acts at boot, when a `RESCUE` file asks it to; the Home Assistant link's agent, also optional, runs only once installed) | A sysmodule, from boot |
| **After a firmware update** | The console's controls keep working; PlayGuard opens read-only until a version supports the firmware | The controls depend on the sysmodule still working |
| **Deleted from the SD card** | The limits stay on the console | The controls go with it |

**Need a different limit for each child?** Pick a replacement sysmodule — the console's timer has one limit for the whole console. Otherwise, PlayGuard keeps Nintendo's controls and just brings their settings to the console.

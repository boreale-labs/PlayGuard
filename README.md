<div align="center">

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/banner-light.webp">
  <img src=".github/readme/banner-dark.webp" alt="PlayGuard: parental controls for the Nintendo Switch, on the console" width="760">
</picture>

</div>

# PlayGuard

A homebrew app that sets the Nintendo Switch's own parental controls from the console: play-time limits, bedtime, age rating, PIN. It covers what Nintendo's phone app does, without the phone, a Nintendo account or an internet connection.

PlayGuard writes the settings of the system's `pctl` service. The console enforces them, so nothing has to stay running.

[![latest release](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fraw.githubusercontent.com%2Fboreale-labs%2FPlayGuard%2Fmain%2F.release-please-manifest.json&query=%24%5B%27.%27%5D&prefix=v&label=release&color=blue)](https://github.com/boreale-labs/PlayGuard/releases/latest)
[![downloads](https://img.shields.io/github/downloads/boreale-labs/PlayGuard/total)](https://github.com/boreale-labs/PlayGuard/releases)
[![build](https://github.com/boreale-labs/PlayGuard/actions/workflows/build.yml/badge.svg)](https://github.com/boreale-labs/PlayGuard/actions/workflows/build.yml)
[![license: GPLv3](https://img.shields.io/badge/license-GPLv3-blue.svg)](LICENSE)

[Download](https://github.com/boreale-labs/PlayGuard/releases/latest) · [Documentation](https://guard.boreale.dev/?utm_source=github&utm_medium=readme) · [Simulator in the browser](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=readme) · [Locked out?](https://guard.boreale.dev/docs/troubleshooting/?utm_source=github&utm_medium=readme#locked-out) · [GBAtemp thread](https://gbatemp.net/threads/release-playguard-1-0-0-the-switchs-built-in-parental-controls-set-offline-on-atmosphere.685294/)

## Requirements

- A Nintendo Switch running **Atmosphère**. A Switch 2 under kaiHEN is supported experimentally, with its own file, `playguard-switch2.zip` ([what works there](https://guard.boreale.dev/docs/compatibility/?utm_source=github&utm_medium=readme#nintendo-switch-2)).
- Firmware 21.0.0 or newer for every feature; older ones get everything but the play timer. ![newest firmware the latest release supports](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fgithub.com%2Fboreale-labs%2FPlayGuard%2Freleases%2Flatest%2Fdownload%2Fcompat.json&query=%24.fw_tested_max&label=latest%20release%3A%20up%20to%20firmware&color=blue)
- On a firmware newer than that, PlayGuard opens read-only until a release supports it ([compatibility](https://guard.boreale.dev/docs/compatibility/?utm_source=github&utm_medium=readme)).

> [!WARNING]
> PlayGuard uses the restricted `pctl` service, some of it through `*ForDebug` commands. Use it at your own risk.

## Install

1. Install *PlayGuard* from the Homebrew App Store or sphaira's App Store, or extract `playguard.zip` from the [latest release](https://github.com/boreale-labs/PlayGuard/releases/latest) to the root of the SD card.
2. Open the homebrew menu over a game (hold **R** while starting it, not in applet mode), with a parent's user, and start PlayGuard. *First steps* sets the PIN, a limit and the clock.

If the console is still linked to Nintendo's [phone app](https://apps.apple.com/app/id1190074407), use *Protection › Parental Controls app*: its next sync would overwrite the settings.

## Features

- **Play timer**: a limit for every day or per day of the week, a weekly budget, extra time, *Stop for today*, *Block all games*. When the time is up, the console suspends the game or only warns.
- **Bedtime and breaks**: one bedtime or one per day, periodic pauses.
- **Protection**: age rating, communication, PIN, temporary unlock.
- **Activity**: play time per day, game and account, with export, kept on the SD card.
- **Forwarders**: PlayGuard and other homebrew on the HOME menu, behind the PIN if wanted.
- **Backups and history**: each change is logged and can be undone; settings are saved to one file.
- **Console tools**: NTP clock check, integrity check and repair of installed games, journal, diagnostic report.
- **Remote link** (optional, off by default): MQTT over the local network, with Home Assistant discovery. [Guide](docs/home-assistant.md)
- 15 languages, light and dark, [theme files](docs/themes.md).

[Full list](https://guard.boreale.dev/docs/features/?utm_source=github&utm_medium=readme)

## Screenshots

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/today-light.webp">
  <img src=".github/readme/today-dark.webp" alt="Today: 40 minutes left out of 2 hours, extra time, stop for today, bedtime at 21:00" width="100%">
</picture>

<table>
<tr>
<td width="33%">

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/rules-light.webp">
  <img src=".github/readme/rules-dark.webp" alt="Rules: 2 hours on weekdays, 3 hours at the weekend, bedtime" width="100%">
</picture>

</td>
<td width="33%">

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/week-light.webp">
  <img src=".github/readme/week-dark.webp" alt="The week: play time per day, per game and per account" width="100%">
</picture>

</td>
<td width="33%">

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/child-light.webp">
  <img src=".github/readme/child-dark.webp" alt="Child view: the time left and when play ends" width="100%">
</picture>

</td>
</tr>
</table>

<sub>From left to right: rules, activity, child view. These show the Horizon look of the next version (`main`, and the simulator); 1.x releases up to now have the previous look.</sub>

## Works with PlayGuard

Projects made by others. Boréale neither writes nor checks them: take questions and problems to their authors.

- [Ask for Time](https://github.com/sobraghe/ask-for-time), by sobraghe: the child asks for more time on the console and the parent answers from a phone. It also needs the panel below, with the same requirements.
- [Parental Control panel](https://github.com/sobraghe/parental-control-panel), by sobraghe: a web page to manage play time from a phone or a computer. It needs PlayGuard connected to an MQTT broker; for now, its author says, the console has to connect without encryption.
- [SwitchU](https://github.com/PoloNX/SwitchU), by PoloNX: a replacement HOME menu that keeps to the limits since its version 1.4.2.

## Known limits

- The console has a single play timer, shared by every user: there is no limit per child.
- Changing the console's clock starts the day's count again, and an emuMMC has parental controls of its own.
- Someone with a computer and the SD card can get around it. [What to check](https://guard.boreale.dev/docs/troubleshooting/?utm_source=github&utm_medium=readme#the-child-played-past-the-limit)
- A replacement HOME menu has to support the limits itself, as SwitchU does ([details](https://guard.boreale.dev/docs/compatibility/?utm_source=github&utm_medium=readme#replacement-home-menus)).

## Build

```sh
git clone --recursive https://github.com/boreale-labs/PlayGuard && cd PlayGuard
make test        # host tests: gcc, g++, zlib headers
make desktop     # the UI against a simulated console: X11, Wayland and D-Bus dev packages
make web         # the same simulator for a browser: Emscripten
make             # playguard.nro: devkitPro's switch-dev
make dist        # playguard.zip, laid out for the SD card
```

[Every target and what it needs](docs/contributing/build.md) · [simulator variables](docs/contributing/simulator.md) · [tests and CI](docs/contributing/tests.md)

The simulator also runs online: [Unlocked for now](https://guard.boreale.dev/simulator/?unlocked=1&utm_source=github&utm_medium=readme) · [Time's up](https://guard.boreale.dev/simulator/?restricted=1&utm_source=github&utm_medium=readme) · [First start, no PIN](https://guard.boreale.dev/simulator/?not_set_up=1&utm_source=github&utm_medium=readme) · [On the TV, larger text](https://guard.boreale.dev/simulator/?docked=1&utm_source=github&utm_medium=readme)

## How it is built

| Path | |
|---|---|
| `source/core/` | C layer over libnx: `pctl`, play data, installed games |
| `source/util/`, `source/action/` | configuration, history, backups, the flows behind the screens (no UI) |
| `source/activity/`, `source/tab/`, `source/view/`, `source/ui/` | screens, in C++ and XML |
| `source/sim/` | the simulated console of the desktop and web builds |
| `sysmodule/` | the optional recovery sysmodule ([README](sysmodule/README.md)) |
| `library/` | submodules: [Aurore](https://github.com/boreale-labs/Aurore) (UI), [boreale-kit](https://github.com/boreale-labs/boreale-kit) (shared screens), [boreale-link](https://github.com/boreale-labs/boreale-link) (MQTT, TLS, agent), [lantern-sdk](https://github.com/boreale-labs/lantern-sdk) |

[Code layout](docs/contributing/layout.md) · [how the Switch's parental controls work](docs/parental-controls.md) (services, commands, play-timer block) · [`config.json`](docs/config.md) · [companion app](docs/companion-app.md) · [remote link protocol](docs/sync-protocol.md)

## Contributing

[CONTRIBUTING.md](CONTRIBUTING.md) · [Roadmap](ROADMAP.md) · [Changelog](CHANGELOG.md) · [Code of conduct](CODE_OF_CONDUCT.md) · [Security](SECURITY.md)

## How it's made

[![Human-led, AI-assisted](https://raw.githubusercontent.com/boreale-labs/boreale/main/branding/badge-ai.svg)](https://boreale.dev/how/?utm_source=github&utm_medium=readme)

PlayGuard is built by [JigSawFr](https://github.com/JigSawFr), a full-stack
engineer who has shipped production software for years, with AI coding
assistants as part of the toolbox.

- **I decide**: architecture, scope, what ships and what doesn't.
- **AI helps write**: first drafts of code and tests, docs, and the translations.
- **I review everything**: every change is read, tested (on a real console when it touches
  the console) and signed before it reaches `main`.

Nothing in the app or its sysmodule calls an AI service. More on [boreale.dev](https://boreale.dev/how/?utm_source=github&utm_medium=readme).

## License and credits

**GPLv3**, see [`LICENSE`](LICENSE). Maintained by [JigSawFr](https://github.com/JigSawFr), part of [Boréale](https://boreale.dev/?utm_source=github&utm_medium=readme) with [Pulka](https://github.com/boreale-labs/Pulka) and [Aurore](https://github.com/boreale-labs/Aurore).

<details>
<summary>Credits</summary>
<br>

- A fork of [Pctl Manager](https://github.com/tailiang2008) by Taylor; fw 22.5 fixes and NTP sync from [anbingxi/NX-Pctl-Manager](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).
- Built with [borealis](https://github.com/xfangfang/borealis) (Apache 2.0, through [Aurore](https://github.com/boreale-labs/Aurore), our fork), [QR Code generator](https://github.com/nayuki/QR-Code-generator) (MIT), [Twemoji](https://github.com/jdecked/twemoji) (CC-BY 4.0) and the [Sora](https://github.com/sora-xor/sora-font) typeface (OFL 1.1), and, in the Mosaic and Horizon appearances, [Inter](https://rsms.me/inter/) (OFL 1.1); off the console, the simulators and desktop builds draw their text in [Inter](https://rsms.me/inter/) and their buttons with [PromptFont](https://shinmera.com/promptfont) (both OFL 1.1, through Aurore).
- The optional game covers: data from [IGDB.com](https://www.igdb.com/), named by [Atlas](https://atlas.boreale.dev/?utm_source=github&utm_medium=readme) and served by [wsrv.nl](https://wsrv.nl/).
- Command reference from [switchbrew](https://switchbrew.org/wiki/Parental_Control_services).
- The installed games check and its repairs follow [Goldleaf](https://github.com/XorTroll/Goldleaf) and [sphaira](https://github.com/ITotalJustice/sphaira) (GPLv3), with the ns and es command numbers of [libnx-ext](https://github.com/XorTroll/libnx-ext) (MIT).
- The NRO forwarders are built as sphaira builds them, their program sphaira's hbl, after [nx-hbloader](https://github.com/switchbrew/nx-hbloader) (ISC).

</details>

<sub>PlayGuard is not affiliated with or endorsed by Nintendo. Nintendo Switch is a trademark of Nintendo.</sub>

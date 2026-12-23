<div align="center">

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/banner-light.webp">
  <img src=".github/readme/banner-dark.webp" alt="PlayGuard: let the console say stop" width="100%">
</picture>

### PlayGuard — Nintendo Switch parental controls, right on the console

A limit for each day, a bedtime and a PIN, set on your modded Switch.<br>
No phone, no Nintendo account, no internet.

[![latest release](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fraw.githubusercontent.com%2Fboreale-labs%2FPlayGuard%2Fmain%2F.release-please-manifest.json&query=%24%5B%27.%27%5D&prefix=v&label=release&color=blue)](https://github.com/boreale-labs/PlayGuard/releases/latest)
[![downloads](https://img.shields.io/github/downloads/boreale-labs/PlayGuard/total)](https://github.com/boreale-labs/PlayGuard/releases)
[![license: GPLv3](https://img.shields.io/badge/license-GPLv3-blue.svg)](LICENSE)

[**Download**](https://github.com/boreale-labs/PlayGuard/releases/latest) ·
[**Try&nbsp;it&nbsp;in&nbsp;your&nbsp;browser**](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=readme) ·
[**Documentation**](https://guard.boreale.dev/?utm_source=github&utm_medium=readme) ·
[**Locked&nbsp;out?**](https://guard.boreale.dev/docs/troubleshooting/?utm_source=github&utm_medium=readme#locked-out)

</div>

## Fifteen more minutes?

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/today-light.webp">
  <img src=".github/readme/today-dark.webp" alt="Today: 40 minutes left out of 2 hours, extra time in one press, Stop for today, and the bedtime at 21:00" width="100%">
</picture>

*Today* says how much time is left and when it ends. Add 15 minutes, half an hour or an hour in one press, or stop play for today. When the time is up, the console itself says so, then suspends the game or only warns: you choose.

## A limit for each day

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/rules-light.webp">
  <img src=".github/readme/rules-dark.webp" alt="Rules: 2 hours on weekdays, 3 hours at the weekend, and the bedtime" width="100%">
</picture>

Two hours on school days, three at the weekend, a bedtime for the evening, and a budget for the whole week if you want one. The limit is the console's own: it counts even while PlayGuard is closed.

## Know what they play

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/week-light.webp">
  <img src=".github/readme/week-dark.webp" alt="The week: 9 hours 50 in seven days, a bar for each day, the games and the accounts" width="100%">
</picture>

Play time by day, by game and by account, on the console and nowhere else.

## Let them see for themselves

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/child-light.webp">
  <img src=".github/readme/child-dark.webp" alt="Child view: You have left 40 minutes, play ends around 16:40, bedtime at 21:00" width="100%">
</picture>

*Child view* shows only the time left and when play ends, large enough to read from across the room. Your PIN brings your screens back.

<sub>The pictures show the look of the next version, already in the browser version. The current release does all this in its own look.</sub>

## And also

- **Right for their age.** The console's age rating and restrictions, with a PIN to go past them.
- **Homebrew behind the PIN.** PlayGuard and other homebrew on the HOME menu, each one protected if you choose.
- **Every change can be undone.** A history of what was changed, and backups.
- **Games that will start.** The installed games checked, and repaired when they can be.
- **Say yes without getting up.** With [Home Assistant](docs/home-assistant.md) (optional, off by default, in early preview), give extra time or change the limits from your phone, over your own network.
- **In the console's 15 languages**, light or dark, with [theme files of your own](docs/themes.md).

Everything it does: [features](https://guard.boreale.dev/docs/features/?utm_source=github&utm_medium=readme).

## Try it first

The real app, against a simulated console, in your browser:

[Unlocked for now](https://guard.boreale.dev/simulator/?unlocked=1&utm_source=github&utm_medium=readme) · [Time's up](https://guard.boreale.dev/simulator/?restricted=1&utm_source=github&utm_medium=readme) · [First start, no PIN](https://guard.boreale.dev/simulator/?not_set_up=1&utm_source=github&utm_medium=readme) · [On the TV, larger text](https://guard.boreale.dev/simulator/?docked=1&utm_source=github&utm_medium=readme)

## Install

> [!WARNING]
> **You need a console running Atmosphère** (custom firmware). PlayGuard uses the restricted `pctl` service, some of it through `*ForDebug` commands: **use it at your own risk**. No Switch 2.

1. On the console, search for *PlayGuard* in the **Homebrew App Store** or in **sphaira**'s App Store, and install it.
   By hand instead: extract `playguard.zip` from the [**latest release**](https://github.com/boreale-labs/PlayGuard/releases/latest) to the **root of the SD card**.
2. Hold **R** while starting a game with a **parent's user**, open PlayGuard from the homebrew menu and follow *First steps*: a PIN, a limit, the clock.

> [!TIP]
> Still linked to Nintendo's [Parental Controls](https://apps.apple.com/app/id1190074407) phone app? Use *Security › Unlink the companion app*, or its next sync overwrites what you set.

**Firmware:** ![newest firmware the latest release supports](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fgithub.com%2Fboreale-labs%2FPlayGuard%2Freleases%2Flatest%2Fdownload%2Fcompat.json&query=%24.fw_tested_max&label=latest%20release%3A%20up%20to%20firmware&color=blue)

- From 21.0.0 up to that one, every feature. On an older one, everything but the play timer.
- On a newer one, PlayGuard opens read-only until a release supports it. [Check your console's firmware](https://guard.boreale.dev/docs/compatibility/?utm_source=github&utm_medium=readme).
- With a replacement HOME menu, [SwitchU](https://github.com/PoloNX/SwitchU) honours the limits from its version 1.4.2 ([details](https://guard.boreale.dev/docs/compatibility/?utm_source=github&utm_medium=readme#replacement-home-menus)).

## Good to know

- **Can my child get around it?** Not without the PIN, but changing the console's clock starts the day's count again, and a second system (emuMMC) has settings of its own. A teenager with a computer and the SD card will manage it. [If a child played past the limit](https://guard.boreale.dev/docs/troubleshooting/?utm_source=github&utm_medium=readme#the-child-played-past-the-limit).
- **One limit per child?** No: the console has a single play timer, the same for every user.
- **Does anything run in the background?** Not PlayGuard: it sets the console's own controls and can be closed. Two [modules](sysmodule/README.md) are optional.
- **Forgot the PIN?** [Here is the way back in](https://guard.boreale.dev/docs/troubleshooting/?utm_source=github&utm_medium=readme#locked-out).

## Documentation

**[guard.boreale.dev](https://guard.boreale.dev/?utm_source=github&utm_medium=readme)**, in the console's 15 languages:

- [Getting started](https://guard.boreale.dev/docs/getting-started/?utm_source=github&utm_medium=readme)
- [Install, update, remove](https://guard.boreale.dev/docs/install/?utm_source=github&utm_medium=readme)
- [Troubleshooting](https://guard.boreale.dev/docs/troubleshooting/?utm_source=github&utm_medium=readme) · [Locked out?](https://guard.boreale.dev/docs/troubleshooting/?utm_source=github&utm_medium=readme#locked-out)

The Markdown sources live in [`docs/`](docs/), with the reference pages: [`config.json`](docs/config.md) · [themes](docs/themes.md) · [how parental controls work](docs/parental-controls.md) · [companion app](docs/companion-app.md) · [optional sysmodules](sysmodule/README.md).

## Contributing

[![build](https://github.com/boreale-labs/PlayGuard/actions/workflows/build.yml/badge.svg)](https://github.com/boreale-labs/PlayGuard/actions/workflows/build.yml)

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

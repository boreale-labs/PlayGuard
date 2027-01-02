# Install

How to install, update and remove PlayGuard, and what it writes on the SD card. Once installed: [getting started](getting-started.md). Back to the [README](../README.md).

## Where to get it

Pick one:

- **Homebrew App Store** / **sphaira's App Store** (same catalogue) — Search for *PlayGuard* and install it. New releases are picked up automatically, after a review: often a few days after GitHub. PlayGuard knows it was installed from there and recommends updating through the store.
- **Manual** — Download `playguard.zip` from the [latest release](https://github.com/boreale-labs/PlayGuard/releases/latest) and extract it to the **root** of the SD card. The app lands in `sd:/switch/boreale/playguard.nro`, its files in `sd:/config/boreale/playguard/`.
- **Switch 2** (experimental, kaiHEN) — Download `playguard-switch2.zip` instead and extract it to the root of the SD card. It is not in the Homebrew App Store. [What works there](compatibility.md#nintendo-switch-2).
- **sphaira › GitHub** — The release zip already contains the entry (`/config/sphaira/github/playguard.json`): after a first install, update from *GitHub* in sphaira. Installed another way (the Homebrew App Store leaves the entry out), PlayGuard writes it at start-up when sphaira is on the SD card, so sphaira offers each release as soon as it is on GitHub; *Help and about › Entry in sphaira's GitHub menu* (on by default) turns that off and removes it.

The optional **recovery sysmodule** is installed from PlayGuard (*Connections › Components*), or by hand from its own download (`playguard-rescue.zip`): extract it to the root of the SD card too, then restart the console. It lands in `atmosphere/contents/4200000000505247/` and only acts when a `RESCUE` file asks it to — see [Locked out?](troubleshooting.md#locked-out).

Then open PlayGuard **over a game**, with a parent's user ([why](compatibility.md#launchers)).

## Updating

- **In PlayGuard:** *Help and about › Updates › Update with* picks how — in PlayGuard itself (it downloads the release, checks it, replaces itself and restarts), sphaira, the Homebrew App Store or by hand. With *Check for updates every day* on, PlayGuard opens on the new release when there is one.
- **The recovery sysmodule** has a version of its own, which changes only when the module does: most updates of PlayGuard leave it alone. When *Connections › Components* offers *Update* (by hand: when the `version.txt` in the release's `playguard-rescue.zip` says a higher number than the one on the card), put it in place and restart the console.
- **The remote link's agent**, when installed, is offered at the next start when PlayGuard carries a newer one ([Home Assistant](home-assistant.md#keep-the-link-up-when-playguard-is-closed)).
- Settings, history, profiles and backups stay: they are in `sd:/config/boreale/playguard/`, not next to the app.

## Removing it

Delete `sd:/switch/boreale/playguard.nro` (the app) and, to remove its files too, `sd:/config/boreale/playguard/`; with the optional sysmodules, also `sd:/atmosphere/contents/4200000000505247/` (recovery) and `sd:/atmosphere/contents/4200000000504741/` (the agent), or remove them first in *Connections › Components*. The limits, the PIN and the restrictions are the console's own: they **stay on the console**. To remove them as well, use *Protection › Advanced › Delete parental controls from this console* first.

## Files on the SD card

All in `sd:/config/boreale/playguard/` (the app itself stays in `sd:/switch/boreale/playguard.nro`: removing or reinstalling it keeps them). Versions that kept them next to the app had them moved there at their first start.

Up to 1.4.0 the app was `sd:/switch/playguard/playguard.nro` and its files were in `sd:/config/playguard/`. The first start of a later version moves both; nothing is lost. Then make PlayGuard's own shortcut and the protected ones again (*Console › Forwarders*) and, if you use the recovery sysmodule, print its page again. Going back to 1.4.0 would start it empty.

- **`config.json`** — Preferences (language, theme, NTP server, *Protect PlayGuard with the PIN* …); every key in [config.md](config.md). One that cannot be read is kept as `config.json.bad` (the previous one as `.bad.1`) and the settings start again from their defaults; PlayGuard says so once at start-up
- **`profiles/`** — Saved play-time limit profiles
- **`full_backups/`** — The full backups (*Backups › Full backup*), one `.zip` each, and the three latest states kept before a restore (`before_restore_…`)
- **`backups.json`**, **`seen_messages.json`**, **`server_in_use.json`**, **`accesses.json`** — Only once a Lantern server was connected (*Connections › Lantern servers*): when the last encrypted backup left, only once you agreed to tell them to the server the messages you saw while it did not answer, which server PlayGuard talks to, and which access it last saw. What you agreed to share is in **`sharing.json`**, and the random number that names this console on that server in `sd:/config/boreale/console_ids.json`. The key of the backups is in `sd:/config/boreale/backup_key.json`, sealed for this console and shared with the other Boréale homebrews. None of them is ever in a report or a backup
- **`exports/`** — Activity exports
- **`nand/<system>/`** — What belongs to one system, each with its own parental controls: `sysmmc/` for the sysMMC, `emummc/` for the emuMMC. Inside: `history.json` the change history (newest 500, a change the console refused included; one that cannot be read is kept as `history.json.bad`, the previous one as `.bad.1`, rather than overwritten, and PlayGuard says so once; a file a newer PlayGuard wrote, after a rollback, is left as it is and PlayGuard says so in the notifications); `state.json` what *Block all games*, the extra time, a pending relock and the firmware choice need remembered ([config.md](config.md#state-kept-between-launches)); `forwarders.json` the forwarders PlayGuard made (one that cannot be read is kept as `forwarders.json.bad` and never written over; a file that is there but unreadable, `link.conf`, `sync.conf`, `agent.conf` or the homebrew menu's config included, is left as it is and the change is refused, not replaced by defaults); `watch.json` what PlayGuard last saw of the console, to tell what changed outside it ([config.md](config.md#watchjson); deleting it is harmless); `backups/` the settings backups (never contain the PIN); `cache/` the last play activity read (every account, and each account viewed), shown at once on the next start while the log is read again. The files of a version before these folders go to the first system PlayGuard starts on
- **`cache/`** — The game icons (`icons/`, 16 MB at most, emptied when the console language changes), shared by every system, so names and icons are not read from each game again at every start; the release notes of Atmosphère, hekate, sys-patch and the firmware (`sys_notes.json`, for *Console*) and PlayGuard's own (for *Help and about*); in developer mode, the list of *Install another build* (`dev_builds.json`)
- **`sd:/config/boreale/servers.json`**, **`lantern.json`**, **`lantern-leaving.json`**, **`companions.json`** — The Lantern servers, one list for every Boréale app of the console: their addresses and names, the console's access to each (sealed for this console), the access still to be given back, and what servers name. A server added or removed in one app is so in all. Versions that kept them in `sd:/config/boreale/playguard/` had them moved at their first start
- **`sd:/config/boreale/github.json`** — The GitHub sign-in of *Send a report…* and, in developer mode, of *Install another build*, sealed for this console (a copy of the SD card opens nothing on another one); deleted by signing out (*Help and about › Help & diagnostics › GitHub account*, shown once signed in); one sign-in for every Boréale app of the console, and signing out in one signs out of them all
- **`gate.nro`**, **`gate-<hash>.nro`**, **`gate_*.txt`** — The protected forwarders' gate (*Protection › Protected homebrew*): its program, its free hours, closed hours and pause after refusals, its tries until PlayGuard reads them, and how long its opening screen lasts (`gate_wait.txt`, read at each start)
- **`previous_build.json`**, **`boot_check.json`** — After a build is installed in place: the name of the build replaced (kept next to the `.nro` as `playguard.nro.previous`), and the check of the next start (deleted once its first screen is up)
- **`rescue_report.txt`** — Left by the recovery sysmodule after it acted, until PlayGuard shows it at start-up (one it cannot read is removed, and PlayGuard says so)
- **`rescue_nonce`** — A random challenge the recovery sysmodule answers in its report, so PlayGuard can tell a report it wrote from one written by hand ([sysmodule/rescue/README.md](../sysmodule/rescue/README.md)); a new one at every start
- **`sync.conf`** — Only once *Home Assistant* was set up: the link's own settings (the broker's, password included, are in `sd:/config/boreale/link.conf`, shared with the other Boréale homebrews); neither is ever in a report or an upload
- **`sync/`** — Only with *Home Assistant*: the saved profiles, for the optional agent (`profiles.txt`); what it reads and writes for one system is in that system's `nand/<system>/sync/` (records, game names, what it changed, its events). A sysMMC and an emuMMC share `sync.conf` but are two devices in Home Assistant
- **`logs/`** — `reports/` the saved diagnostic reports (never contain the PIN or the serial number); `crashes/` one file per crash (what made PlayGuard stop); `uploads/` one Internet shortcut (`.url`) per report sent online; `play_timer/` the developer tools' play-timer files. How many reports, crash files and links are kept: *Help and about › Logs and reports* (by number, age or size; the newest always stays)

More in [packaging/README.md](../packaging/README.md).

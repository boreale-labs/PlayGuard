#!/usr/bin/env python3
"""Headless UI smoke test of the desktop build (simulated backend).

Starts build-desktop/playguard on an X display (Xvfb), opens every tab, the
per-day editor (a day's picker and the stepper of an
exact duration), the time-up choice, a bedtime alarm change, the settings
backup and the change history (filtered, then not), and fails if the app
dies on the way (Aurore throws on unknown XML attributes, missing views,
…). Screenshots of each screen are written to the output folder.

The "games" scenario is the rest of that tour, in a run of its own so CI can
run both halves side by side: a report sent online (GitHub sign-in first),
Console › Check the installed games (a check game by game, then every fix,
check and removal), then Activity › All games (covers, then the list), a
game's screen from it and the PDF export, which must be there.

The "gate" scenario starts on a firmware newer than the checked one, with a
simulated release that supports it: the firmware screen, read-only mode,
seven presses of Y on Help and about › Version for the developer mode, its report, a play-timer
block reference, deleting the log files and clearing the cache (what goes and
what stays checked on disk), the firmware screen again and the hand-over of
the update to sphaira (simulated hbloader).

The "devbuild" scenario turns the developer mode on, signs in to a simulated
GitHub (PLAYGUARD_SIM_GITHUB_LOGIN) from the build list, then installs a pull
request's build out of its artifact zip (PLAYGUARD_SIM_DEV_BUILDS): the file
must replace the simulated playguard.nro and be handed to hbloader. On the
way, the list must be kept (opened again at once) and X fetch it again.

The "packkeep" scenario starts with a pack installer's folder on the SD card
(/config/aio-switch-updater), a preserve.txt the user wrote and the agent
installed: PlayGuard's lines must come after the user's at start-up, noted
as its own in config/boreale/pack-keep.json; Help and about › Updates › Stay
in place when a pack is installed, off, must take them out and leave the
user's line as it was; on again must put them back.

The "update" scenario starts with Check for updates every day on and a
simulated release 1.1.0 (PLAYGUARD_SIM_LATEST, its notes and playguard.nro
in PLAYGUARD_SIM_DEV_BUILDS): its screen must come up at start-up; Later ›
1 week must postpone it; Help and about › Updates must show it again;
Update must ask how to update (none chosen yet), then, in PlayGuard, put
the release in place of the simulated playguard.nro and hand it to hbloader.

The "errors" scenario starts with today's limit reached, the temporary unlock
failing and "Synchronise clock via Internet" off (PLAYGUARD_SIM_FAIL & co.):
a limit change must end in the "could not unlock" dialog, with the app alive,
and the network clock screen must say why the network clock cannot be set. With no time
server answering (PLAYGUARD_SIM_NTP) and a network clock 1411 s ahead, the
tab must then offer the console clock instead, and set it once confirmed.

The "outside" scenario starts with a watch.json from an earlier run that the
console no longer matches (more time played, another clock offset, other
limits, one of the two accounts unknown) and a time left that does not go
down (PLAYGUARD_SIM_NOT_COUNTING): Today must say what changed
outside PlayGuard, record it in the change history, then, after 30 s on
screen (PLAYGUARD_SIM_STALL_S), that the console is not counting; the
notice must go when dismissed, and the Activity tab flag the new account.

The "alarm" scenario starts with "When the time is up" on a warning only and
today's limit passed (PLAYGUARD_SIM_ALARM_ONLY, PLAYGUARD_SIM_RESTRICTED):
Today and the Play timer tab must show the time over the limit, and the
child screen that the time is up. The "Time's up" alarm is off too
(PLAYGUARD_SIM_ALARM_OFF): it must be turned back on at start-up, said and
recorded, and Play timer › Advanced must not offer to turn it off. A read of the
play data ends as each tab opens, Today not freed yet (PLAYGUARD_SIM_TAB_RACE):
the header's pill must still be the Play timer's.

The "agentlatest" scenario puts a fresh latest.conf (the agent's checks) on the
SD card and cuts the simulated network: Console must show the newer versions
it names, and PlayGuard must not check for updates itself.

The "sysnotes" scenario checks for updates at start-up against a simulated
GitHub and switchbrew (PLAYGUARD_SIM_SYS_LATEST, PLAYGUARD_SIM_SYS_NOTES),
hekate 6.5.3 on the SD card: Console must say how far behind each
one is and that the newest firmware needs a newer hekate, then show the
release notes of the firmware (the closest newer version, then the
installed one), of Atmosphère, of hekate, of sys-patch and, from About, of PlayGuard
itself, and keep them in the cache.

The "cadran" scenario tours the boards on top of the tabs: every tab, then
the child screen and back with the PIN, a day of the week edited with the
stick and saved, a restriction level's confirmation and the one a preset's
setting changed asks (the level becoming Custom), the text size, the
network clock's screen, a game's screen from its card and the notification
bell's list. The "cadranstates" one shows Cadran's Today and
Play timer in the states "alarm" and "outside" set up, together: the time
over the limit (a warning only) and the changes made outside PlayGuard. The
"horizonunlocked" one shows the Horizon look's three places while parental
controls are temporarily unlocked. The
"cadranunlocked" one shows them while parental controls are temporarily
unlocked: "Turn back on" first on Today, the icon beside the bell saying so,
then extra time given and parental controls turned back on. The
"hiddentabs" one starts on the settings of before the seven sections, with
Activity, History and Boréale hidden (Start on: History, so Today opens):
Connections and Backups are hidden for them, the arrows skip them, then
Preferences › Sidebar. The
"help" one opens the help of a setting on Play timer: the "?" after its
name, the popup from ZL and from a touch on the mark (the line not pressed),
closed by OK, B and ZL; then Protection › Block all games: cancelled, confirmed,
and the Play timer's days leading back to it. The
"mosaic" one wears the Mosaic appearance: the main screen in tiles, the keys
and a touch opening tabs on screens of their own and B coming back to the
tile left, no Sidebar in Preferences (the tiles have none), then Boréale chosen
again: the sidebar, on the line it was chosen from. The
"horizon" one wears the Horizon appearance: Today on the shore, an amount of
extra time previewed on its line, the places beside it with L and R, B coming
back to Today, the seven sections in the sheet of +, B coming back to the line
left, then Boréale chosen again: the sidebar. The
"firstlook" one is a new install, nothing chosen and no PIN: the look asked
first, then the first steps, then the three looks changed for one another in
Preferences, each with its palette. The "upgrade140" one starts on the
config.json PlayGuard 1.4.0 wrote (tests/config/): what's new, the look
offered, Horizon taken, where the settings went; then the same file again, the look kept, and not
asked at the start after. The
"cadranlarge" one shows Today, the Play timer, Activity, Console,
Preferences, About, Help and the child screen with Preferences › Text size ›
Larger (as on a TV): Today on one screen, the lists' tiles and cards laid out
again, the child screen keeping its own sizes.

The "bedtime" scenario starts at 20:00 with 90 minutes left
(PLAYGUARD_SIM_NOW, PLAYGUARD_SIM_LEFT_MIN): the bedtime, at 21:00, comes
before the time is up, so the child screen's ring counts down the hour to
the bedtime ("until bedtime"), not the time left.

The "forwarders" scenario opens Protection › Protected homebrew: the forwarder another
app made (its details), PlayGuard itself put on the HOME menu in one press,
a homebrew of the simulated /switch folder picked from the list and protected
with the PIN, then both deleted; forwarders.json and the change history must
follow each step.

The "hbmenu" scenario locks the homebrew menu (with signature patches on the
simulated SD card), the rescue sysmodule's report of a lift at boot taken at
start-up: refused first (no way back yet), then PlayGuard's own
forwarder and sphaira's, protected with the PIN, made; refused again until
sphaira is seen working through its gate (its log); locked with A held on
the checklist, the rescue sheet after it; deleting sphaira refused while
locked; then unlocked: override_config.ini, the state file and the change
history must follow; the check then says first that it is not locked, and
which PlayGuard the outdated rescue module came with.

The "homebrew" scenario starts with Protection › Protected homebrew in use
(PLAYGUARD_SIM_FORWARDERS) and sphaira paused by its gate: the pause lifted,
hours sphaira never opens, the pause's rule, Star Atlas's icon from the
album, from PlayGuard's library and from a picture of the SD card's icons folder, the rescue sheet's page to print; the gate's files, forwarders.json
and the change history must follow.

The "homebrew_owner" scenario opens Activity › Who plays the homebrews: the
two forwarders of sphaira as one line, given to Alice; homebrew_owners.json
must hold both, and Alice's figures then count them.

The "game_names" scenario renames the game played most, then sphaira (two
forwarders shown as one line) from their screens in Activity: game_names.json
must hold the names and the originals, no other file has them, the lists show
them, and the game goes back to its own name in one press.

The "atlas_covers" scenario gives Star Atlas's forwarder a game's cover from
Atlas (PLAYGUARD_SIM_ATLAS, a copy of web/samples/atlas with one cover
damaged): nothing is read before the parent has read what is sent and agreed,
the covers then come beside the other icons, the one chosen is kept with the
SD card's pictures and still used once the cache is gone, and Activity's games
keep their icons.
The "game_covers" scenario gives the game played most a picture of the SD
card's icons folder (one too large refused first), then sphaira another:
game_covers.json and the copies must follow, and the game goes back to its own
icon in one press. Two games had a picture before the start, their files
deleted since: one is shown by its copy, the other's copy is damaged and its
icon stands in.

The "full_backup" scenario saves everything in one file from History, checks
what the file holds (and that no PIN, server or token is in it), has a damaged
file refused, then restores the file of another console.

The "server_backup" scenario connects PlayGuard to a made-up Lantern server
(PLAYGUARD_SIM_LANTERN) found on the network: a first sign-in without the
right to app backups, a second with it, the agreement, the recovery phrase
written down and checked, a backup sent (encrypted: what the server got names
nothing), opened and restored, then the backups stopped and the server
disconnected.

The "server_messages" scenario reads the messages of that server: a first
sign-in without the right to them, a second with it (the server lists one
access, with PlayGuard's name and version), the conversation, a question
answered, the settings and the agreement to say what was seen; then, from one
start to the next, a banner, a message on the whole screen, a banner over the
tiles, and nothing of them over the lock screen nor the child's.

The "server_maintenance" scenario signs in to that server, then puts it in
maintenance: planned, its lines stay and the server's screen says when; under
way, nothing is told as a failure, not at a start either; then over, said by
itself.

The "game_sessions" scenario opens the sessions of the game played most from
its screen in Activity (PLAYGUARD_SIM_JOURNAL=2: a long play log): every
account's down to the last lines, then those of a homebrew played with no
account, then Alice's alone, which name nobody.

The "loading" scenario stops the start-up on the loading screen
(PLAYGUARD_SIM_HOLD_LOADING), at its last step, for its screenshot. Every
other scenario waits for the first screen after it, at least 2 s later (the
intro), but "lock" and "startchild", which turn the intro off in config.json.

The "startgate" scenario starts with forwarders made and a gate slow to work
out (PLAYGUARD_SIM_GATE_MS): the freeze watch must have nothing to tell. The
gate's log of the day's refusals is taken on the way: told in the bell, counted
in the week's tries, gone from the SD card.

The "sync" scenario starts a local Mosquitto (needs mosquitto and
mosquitto-clients) and sets the remote link up in an earlier version's
sync.conf (schema 1) and the broker's settings in config/boreale/link.conf:
PlayGuard must come online on Boréale's tree, publish
the capabilities, clear what the earlier version left retained under
playguard/<id> and its discovery, go by the id the console makes from its NAND
(PLAYGUARD_SIM_AUTHOR) for its documents and icons, say link.conf's as the
former one without rewriting it and clear what it left under that one
(sync-311: the NAND not read, the stored id stays), save sync.conf as schema 3, publish the
Home Assistant discovery, the state, today's
activity and the names, carry out a limit order (event, retained order
cleared, new state, change history), refuse one out of range, publish the
discovery again when Home Assistant says it restarted, publish the system
document (the simulated console; the serial number only in sync-311, which
sets publish_serial and leaves the network unpublished; sync turns it off,
it is on by default) and the games
document, describe the device as Nintendo's OLED model, show the link online
in Connections › Home Assistant with the Home Assistant integration's QR
codes, keep the integration's version once it says it (integration.json),
grey the discovery it decides on (Advanced) and say where to change it,
find its newer release (PLAYGUARD_SIM_HA_LATEST, its changelog) and show
what changed, stop publishing the games once turned off (their document
cleared, their entities removed), and leave "offline" behind at exit. It
connects in MQTT 5.0 ("auto"); "sync-311" runs the same with
mqtt_version=3.1.1 (Mosquitto's log says which version the client spoke).
The broker runs from a copy of its binary (Ubuntu's AppArmor profile for
/usr/sbin/mosquitto only lets it read /etc/mosquitto) and must listen
within 10 s.

The "agent" scenario runs with a simulated agent sysmodule
(PLAYGUARD_SIM_AGENT=running, no broker): PlayGuard must hand the link to it
(no session of its own), import the change the agent logged while PlayGuard
was closed into the history with the agent's time, push the state, today's
activity and the names, carry out the order the agent hands it
(PLAYGUARD_SIM_AGENT_ORDER) and answer it, show "through the agent" in
Connections › Home Assistant, and close its session at exit.

The "linked" scenario runs with the simulated agent and two other consoles
on its broker (PLAYGUARD_SIM_GROUP): from Connections › Linked consoles, the
request of the Switch 2 is accepted (group.json joins its group, rules.json
goes on with the console's week), the accounts of the same name matched
by name and by hand (people.json), the offline buffer changed, a link asked of
the other Switch, Play timer shows the shared limit, an order for the group
is accepted and another declined (the link asks first), and the Switch 2 is
unlinked, then a link asked of a console that refuses it, each change in the history.

The "agent-update" and "agent-rollback" scenarios start with an old agent
on the simulated SD card (it speaks another protocol) and a new one carried
by PlayGuard: from Connections › Components, accepted, the
new agent must be in place and answering ("agent-update"), or, when the new
one never answers, the old one back after 10 s and running again
("agent-rollback"), each in the history.

The "switch2" scenario runs as on a Switch 2 under kaiHEN
(PLAYGUARD_SIM_KAIHEN=1, firmware 23.0.1): written as a Switch 1, no
Components line, nothing to set the clock, unlink the phone app or change a
game (their screens are photographed); the PIN is set on the console's screen and everything
deleted, each read back.

The "switch2hen" scenario is the same console under a kaiHEN older than 1.0.0
(PLAYGUARD_SIM_KAIHEN=old): Connections and the agent's screen say that 1.0.0
is needed, and the agent already on the card offers no start; newer than the
copy PlayGuard carries, it offers no update either. Run by hand with
PLAYGUARD_SIM_KAIHEN=restart, the same screens ask for a restart.

The "timerequest" scenario is the child's request for more time against the
simulated agent; "timerequest-link" the same with PlayGuard's own link and a
real local mosquitto (no agent).

The "cleartext" scenario is a link held by the agent to a broker on the Internet
without TLS, orders set to be carried out at once: the lines say it is not
encrypted, linked consoles why they stopped, and an order is asked all the same.

The "switch2agent" scenario is that console under kaiHEN 1.0.0 with no plugin
yet: the agent's screen installs the carried one (which kaiHEN starts, with no
flags/manual.flag), starts it, stops it and removes it.

The "switch2probe" scenario is that console in developer mode: Connections has a
Components line, and its screen lists the probe's Switch 2 build alone.

The "modules" scenario carries a made-up recovery module
(PLAYGUARD_SIM_BUNDLED): from Connections › Components, it must be installed on
the simulated SD card (exefs.nsp, boot2.flag, toolbox.json, version.txt),
wait for a restart of the console, then be removed, each change in the
history; then the agent's screen, whose latest release asks for a newer
PlayGuard (PLAYGUARD_SIM_AGENT_RELEASE): the one before it is offered.

Usage: tools/desktop_smoke.py <out-dir> [games|atlas_covers|gate|errors|rescue|forged|lock|devbuild|update|library|rollback|outside|loading|startgate|alarm|sysnotes|agentlatest|latestkept|week_budget|cadran|cadranstates|cadranunlocked|horizonunlocked|cadranlarge|hiddentabs|switch2|switch2hen|switch2agent|switch2probe|mosaic|horizon|firstlook|upgrade140|bedtime|quit_check|forwarders|hbmenu|homebrew|homebrew_owner|game_names|game_sessions|full_backup|linked_apps|cleartext|timerequest|timerequest-link|server_backup|server_messages|server_sharing|server_terms|server_services|server_maintenance|game_covers|
       sync|sync-311|agent|agent-update|agent-rollback|modules|linked]   (needs DISPLAY, xdotool, ImageMagick)
Environment knobs of the simulated backend (PLAYGUARD_SIM_*) are passed through;
the console time is fixed (PLAYGUARD_SIM_NOW, TZ), the focus glow still
(PLAYGUARD_SIM_STILL_FOCUS) and the header's version badge on one development
build (PLAYGUARD_SIM_VERSION) unless set.
"""
import atexit
import base64
import ctypes
import ctypes.util
import glob
import hashlib
import hmac
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import time
import zipfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "library", "boreale-kit", "tools"))
import linked_apps_fixture  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APP = os.path.join(ROOT, "build-desktop", "playguard")
OUT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else "smoke")
SCENARIO = sys.argv[2] if len(sys.argv) > 2 else ""
GATE = SCENARIO == "gate"
ERRORS = SCENARIO == "errors"
RESCUE = SCENARIO == "rescue"
FORGED = SCENARIO == "forged"
LOCK = SCENARIO == "lock"
STARTCHILD = SCENARIO in ("startchild", "startchildunlocked")
TIMEREQUEST = SCENARIO in ("timerequest", "timerequest-link")   # the child asks for more time, the parent answers
TIMELINK = SCENARIO == "timerequest-link"   # without the agent: PlayGuard's own link and a real broker
STARTCHILD_UNLOCKED = SCENARIO == "startchildunlocked"   # parental controls unlocked temporarily at start
DEVBUILD = SCENARIO == "devbuild"
UPDATE = SCENARIO == "update"
PACKKEEP = SCENARIO == "packkeep"
LIBRARY = SCENARIO == "library"
OUTSIDE = SCENARIO == "outside"
MOVED = SCENARIO == "moved"
LOADING = SCENARIO == "loading"
STARTGATE = SCENARIO == "startgate"
ALARM = SCENARIO == "alarm"
SYSNOTES = SCENARIO == "sysnotes"
AGENTLATEST = SCENARIO == "agentlatest"
LATESTKEPT = SCENARIO == "latestkept"
ACTIVITY_IMPORT = SCENARIO == "activity_import"
ACTIVITY_HISTORY = SCENARIO == "activity_history"
WEEK_BUDGET = SCENARIO == "week_budget"
ROLLBACK = SCENARIO == "rollback"
GAMES = SCENARIO == "games"
CADRAN = SCENARIO == "cadran"
CADRANSTATES = SCENARIO == "cadranstates"
CADRANUNLOCKED = SCENARIO == "cadranunlocked"
HORIZONUNLOCKED = SCENARIO == "horizonunlocked"   # the shore while parental controls are unlocked temporarily
CADRANLARGE = SCENARIO == "cadranlarge"
HIDDENTABS = SCENARIO == "hiddentabs"
MOSAIC = SCENARIO == "mosaic"
HORIZON = SCENARIO == "horizon"
SWITCH2 = SCENARIO == "switch2"
SWITCH2HEN = SCENARIO == "switch2hen"
SWITCH2AGENT = SCENARIO == "switch2agent"
SWITCH2PROBE = SCENARIO == "switch2probe"
FIRSTLOOK = SCENARIO == "firstlook"
FIRSTREAD = SCENARIO == "firstread"
UPGRADE140 = SCENARIO == "upgrade140"
BEDTIME = SCENARIO == "bedtime"
BREAKS = SCENARIO == "breaks"
QUIT_CHECK = SCENARIO == "quit_check"
HELP = SCENARIO == "help"
FORWARDERS = SCENARIO == "forwarders"
HBMENU = SCENARIO == "hbmenu"
HOMEBREW = SCENARIO == "homebrew"
HOMEBREW_OWNER = SCENARIO == "homebrew_owner"
GAME_NAMES = SCENARIO == "game_names"
GAME_COVERS = SCENARIO == "game_covers"
ATLAS_COVERS = SCENARIO == "atlas_covers"
GAME_SESSIONS = SCENARIO == "game_sessions"
FULL_BACKUP = SCENARIO == "full_backup"
SERVER_BACKUP = SCENARIO == "server_backup"
SERVER_MESSAGES = SCENARIO == "server_messages"
SERVER_SHARING = SCENARIO == "server_sharing"
SERVER_TERMS = SCENARIO == "server_terms"
SERVER_SERVICES = SCENARIO == "server_services"
SERVER_MAINTENANCE = SCENARIO == "server_maintenance"
SYNC = SCENARIO in ("sync", "sync-311")
MQTT311 = SCENARIO == "sync-311"
MODULES = SCENARIO == "modules"
AGENT = SCENARIO == "agent"
LINKED = SCENARIO == "linked"
CLEARTEXT = SCENARIO == "cleartext"
LINKED_APPS = SCENARIO == "linked_apps"
AGENT_UPDATE = SCENARIO in ("agent-update", "agent-rollback")
AGENT_ROLLBACK = SCENARIO == "agent-rollback"
os.makedirs(OUT, exist_ok=True)
run_dir = os.path.join(OUT, "run")
os.makedirs(run_dir, exist_ok=True)
config_file = os.path.join(run_dir, "playguard_data", "config.json")
# What belongs to the simulated system (a sysMMC: util/nand.hpp): its history,
# watch.json, backups and play-data cache.
nand_dir = os.path.join(run_dir, "playguard_data", "nand", "sysmmc")
# What every Boréale app of the console shares (boreale-kit): the GitHub
# sign-in and the developer mode.
github_file = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "github.json")
developer_file = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "developer.json")
own_github_token = os.path.join(run_dir, "playguard_data", "github_token")
if os.path.exists(developer_file):
    os.remove(developer_file)   # off, or as config.json says: handed over at start


def github_sign_out():
    for path in (github_file, own_github_token):
        if os.path.exists(path):
            os.remove(path)


def github_sign_in():
    """The token as an earlier PlayGuard kept it for itself: the first reading moves it to the shared file."""
    github_sign_out()
    os.makedirs(os.path.dirname(own_github_token), exist_ok=True)
    with open(own_github_token, "w") as f:
        f.write("ghu_smoke")


def lantern_file(data_dir, name):
    """servers.json and lantern.json are every Boréale app's (sd:/config/boreale/), the rest PlayGuard's."""
    if name in ("servers.json", "lantern.json", "lantern-leaving.json", "companions.json"):
        return os.path.join(data_dir, "sd", "config", "boreale", name)
    return os.path.join(data_dir, name)


def with_look(config, look="boreale"):
    """`config` with an appearance chosen, when it has none."""
    extra = config.setdefault("look_extra", {"schema": 1, "values": {}})
    extra.setdefault("values", {}).setdefault("kit/appearance", look)
    return config


games_cache = os.path.join(nand_dir, "cache", "games.bin")
if os.path.exists(games_cache):
    os.remove(games_cache)   # Installed games: the first check is this run's
if (GATE or ERRORS or DEVBUILD or UPDATE or SYNC or AGENT or LINKED or AGENT_UPDATE or MODULES or TIMEREQUEST) and os.path.exists(config_file):
    os.remove(config_file)   # no remembered choice, developer mode off
if GATE:
    # The way to update not chosen yet (a new install updates in PlayGuard): Update asks how.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "update_via": ""}, open(config_file, "w"))
if DEVBUILD:
    # The pull requests by number (Y on the builds' screen; the keyboard has no Y).
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "dev_builds_order": "number", "dev_mode": True, "log_level": "verbose"}, open(config_file, "w"))
if not SCENARIO or GAMES:
    # Console › Check the installed games opens on covers by default; this run drives its list.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    list_config = json.load(open(config_file)) if os.path.exists(config_file) else {"schema": 1}
    list_config["check_grid"] = False
    json.dump(list_config, open(config_file, "w"))
block_ref = os.path.join(run_dir, "playguard_data", "logs", "play_timer", "block.json")
if GATE and os.path.exists(block_ref):
    os.remove(block_ref)     # the developer tool must write a new one
# What the developer tools' cleanup must remove, and what it must keep.
logs_dir = os.path.join(run_dir, "playguard_data", "logs")
cache_dir = os.path.join(run_dir, "playguard_data", "cache")
old_logs = [os.path.join(logs_dir, n) for n in ("crashes/crash_20261008_120000.txt", "reports/report_20261008_120000.txt")]
uploads = os.path.join(logs_dir, "uploads", "upload_20261008_120000.url")
stale_cache = os.path.join(cache_dir, "stale.bin")
if GATE:
    for path in old_logs + [uploads, stale_cache]:
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w") as f:
            f.write("smoke test\n")

env = dict(os.environ, LIBGL_ALWAYS_SOFTWARE="1")
# The start-up network clock check asks a real time server, whose time is not the
# simulated date: no network in a smoke run, so the bell is the same on every host.
env.setdefault("PLAYGUARD_SIM_NTP", "offline")
# The components' releases: none published, unless a scenario says otherwise.
if not MODULES:
    env.setdefault("PLAYGUARD_SIM_AGENT_RELEASE", "none")
# ImageMagick 7 keeps the version 6 commands (import, convert, montage) as
# aliases of `magick` that warn on every call; version 6 has no `magick`.
IM = ["magick"] if shutil.which("magick") else []
# One console time and time zone for every run, so the screenshots can be
# compared with the reference ones (library/boreale-kit/tools/visual_check.py): Thursday
# 8 October 2026, 16:00 UTC (20:00 for "bedtime"). Only the footer clock follows the host.
env.setdefault("PLAYGUARD_SIM_NOW", "1791489600" if BEDTIME else "1791475200")
env.setdefault("TZ", "UTC")
# And the focus highlight without its moving glow (ui/cadran_frame.cpp).
env.setdefault("PLAYGUARD_SIM_STILL_FOCUS", "1")
# And no seasonal decor, whatever the date of the run.
env.setdefault("PLAYGUARD_SIM_NO_FESTIVE", "1")
if FIRSTREAD:
    # No read kept from an earlier run, and a console as slow to name its games
    # as on a first read: the screen, then the card once it is left.
    for name in ("activity_all.bin", "games.bin"):
        path = os.path.join(nand_dir, "cache", name)
        if os.path.exists(path):
            os.remove(path)
    env["PLAYGUARD_SIM_READ_MS"] = "3000"
    env["PLAYGUARD_SIM_CHECK_MS"] = "5000"
env["PLAYGUARD_SIM_FOCUS_LOG"] = "1"     # each line focused, by its words (go_to())
# Aurore writes there, on every loop, its number and whether the screen has
# settled (AURORE_SETTLE_FILE, a build with AURORE_DEV_TOOLS): pause() waits
# for that instead of a fixed time.
SETTLE = os.path.join(OUT, "settle.txt")
env["AURORE_SETTLE_FILE"] = SETTLE
# And one made-up development build, not this build's version and commit
# (app.cpp): the header's version badge, and the update offers (1.1.0 below)
# stay the same once this build is 1.1.0 or later.
env.setdefault("PLAYGUARD_SIM_VERSION", "1.5.0:1a2b3c4" if UPGRADE140 else "1.0.0:1a2b3c4")
# The installed games are checked at start-up for the notification bell:
# at once in every scenario but the default one and "games", which watches a
# check go game by game (150 ms each) and waits for the start-up one first.
if SCENARIO and not GAMES:
    env.setdefault("PLAYGUARD_SIM_CHECK_MS", "0")
if GATE:
    env.setdefault("PLAYGUARD_SIM_FW", "24.0.0")
    env.setdefault("PLAYGUARD_SIM_LATEST", "1.1.0:24.0.0")
    # Other players' reports for it (made-up accounts), shown above the choices.
    reports = os.path.join(run_dir, "sim_reports")
    os.makedirs(reports, exist_ok=True)
    with open(os.path.join(reports, "console-reports.json"), "w") as f:
        json.dump({"schema": 1, "open": True,
                   "reports": [{"author": f"player{i}", "console": "switch", "firmware": "24.0.0", "result": result,
                                **({"tried": "changed"} if changed else {})}
                               for i, (result, changed) in enumerate(
                                   [("works", True)] * 3 + [("works", False)] * 2 + [("partly", True)])]}, f)
    env.setdefault("PLAYGUARD_SIM_REPORTS", reports)
    # Started through hbloader, with sphaira on the SD card: the update can be
    # handed over to it.
    env.setdefault("PLAYGUARD_SIM_HBLOADER", "1")
    # A simulated GitHub with nothing in it: without one the program asks the real
    # GitHub at start-up and caches its answer under cache/http/ (~58 KB) when the
    # host reaches it. The cleanup dialog (06e, 06f) counts the cache's files:
    # "4 files (71 KB)" or "3 files (13 KB)" depending on the network.
    env.setdefault("PLAYGUARD_SIM_DEV_BUILDS", os.path.join(run_dir, "sim_github_empty"))
    sphaira = os.path.join(run_dir, "playguard_data", "sd", "switch", "sphaira", "sphaira.nro")
    os.makedirs(os.path.dirname(sphaira), exist_ok=True)
    open(sphaira, "w").write("NRO0")
if DEVBUILD:
    # Help and about › Developer › Install another build, against a simulated GitHub: the
    # releases (one a pre-release), then (once signed in, simulated device flow) two commits
    # of main and an open pull request whose artifact is a local zip holding
    # playguard.nro.
    import hashlib
    import zipfile
    env.setdefault("PLAYGUARD_SIM_HBLOADER", "1")
    env.setdefault("PLAYGUARD_SIM_GITHUB_LOGIN", "ok")
    # Each simulated answer takes a moment, so the list's bar can be seen.
    env.setdefault("PLAYGUARD_SIM_DEV_BUILDS_DELAY", "600")
    sim = os.path.join(run_dir, "sim_github")
    os.makedirs(sim, exist_ok=True)
    github_sign_out()   # starts signed out
    kept_list = os.path.join(run_dir, "playguard_data", "cache", "dev_builds.json")
    if os.path.exists(kept_list):
        os.remove(kept_list)    # and with no list kept from an earlier run
    pr_content = b"\0" * 16 + b"NRO0" + b"pull request build" * 100
    pr_zip = os.path.join(sim, "pr.zip")
    with zipfile.ZipFile(pr_zip, "w", zipfile.ZIP_DEFLATED) as z:
        # Dated, so the zip and its SHA-256 (on the build's page) are the
        # same in every run, as its reference screenshot needs.
        def entry(name):
            info = zipfile.ZipInfo(name, date_time=(2026, 10, 8, 9, 0, 0))
            info.compress_type = zipfile.ZIP_DEFLATED
            return info
        z.writestr(entry("playguard.nro"), pr_content)
        z.writestr(entry("build-info.txt"), "commit: ccccccc\n")
    zip_bytes = open(pr_zip, "rb").read()
    def artifact(branch, sha, date, path, size, digest=None, head_repo=1, run=1):
        # Named as the build workflow names the artifact holding playguard.nro.
        a = {"name": f"playguard-1.0.0-{'main' if branch == 'main' else 'pr38'}-{sha[:7]}-nro",
             "size_in_bytes": size, "expired": False, "created_at": date,
             "expires_at": "2027-01-07T12:00:00Z",
             "archive_download_url": "https://" + path,
             "workflow_run": {"id": run, "repository_id": 1, "head_repository_id": head_repo,
                              "head_branch": branch, "head_sha": sha}}
        if digest:
            a["digest"] = "sha256:" + digest
        return a
    def release(tag, date, prerelease=False):
        return {"tag_name": tag, "prerelease": prerelease, "draft": False,
                "body": f"## [{tag[1:]}](https://github.com/o/r/compare) ({date[:10]})\n\n"
                        "### Features\n\n* **list:** the releases of the repository\n",
                "assets": [{"name": "playguard.nro", "size": 10, "updated_at": date,
                            "browser_download_url": "https:///missing"}]}
    json.dump(release("v1.0.0", "2026-10-01T00:00:00Z"), open(os.path.join(sim, "latest.json"), "w"))
    json.dump([release("v1.1.0-rc.1", "2026-10-05T00:00:00Z", True), release("v1.0.0", "2026-10-01T00:00:00Z")],
              open(os.path.join(sim, "releases.json"), "w"))
    json.dump({"artifacts": [
        artifact("main", "a" * 40, "2026-10-08T12:00:00Z", "/missing", 10, run=1),
        artifact("main", "b" * 40, "2026-10-07T12:00:00Z", "/missing", 10, run=2),
        artifact("feat/report", "c" * 40, "2026-10-08T09:00:00Z", pr_zip, len(zip_bytes),
                 hashlib.sha256(zip_bytes).hexdigest(), run=3),
    ]}, open(os.path.join(sim, "artifacts.json"), "w"))
    json.dump([{"number": 38, "title": "feat: send a report online\u202e\u0000",
                # GitHub's Markdown, and text that must stay text: HTML, a
                # right-to-left override in the title, control characters.
                "body": "Stacked on #37: merge **that one** first.\n\n"
                        "## What this changes, and why\n\n"
                        "- a report can be sent online, as a [gist](https://gist.github.com)\n"
                        "  - from *Tools \u203a Diagnostics*\n"
                        "1. sign in\n2. send\n\n"
                        "> [!WARNING]\n> Not run on a console.\n\n"
                        "```sh\nmake check\n```\n\n"
                        "| Check | Result |\n|---|---|\n| host tests | pass |\n| smoke | pass |\n\n"
                        "## Checklist\n\n- [x] `make test` passes\n- [ ] tried on a console\n\n"
                        "<img src=x onerror=alert(1)> <script>alert(1)</script>\u0007\u202e\n",
                "head": {"ref": "feat/report", "sha": "c" * 40, "repo": {"id": 1}},
                "base": {"ref": "main", "repo": {"id": 1}}}],
              open(os.path.join(sim, "pulls.json"), "w"))
    # How the runs ended: main's newest failed, the pull request's passed.
    json.dump({"workflow_runs": [
        {"id": 1, "head_sha": "a" * 40, "status": "completed", "conclusion": "failure",
         "display_title": "feat(play-timer)!: show the time played over the limit (#140)",
         "head_commit": {"message": "feat(play-timer)!: show the time played over the limit (#140)\n\n"
                                    "* the gauge goes past its end, in red"}},
        {"id": 2, "head_sha": "b" * 40, "status": "completed", "conclusion": "success",
         "display_title": "docs: a 30-second video tour, at the top of the README (#142)"},
        {"id": 3, "head_sha": "c" * 40, "status": "completed", "conclusion": "success"},
    ]}, open(os.path.join(sim, "runs.json"), "w"))
    env.setdefault("PLAYGUARD_SIM_DEV_BUILDS", sim)
    installed_nro = os.path.join(run_dir, "playguard_data", "sd", "switch", "boreale", "playguard.nro")
    os.makedirs(os.path.dirname(installed_nro), exist_ok=True)
    open(installed_nro, "wb").write(b"the build before")
if UPDATE:
    # A newer release than the simulated 1.0.0, found by the daily check at
    # start-up; its file is a local one (PLAYGUARD_SIM_DEV_BUILDS).
    import hashlib
    env.setdefault("PLAYGUARD_SIM_LATEST", "1.1.0:24.0.0")
    env.setdefault("PLAYGUARD_SIM_HBLOADER", "1")
    sim = os.path.join(run_dir, "sim_github")
    os.makedirs(sim, exist_ok=True)
    release_content = b"\0" * 16 + b"NRO0" + b"release 1.1.0" * 100
    release_nro = os.path.join(sim, "playguard.nro")
    open(release_nro, "wb").write(release_content)
    json.dump({"tag_name": "v1.1.0", "prerelease": False, "draft": False,
               "body": "## [1.1.0](https://github.com/o/r/compare/v1.0.0...v1.1.0) (2026-10-07)\n\n"
                       "### Features\n\n* **update:** update in place from the update screen\n"
                       "* **about:** a screen at start-up for a new version\n\n"
                       "### Bug Fixes\n\n* **ui:** a long link no longer crashes the app\n",
               "assets": [{"name": "playguard.nro", "size": len(release_content),
                           "updated_at": "2026-10-07T10:00:00Z", "browser_download_url": "https://" + release_nro,
                           "digest": "sha256:" + hashlib.sha256(release_content).hexdigest()}]},
              open(os.path.join(sim, "latest.json"), "w"))
    env.setdefault("PLAYGUARD_SIM_DEV_BUILDS", sim)
    installed_nro = os.path.join(run_dir, "playguard_data", "sd", "switch", "boreale", "playguard.nro")
    os.makedirs(os.path.dirname(installed_nro), exist_ok=True)
    open(installed_nro, "wb").write(b"the version before")
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "update_daily": True, "update_via": ""}, open(config_file, "w"))
sync_conf = os.path.join(run_dir, "playguard_data", "sync.conf")
if os.path.exists(sync_conf):
    os.remove(sync_conf)   # the link is off but in the "sync" scenario
# The broker's settings every Boréale homebrew shares: the scenarios that
# need the link write them here (sync.conf holds PlayGuard's own keys only).
link_conf = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "link.conf")
if os.path.exists(link_conf):
    os.remove(link_conf)


def write_link_conf(text):
    os.makedirs(os.path.dirname(link_conf), exist_ok=True)
    open(link_conf, "w").write("schema=1\n" + text)


# PlayGuard in the Boréale homebrews' registry, written at each start.
app_conf = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "apps", "playguard.conf")
if os.path.exists(app_conf):
    os.remove(app_conf)
# Its bell as the other Boréale homebrews read it, written when it changes.
bell_file = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "notices", "playguard.json")
if os.path.exists(bell_file):
    os.remove(bell_file)
# Another Boréale homebrew's notices, for the bell's list (cadran): a
# fictional one, its .nro, its registry file and its bell.
other_dir = os.path.join(run_dir, "playguard_data", "sd")
for rel in ("switch/Lantern/Lantern.nro", "config/boreale/apps/lantern.conf", "config/boreale/notices/lantern.json",
            "config/boreale/updates.conf"):
    if os.path.exists(os.path.join(other_dir, rel)):
        os.remove(os.path.join(other_dir, rel))
if CADRAN:
    for rel, text in (
        ("switch/Lantern/Lantern.nro", "NRO0"),
        ("config/boreale/apps/lantern.conf", "schema=1\nname=Lantern\nversion=0.3.0\n"),
        # The update check made for all found a newer Lantern: the bell says so.
        ("config/boreale/updates.conf", "schema=1\nchecked=1\nlatest.lantern=0.4.0\n"),
        ("config/boreale/notices/lantern.json", json.dumps({
            "schema": 1, "module": "lantern", "nro": "switch/Lantern/Lantern.nro", "notices": [
                {"id": "dl", "level": "progress", "title": "Downloading Star Kart Racers", "detail": "2 of 3 files",
                 "lang": "en-US", "progress": 40, "updated": 0, "expires": 0, "route": "downloads"},
                {"id": "fail", "level": "error", "title": "Moonlit Garden could not be installed",
                 "detail": "Not enough space on the SD card.", "lang": "en-US", "updated": 0, "expires": 0,
                 "route": "downloads/queue"}]})),
    ):
        os.makedirs(os.path.dirname(os.path.join(other_dir, rel)), exist_ok=True)
        open(os.path.join(other_dir, rel), "w").write(text)
SYNC_ID = "5a0c3e11"
# A made-up author id (set:sys) from which the console makes SYNC_ID, and the
# made-up id link.conf held before.
SIM_AUTHOR = "1140404040404040b3af720d00000000"
FORMER_ID = "0badc0de"
FORMER_TREE = tuple(f"boreale/{FORMER_ID}/{t}" for t in (
    "system", "capabilities", "notices", "playguard/state", "playguard/week", "playguard/activity/2026-10-05",
    "playguard/limit_mon/set", "icon/0100A1B2C3D4A000", "icon/0100FFFFFFFF0000")) + (f"playguard/{FORMER_ID}/state",)
FORMER_KEPT = (f"boreale/{FORMER_ID}/availability", f"boreale/{FORMER_ID}/pulka/state")


def icons_target(port, console_id):
    """icons.txt's target line for the test broker (sync_icons_target: FNV-1a)."""
    h = 2166136261
    for b in f"127.0.0.1:{port}/boreale/{console_id}".encode():
        h = (h ^ b) * 16777619 & 0xffffffff
    return f"{h:08x}"


mqtt_port = 0
mqtt_broker = None
if SYNC:
    # A broker of its own, on a free port, anonymous (on 127.0.0.1 only).
    import atexit
    import socket
    s = socket.socket()
    s.bind(("127.0.0.1", 0))
    mqtt_port = s.getsockname()[1]
    s.close()
    broker_conf = os.path.join(OUT, "mosquitto.conf")
    broker_log = os.path.join(OUT, "mosquitto.log")
    open(broker_conf, "w").write(f"listener {mqtt_port} 127.0.0.1\nallow_anonymous true\npersistence false\n")
    # A copy of the binary, not /usr/sbin/mosquitto itself: Ubuntu's AppArmor
    # profile for that path only lets it read /etc/mosquitto, so it would
    # stop at once on this config (the runners enforce it, a container not).
    found = shutil.which("mosquitto") or "/usr/sbin/mosquitto"
    broker_bin = os.path.join(OUT, "bin", "mosquitto")
    os.makedirs(os.path.dirname(broker_bin), exist_ok=True)
    shutil.copy2(found, broker_bin)
    mqtt_broker = subprocess.Popen([broker_bin, "-c", broker_conf], stdout=open(broker_log, "w"), stderr=subprocess.STDOUT)
    atexit.register(mqtt_broker.terminate)
    # Listening within 10 s, else why not.
    for _ in range(40):
        if mqtt_broker.poll() is not None:
            break
        try:
            socket.create_connection(("127.0.0.1", mqtt_port), timeout=1).close()
            break
        except OSError:
            time.sleep(0.25)
    else:
        mqtt_broker.terminate()
    if mqtt_broker.poll() is not None:
        tail = open(broker_log, errors="replace").read()[-2000:]
        print(f"SMOKE FAILED: mosquitto ({found}) did not start (exit {mqtt_broker.returncode}):\n{tail}")
        sys.exit(1)
    # What an earlier version (the playguard/<id> tree) left retained.
    OLD_TREE = (f"playguard/{SYNC_ID}/state", f"playguard/{SYNC_ID}/availability", f"playguard/{SYNC_ID}/system",
                f"playguard/{SYNC_ID}/limit_mon/set", f"homeassistant/device/playguard_{SYNC_ID}/config")
    for topic in OLD_TREE:
        subprocess.run(["mosquitto_pub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", topic, "-m", "{}", "-r"],
                       check=True)
    if not MQTT311:
        # A console whose NAND gives its id while link.conf still holds the one
        # drawn at random by 1.4.0, which left its documents, an order and two
        # icons (icons.txt says so) under it. sync-311 is the console whose
        # NAND cannot be read: the stored id stays.
        env["PLAYGUARD_SIM_AUTHOR"] = SIM_AUTHOR
        for topic in FORMER_TREE + FORMER_KEPT:
            subprocess.run(["mosquitto_pub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", topic, "-m",
                            "offline" if topic.endswith("/availability") else "{}", "-r"], check=True)
    # The Home Assistant integration's newer release and its changelog (the
    # daily check runs once the integration says which version it is).
    ha_changelog = os.path.join(OUT, "ha_changelog.md")
    open(ha_changelog, "w").write(
        "# Changelog\n\n"
        "## [0.2.0](https://github.com/boreale-labs/boreale-ha/compare/v0.1.0...v0.2.0) (2026-10-20)\n\n\n"
        "### \U0001F680 Features\n\n"
        "* **coordinator:** tell the console which version runs ([#4](https://github.com/x/y/issues/4))\n\n"
        "### \U0001F41B Bug Fixes\n\n"
        "* **statistics:** a day imported twice is replaced\n\n"
        "## 0.1.0 (2026-10-16)\n\n"
        "### \U0001F680 Features\n\n"
        "* **integration:** the PlayGuard integration\n")
    env.setdefault("PLAYGUARD_SIM_HA_LATEST", "0.2.0")
    env.setdefault("PLAYGUARD_SIM_HA_CHANGELOG", ha_changelog)
    env.setdefault("PLAYGUARD_SIM_LATEST", "offline")   # PlayGuard's own daily check: nothing found
    env.setdefault("PLAYGUARD_SIM_HOMEBREW", "1")        # two homebrews played: none may reach the broker
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "update_daily": True}, open(config_file, "w"))
    integration_json = os.path.join(nand_dir, "sync", "integration.json")
    if os.path.exists(integration_json):
        os.remove(integration_json)
    # sphaira given to Alice before this version: counted in her time today and
    # this week, not in the finished days Home Assistant already has. Another
    # homebrew has an account deleted since: taken back.
    owners_json = os.path.join(nand_dir, "homebrew_owners.json")
    os.makedirs(nand_dir, exist_ok=True)
    with open(owners_json, "w", encoding="utf-8") as f:
        json.dump({"schema": 1, "titles": {"050537E2542E2000": {"account": "%016X%016X" % (1, 1)},
                                           "0505DE1E7EDAC000": {"account": "%016X%016X" % (9, 9)}}}, f)
    icons_txt = os.path.join(nand_dir, "sync", "icons.txt")
    if os.path.exists(icons_txt):
        os.remove(icons_txt)   # a new broker: every icon sent to it
    if not MQTT311:
        os.makedirs(os.path.dirname(icons_txt), exist_ok=True)
        open(icons_txt, "w").write("target=" + icons_target(mqtt_port, FORMER_ID) + "\n"
                                   + "".join(f"{t.rsplit('/', 1)[1]}=2\n" for t in FORMER_TREE if "/icon/" in t))
    os.makedirs(os.path.dirname(sync_conf), exist_ok=True)
    # An earlier version's file (schema 1, the old default prefix): the
    # link moves to Boréale's tree and clears the old one.
    write_link_conf(
        "enabled=1\nhost=127.0.0.1\n"
        f"port={mqtt_port}\nallow_anonymous=1\nconsole_id={SYNC_ID if MQTT311 else FORMER_ID}\nconsole_name=Smoke\n"
        f"mqtt_version={'3.1.1' if MQTT311 else 'auto'}\n")
    open(sync_conf, "w").write(
        "schema=1\n"
        f"publish_serial={1 if MQTT311 else 0}\n"
        f"publish_network={0 if MQTT311 else 1}\n"
        "policy=auto\nremote_timer_writes=1\npoll_s=10\n")
    history = os.path.join(nand_dir, "history.json")
    if os.path.exists(history):
        os.remove(history)   # the remote change must be the only entry
AGENT_DIR = os.path.join(run_dir, "playguard_data", "sd", "atmosphere", "contents", "4200000000504741")


def put_agent():
    """The Boréale agent on the SD card, made up: it holds the weekly limit and gives the pauses."""
    os.makedirs(os.path.join(AGENT_DIR, "flags"), exist_ok=True)
    open(os.path.join(AGENT_DIR, "exefs.nsp"), "wb").write(b"PFS0" + b"made-up agent" * 64)
    open(os.path.join(AGENT_DIR, "version.txt"), "w").write("version=9.9.9\n")


if SYNC:
    put_agent()   # on the card, not running: its checks are on Components, the link is PlayGuard's
# A pack installer on the SD card (AIO-Switch-Updater's folder), with a list of
# what it keeps the user wrote themselves, Windows line ends and all, and the
# agent on the card: PlayGuard adds its own lines at the end.
PRESERVE = os.path.join(run_dir, "playguard_data", "sd", "config", "aio-switch-updater", "preserve.txt")
PRESERVE_THEIRS = "/atmosphere/contents/0100000000001000\r\n"
if PACKKEEP:
    put_agent()
    os.makedirs(os.path.dirname(PRESERVE), exist_ok=True)
    open(PRESERVE, "w", newline="").write(PRESERVE_THEIRS)
if AGENT or AGENT_UPDATE:
    shutil.rmtree(AGENT_DIR, ignore_errors=True)
if TIMEREQUEST:
    # Orders "ask": the parent's answer must apply all the same, without a
    # question. The child screen is the first screen. With the simulated agent,
    # which keeps the request (the requests off at first), or ("timerequest-link")
    # PlayGuard's own link to a local Mosquitto (the requests on).
    os.makedirs(os.path.dirname(sync_conf), exist_ok=True)
    if TIMELINK:
        import atexit
        import socket
        with socket.socket() as s:
            s.bind(("127.0.0.1", 0))
            mqtt_port = s.getsockname()[1]
        broker_bin = os.path.join(OUT, "bin", "mosquitto")   # a copy, as for "sync"
        os.makedirs(os.path.dirname(broker_bin), exist_ok=True)
        shutil.copy2(shutil.which("mosquitto") or "/usr/sbin/mosquitto", broker_bin)
        mqtt_broker = subprocess.Popen([broker_bin, "-p", str(mqtt_port)], stdout=open(os.path.join(OUT, "mosquitto.log"), "w"),
                                       stderr=subprocess.STDOUT)
        atexit.register(mqtt_broker.terminate)
        time.sleep(1)
    else:
        put_agent()
        env.setdefault("PLAYGUARD_SIM_AGENT", "running")
        env.setdefault("PLAYGUARD_SIM_MODULES", "agent:running")
        order_file = os.path.join(run_dir, "agent_order.txt")
        if os.path.exists(order_file):
            os.remove(order_file)
        env["PLAYGUARD_SIM_AGENT_ORDER_FILE"] = order_file
    request_file = os.path.join(nand_dir, "sync", "time_request.txt")
    if os.path.exists(request_file):
        os.remove(request_file)
    write_link_conf(f"enabled=1\nhost=127.0.0.1\nport={mqtt_port if TIMELINK else 1}\nallow_anonymous=1\nconsole_id={SYNC_ID}\nconsole_name=Smoke\n")
    open(sync_conf, "w").write("policy=ask\nremote_timer_writes=1\npoll_s=10\n" + ("time_requests=1\n" if TIMELINK else ""))
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump(with_look({"schema": 1, "start_child": True, "intro": False}), open(config_file, "w"))
if AGENT:
    # The simulated agent holds the link (it says it is online, no broker),
    # and hands PlayGuard one order once it said Hello.
    env.setdefault("PLAYGUARD_SIM_AGENT", "running")
    env.setdefault("PLAYGUARD_SIM_MODULES", "agent:running")
    env.setdefault("PLAYGUARD_SIM_AGENT_ORDER", "limit_uniform=90")
    os.makedirs(os.path.dirname(sync_conf), exist_ok=True)
    write_link_conf(f"enabled=1\nhost=127.0.0.1\nport=1\nallow_anonymous=1\nconsole_id={SYNC_ID}\nconsole_name=Smoke\n")
    open(sync_conf, "w").write("policy=auto\nremote_timer_writes=1\npoll_s=10\n")
    history = os.path.join(nand_dir, "history.json")
    if os.path.exists(history):
        os.remove(history)
    # A weekly limit on, over a week of 1 h a day: the order must change that
    # week too, or the agent would lower the new limit back within a minute.
    agent_rules = os.path.join(nand_dir, "rules.json")
    os.makedirs(nand_dir, exist_ok=True)
    json.dump({"schema": 1, "active": True, "nominal": [60] * 7, "week_budget_min": 5000, "week_first_day": 1},
              open(agent_rules, "w"))
    # What the agent did while PlayGuard was closed: Monday's limit at noon
    # (UTC) on 8 October 2026.
    agent_events = os.path.join(nand_dir, "sync", "agent_events.log")
    os.makedirs(os.path.dirname(agent_events), exist_ok=True)
    open(agent_events, "w").write("1791460800\tlimit_mon\t45\t1\tnone\t1\t7\tremote\t"
                                  "60,60,60,60,60,60,60\t60,45,60,60,60,60,60\t-1\n")
if LINKED:
    # The simulated agent holds the link and stands for the other consoles of
    # the broker (source/sim/sim_group.cpp): a Switch 2 that asks for a link
    # from its group (2 h a day, 40 min played there today), and a Switch that
    # was only seen.
    put_agent()
    env.setdefault("PLAYGUARD_SIM_AGENT", "running")
    env.setdefault("PLAYGUARD_SIM_MODULES", "agent:running")
    env.setdefault("PLAYGUARD_SIM_GROUP", "7b21c9d4|Mia's Switch 2|switch2|asks|40|Alice,Mia;3e9a0f52|Living room Switch|oled|seen;"
                                           "5d4c3b2a|Leo's Switch Lite|lite|refuses")
    # An order for the group, handed over while PlayGuard runs (the agent under "ask").
    order_file = os.path.join(run_dir, "agent_order.txt")
    if os.path.exists(order_file):
        os.remove(order_file)
    env["PLAYGUARD_SIM_AGENT_ORDER_FILE"] = order_file
    os.makedirs(os.path.dirname(sync_conf), exist_ok=True)
    write_link_conf(f"enabled=1\nhost=127.0.0.1\nport=1\nallow_anonymous=1\nconsole_id={SYNC_ID}\nconsole_name=Smoke\n")
    open(sync_conf, "w").write("policy=ask\npoll_s=10\n")
    group_json = os.path.join(nand_dir, "group.json")
    group_rules = os.path.join(nand_dir, "rules.json")
    for f in (os.path.join(nand_dir, "history.json"), group_json, group_rules,
              os.path.join(nand_dir, "sync", "group_view.json"), os.path.join(nand_dir, "sync", "common.json")):
        if os.path.exists(f):
            os.remove(f)
if CLEARTEXT:
    # The agent holds a link to a broker on the Internet without TLS (203.0.113.10, a
    # documentation address), with orders set to be carried out at once.
    put_agent()
    env.setdefault("PLAYGUARD_SIM_AGENT", "running")
    env.setdefault("PLAYGUARD_SIM_MODULES", "agent:running")
    env.setdefault("PLAYGUARD_SIM_GROUP", "3e9a0f52|Living room Switch|oled|seen")
    order_file = os.path.join(run_dir, "agent_order.txt")
    if os.path.exists(order_file):
        os.remove(order_file)
    env["PLAYGUARD_SIM_AGENT_ORDER_FILE"] = order_file
    os.makedirs(os.path.dirname(sync_conf), exist_ok=True)
    write_link_conf(f"enabled=1\nhost=203.0.113.10\nport=1883\nallow_anonymous=1\nconsole_id={SYNC_ID}\nconsole_name=Smoke\n")
    open(sync_conf, "w").write("policy=auto\npoll_s=10\n")
if AGENT_UPDATE:
    import hashlib
    # An old agent runs (another protocol); PlayGuard carries a new one, or one
    # that never answers.
    env.setdefault("PLAYGUARD_SIM_AGENT", "running")
    env.setdefault("PLAYGUARD_SIM_MODULES", "agent:running")
    os.makedirs(os.path.join(AGENT_DIR, "flags"), exist_ok=True)
    OLD_NSP = b"PFS0 old agent build"
    open(os.path.join(AGENT_DIR, "exefs.nsp"), "wb").write(OLD_NSP)
    open(os.path.join(AGENT_DIR, "flags", "boot2.flag"), "w").close()
    open(os.path.join(AGENT_DIR, "version.txt"), "w").write(
        f"version=0.9.0\nsha256={hashlib.sha256(OLD_NSP).hexdigest()}\n")
    NEW_NSP = b"PFS0 broken agent build" if AGENT_ROLLBACK else b"PFS0 new agent build"
    bundle = os.path.join(OUT, "bundle")
    os.makedirs(os.path.join(bundle, "agent"), exist_ok=True)
    open(os.path.join(bundle, "agent", "exefs.nsp"), "wb").write(NEW_NSP)
    open(os.path.join(bundle, "agent", "version.txt"), "w").write(
        f"version=9.9.9\ncommit=smoke00\nsha256={hashlib.sha256(NEW_NSP).hexdigest()}\n"
        "source=boreale-link\nchannel=main\ndate=2026-10-07T09:00:31Z\n")
    env.setdefault("PLAYGUARD_SIM_BUNDLED", bundle)
    os.makedirs(os.path.dirname(sync_conf), exist_ok=True)
    write_link_conf(f"enabled=1\nhost=127.0.0.1\nport=1\nallow_anonymous=1\nconsole_id={SYNC_ID}\nconsole_name=Smoke\n")
    open(sync_conf, "w").write("policy=auto\npoll_s=10\n")
    history = os.path.join(nand_dir, "history.json")
    if os.path.exists(history):
        os.remove(history)
RESCUE_DIR = os.path.join(run_dir, "playguard_data", "sd", "atmosphere", "contents", "4200000000505247")
if MODULES:
    import hashlib
    # What a Switch build carries in its romfs (cmake/bundle_sysmodules.cmake).
    bundle = os.path.join(OUT, "bundle")
    nsp = b"PFS0" + b"made-up recovery module" * 64
    os.makedirs(os.path.join(bundle, "rescue"), exist_ok=True)
    open(os.path.join(bundle, "rescue", "exefs.nsp"), "wb").write(nsp)
    open(os.path.join(bundle, "rescue", "version.txt"), "w").write(
        f"version=9.8.7\ncommit=smoke00\nsha256={hashlib.sha256(nsp).hexdigest()}\nsource=playguard-rescue\nchannel=release\n"
        "protocol=2\ntakes_over=playguard\n")
    env.setdefault("PLAYGUARD_SIM_BUNDLED", bundle)
    # What goes with what: the latest agent speaks another protocol, for a later PlayGuard.
    compat = os.path.join(OUT, "compat.json")
    json.dump({"schema": 1, "agents": [
        {"version": "2.0.0", "protocols": {"relay": 2, "ipc": 4}, "apps": {"playguard": "1.9.0"}},
        {"version": "1.2.0", "protocols": {"relay": 1, "ipc": 4}, "apps": {"playguard": "0.9.0"}},
        {"version": "1.1.0", "protocols": {"relay": 1, "ipc": 4}, "apps": {"playguard": "0.9.0"}}]}, open(compat, "w"))
    env.setdefault("PLAYGUARD_SIM_AGENT_RELEASE", os.path.abspath(compat))
    shutil.rmtree(RESCUE_DIR, ignore_errors=True)
    history = os.path.join(nand_dir, "history.json")
    if os.path.exists(history):
        os.remove(history)
if not GATE and not ERRORS and not DEVBUILD and not UPDATE and not SYNC and not AGENT and not LINKED and not AGENT_UPDATE and not MODULES:
    env.setdefault("PLAYGUARD_SIM_PASTE", "https://gist.github.com/smoke/ab12")   # what GitHub answers
    github_sign_out()   # Send a report online offers to sign in first
if ALARM or CADRANSTATES:
    # "When the time is up" on a warning only, today's limit passed: the
    # console does not restrict, and its time left reads below 0.
    env.setdefault("PLAYGUARD_SIM_ALARM_ONLY", "1")
    env.setdefault("PLAYGUARD_SIM_RESTRICTED", "1")
if ALARM:
    env.setdefault("PLAYGUARD_SIM_TAB_RACE", "1")
    # The "Time's up" alarm off as well, as an earlier version let it be:
    # nothing would say that the time is up.
    env.setdefault("PLAYGUARD_SIM_ALARM_OFF", "1")
    history = os.path.join(nand_dir, "history.json")
    if os.path.exists(history):
        os.remove(history)
    # The advanced actions shown: the alarm's switch would be there.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "advanced": True}, open(config_file, "w"))
if ERRORS:
    env.setdefault("PLAYGUARD_SIM_FAIL", "unlock")
    env.setdefault("PLAYGUARD_SIM_RESTRICTED", "1")
    env.setdefault("PLAYGUARD_SIM_AUTOSYNC_OFF", "1")
    env.setdefault("PLAYGUARD_SIM_NTP", "offline")
    env.setdefault("PLAYGUARD_SIM_NETWORK_OFFSET", "1411")
if RESCUE:
    # The playguard-rescue sysmodule left a report: PlayGuard must show the
    # recovery screen at start-up and open the app when it is dismissed.
    # The console confirms it: the sysmodule is installed, its unlock is
    # still on, and the report carries its proof (core/rescue.h): the
    # challenge PlayGuard left, and an HMAC-SHA256 keyed with the simulated
    # PIN (1234) and console secret (rescue_proof_mac, source/sim/sim_pctl.c).
    # A report the console does not confirm only shows, without the actions.
    import hashlib
    import hmac
    env.setdefault("PLAYGUARD_SIM_UNLOCKED", "1")
    sysmodule = os.path.join(run_dir, "playguard_data", "sd", "atmosphere", "contents", "4200000000505247", "exefs.nsp")
    os.makedirs(os.path.dirname(sysmodule), exist_ok=True)
    open(sysmodule, "w").write("NSP0")
    report = os.path.join(run_dir, "playguard_data", "rescue_report.txt")
    os.makedirs(os.path.dirname(report), exist_ok=True)
    nonce = os.urandom(16).hex()
    open(os.path.join(run_dir, "playguard_data", "rescue_nonce"), "w").write(nonce + "\n")
    body = "mode=unlock\nresult=ok\nrc=0x00000000\nunlocks=1\nrequest=removed\n"
    key = hmac.new(b"PlayGuard sim id", b"playguard-rescue-key/2\n1234", hashlib.sha256).digest()
    mac = hmac.new(key, f"playguard-rescue/2\nnonce={nonce}\n{body}".encode(), hashlib.sha256).hexdigest()
    open(report, "w").write(f"{body}nonce={nonce}\nmac={mac}\n")
    history = os.path.join(nand_dir, "history.json")
    if os.path.exists(history):
        os.remove(history)   # a clean history: the rescue entry must be the only one
if FORGED:
    # A rescue report written by hand while PlayGuard asks for the PIN to
    # open, on a console a parent left temporarily unlocked but without the
    # sysmodule: the console's state agrees with it, but it has no proof
    # (core/rescue.h). The recovery screen shows it with no action, and
    # "Open PlayGuard" goes through the lock screen.
    env.setdefault("PLAYGUARD_SIM_UNLOCKED", "1")
    sysmodule = os.path.join(run_dir, "playguard_data", "sd", "atmosphere", "contents", "4200000000505247")
    if os.path.exists(sysmodule):
        import shutil
        shutil.rmtree(sysmodule)
    report = os.path.join(run_dir, "playguard_data", "rescue_report.txt")
    os.makedirs(os.path.dirname(report), exist_ok=True)
    open(report, "w").write("mode=unlock\nresult=ok\nrc=0x00000000\nunlocks=1\n")
    json.dump({"schema": 1, "pin_lock": "open"}, open(config_file, "w"))
if CADRANUNLOCKED:
    # A parent unlocked parental controls for now (1453 answers false). In
    # the light theme: every other scenario draws the default, dark one.
    env.setdefault("PLAYGUARD_SIM_UNLOCKED", "1")
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open", "theme": "light"}, open(config_file, "w"))
if CADRAN or OUTSIDE:
    # The PIN entered (cadran: on the way back from the child screen;
    # outside: the weak PIN ignored) pauses parental controls (Protection ›
    # Pause parental controls while I'm in PlayGuard, on by default, kept on here): the rest
    # of the file as an earlier run left it.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    cadran_config = json.load(open(config_file)) if os.path.exists(config_file) else {"schema": 1}
    cadran_config["pin_pauses"] = True
    json.dump(cadran_config, open(config_file, "w"))
if CADRANLARGE:
    # The text 25 % bigger, as the console docked draws it by default.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "text_size": "large"}, open(config_file, "w"))
if HIDDENTABS:
    # Three tabs hidden (Activity, History, Boréale) and one of them chosen to start on: Today opens.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "hidden_tabs": ["activity", "history", "boreale"], "start_tab": "history"}, open(config_file, "w"))
if SWITCH2:
    env.setdefault("PLAYGUARD_SIM_KAIHEN", "1")
    env.setdefault("PLAYGUARD_SIM_FW", "23.0.1")   # the firmware tried on a console
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open"}, open(config_file, "w"))
if SWITCH2PROBE:
    env.setdefault("PLAYGUARD_SIM_KAIHEN", "1")
    env.setdefault("PLAYGUARD_SIM_FW", "23.0.1")
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open", "dev_mode": True, "log_level": "debug"}, open(config_file, "w"))
if SWITCH2 or SWITCH2HEN or SWITCH2PROBE:
    # The agent already on the card (made up): its screen offers what goes with it.
    agent_dir = os.path.join(run_dir, "playguard_data", "sd", "kaihen", "plugins", "boreale-link")
    os.makedirs(agent_dir, exist_ok=True)
    with open(os.path.join(agent_dir, "boreale-link.nso"), "wb") as f:
        f.write(b"NSO0 made up")
if SWITCH2HEN:
    env.setdefault("PLAYGUARD_SIM_KAIHEN", "old")
    env.setdefault("PLAYGUARD_SIM_FW", "23.0.1")
    env.setdefault("PLAYGUARD_SIM_HEN", "stopped")
    # The card's plugin is newer (another app put it there) than the copy PlayGuard carries: no "Update".
    with open(os.path.join(agent_dir, "version.txt"), "w") as f:
        f.write("version=99.0.0\ncommit=fedcba9\nsha256=" + hashlib.sha256(b"NSO0 made up").hexdigest()
                + "\nsource=boreale-link\nchannel=main\n")
    carried = os.path.join(run_dir, "bundle", "agent-switch2")
    os.makedirs(carried, exist_ok=True)
    with open(os.path.join(carried, "boreale-link.nso"), "wb") as f:
        f.write(b"NSO0 older")
    with open(os.path.join(carried, "toolbox.json"), "w") as f:
        f.write('{"name": "Boreale Link", "auto_start": false}')
    with open(os.path.join(carried, "version.txt"), "w") as f:
        f.write("version=1.0.0\ncommit=abcdef0\nsha256=" + hashlib.sha256(b"NSO0 older").hexdigest()
                + "\nsource=boreale-link\nchannel=main\n")
    env.setdefault("PLAYGUARD_SIM_BUNDLED", os.path.join(run_dir, "bundle"))
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open"}, open(config_file, "w"))
if SWITCH2AGENT:
    env.setdefault("PLAYGUARD_SIM_KAIHEN", "1")
    env.setdefault("PLAYGUARD_SIM_FW", "23.0.1")
    env.setdefault("PLAYGUARD_SIM_HEN", "stopped")
    plugin = os.path.join(run_dir, "playguard_data", "sd", "kaihen", "plugins", "boreale-link")
    shutil.rmtree(plugin, ignore_errors=True)
    carried = os.path.join(run_dir, "bundle", "agent-switch2")
    os.makedirs(carried, exist_ok=True)
    with open(os.path.join(carried, "boreale-link.nso"), "wb") as f:
        f.write(b"NSO0 carried")
    with open(os.path.join(carried, "toolbox.json"), "w") as f:
        f.write('{"name": "Boreale Link", "auto_start": false}')
    with open(os.path.join(carried, "version.txt"), "w") as f:
        f.write("version=1.0.0\ncommit=abcdef0\nsha256=" + hashlib.sha256(b"NSO0 carried").hexdigest()
                + "\nsource=boreale-link\nchannel=main\n")
    env.setdefault("PLAYGUARD_SIM_BUNDLED", os.path.join(run_dir, "bundle"))
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open"}, open(config_file, "w"))
if MOSAIC:
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "hidden_tabs": ["activity"], "look_extra": {"schema": 1, "values": {"kit/appearance": "mosaique"}}}, open(config_file, "w"))
if HORIZON:   # as the tiles, with a tab hidden in the sidebar, which neither look has
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "hidden_tabs": ["activity"], "look_extra": {"schema": 1, "values": {"kit/appearance": "horizon"}}}, open(config_file, "w"))
if HORIZONUNLOCKED:
    env.setdefault("PLAYGUARD_SIM_UNLOCKED", "1")
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open", "theme": "light", "look_extra": {"schema": 1, "values": {"kit/appearance": "horizon"}}},
              open(config_file, "w"))
if FIRSTLOOK:
    env.setdefault("PLAYGUARD_SIM_NOT_SET_UP", "1")
    if os.path.exists(config_file):
        os.remove(config_file)
CONFIG_140 = os.path.join(ROOT, "tests", "config", "playguard-1.4.0.json")
if UPGRADE140:
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    shutil.copy(CONFIG_140, config_file)
if WEEK_BUDGET:
    shutil.rmtree(AGENT_DIR, ignore_errors=True)
if BREAKS:
    # The timer only warns at the limit (the pauses need it), no rules.json yet
    # and no agent on the card: the screen says so until the agent is there.
    env.setdefault("PLAYGUARD_SIM_ALARM_ONLY", "1")
    shutil.rmtree(AGENT_DIR, ignore_errors=True)
    if os.path.exists(os.path.join(nand_dir, "rules.json")):
        os.remove(os.path.join(nand_dir, "rules.json"))
if BEDTIME:
    # 20:00 (above), an hour before the simulated bedtime (21:00 every day),
    # with 90 minutes left: the bedtime stops play first.
    env.setdefault("PLAYGUARD_SIM_LEFT_MIN", "90")
if FORWARDERS or HBMENU or HOMEBREW or ATLAS_COVERS:
    # Nothing made in an earlier local run: the simulated HOME menu starts
    # with the one another app made (PLAYGUARD_SIM_KEEP is off), PlayGuard's
    # file with none, the made-up .nro files written again.
    for f in (os.path.join(nand_dir, "forwarders.json"), os.path.join(nand_dir, "history.json")):
        if os.path.exists(f):
            os.remove(f)
    shutil.rmtree(os.path.join(run_dir, "playguard_data", "sd", "switch"), ignore_errors=True)
sd_override = os.path.join(run_dir, "playguard_data", "sd", "atmosphere", "config", "override_config.ini")
hbmenu_state = os.path.join(run_dir, "playguard_data", "hbmenu_lock.txt")
if HBMENU:
    # The homebrew menu never locked in an earlier run; the signature patches
    # forwarders need (sigpatch files for fs and the loader).
    for f in (sd_override, hbmenu_state, os.path.join(run_dir, "playguard_data", "gate_rules.txt")):
        if os.path.exists(f):
            os.remove(f)
    # What the rescue sysmodule leaves after lifting it at boot (Atmosphère
    # updated since): told and recorded at start-up, then removed.
    os.makedirs(os.path.join(run_dir, "playguard_data"), exist_ok=True)
    open(os.path.join(run_dir, "playguard_data", "hbmenu_lock_report.txt"), "w").write(
        "reason=atmosphere\nresult=ok\nfrom=1.9.4\nto=1.9.5\n")
    # The gate's log of three tries the same evening (refused: the bell
    # tells it), and the lock PlayGuard held taken away from the file
    # outside it: both told and recorded at start-up.
    open(os.path.join(run_dir, "playguard_data", "gate_log.txt"), "w").write(
        "".join("2026-10-07 21:0%d\trefused\tsdmc:/switch/sphaira/sphaira.nro\n" % m for m in (3, 4, 5)))
    open(hbmenu_state, "w").write("ams=1.9.4\n")
    # The rescue module of an older PlayGuard: the check says which, and how
    # to replace it.
    module = os.path.join(run_dir, "playguard_data", "sd", "atmosphere", "contents", "4200000000505247")
    import hashlib
    def rescue_note(folder, nsp, version, numbered):
        os.makedirs(folder, exist_ok=True)
        open(os.path.join(folder, "exefs.nsp"), "wb").write(nsp)
        open(os.path.join(folder, "version.txt"), "w").write(
            f"version={version}\ncommit=smoke00\nsha256={hashlib.sha256(nsp).hexdigest()}\n{numbered}\nchannel=release\n")
    # One installed by a PlayGuard from before the module had its own numbers.
    rescue_note(module, b"NSP0", "1.2.0", "source=playguard")
    rescue_note(os.path.join(OUT, "bundle", "rescue"), b"NSP1", "9.8.7", "source=playguard-rescue\ntakes_over=playguard\nprotocol=2")
    env.setdefault("PLAYGUARD_SIM_BUNDLED", os.path.join(OUT, "bundle"))
    for kind in ("fs_patches", "loader_patches"):
        d = os.path.join(run_dir, "playguard_data", "sd", "atmosphere", "kip_patches", kind)
        os.makedirs(d, exist_ok=True)
        open(os.path.join(d, "0000000000000000.ips"), "wb").write(b"PATCHEOF")
data_dir = os.path.join(run_dir, "playguard_data")
if HOMEBREW:
    # Protection › Protected homebrew in use (PLAYGUARD_SIM_FORWARDERS: PlayGuard's,
    # sphaira protected, Star Atlas without the PIN, two screenshots), the
    # gate's files from no earlier run, sphaira paused for an hour by its gate.
    env["PLAYGUARD_SIM_FORWARDERS"] = "1"
    for f in ("gate_rules.txt", "gate_closed.txt", "rescue.html", "hbmenu_lock.txt"):
        if os.path.exists(os.path.join(data_dir, f)):
            os.remove(os.path.join(data_dir, f))
    if os.path.exists(sd_override):
        os.remove(sd_override)
    os.makedirs(data_dir, exist_ok=True)
    open(os.path.join(data_dir, "gate_pause.txt"), "w").write(
        "0\t%d\tsdmc:/switch/sphaira/sphaira.nro\n" % (int(time.time()) + 3600))
if HOMEBREW_OWNER:
    # Homebrews played with no account, sphaira's by two forwarders; given to nobody yet.
    env["PLAYGUARD_SIM_HOMEBREW"] = "2"
    owners_file = os.path.join(nand_dir, "homebrew_owners.json")
    if os.path.exists(owners_file):
        os.remove(owners_file)
if ACTIVITY_IMPORT:
    # An older play log, read into the archive at the start.
    env["PLAYGUARD_SIM_JOURNAL"] = "1"
    if os.path.exists(os.path.join(nand_dir, "play_journal.json")):
        os.remove(os.path.join(nand_dir, "play_journal.json"))
if FULL_BACKUP:
    # sphaira's two forwarders among the games, given to Alice, and a game renamed: what a backup keeps.
    env["PLAYGUARD_SIM_HOMEBREW"] = "2"
    full_dir = os.path.join(run_dir, "playguard_data", "full_backups")
    names_file = os.path.join(nand_dir, "game_names.json")
    shutil.rmtree(full_dir, ignore_errors=True)
    if os.path.exists(os.path.join(nand_dir, "carried_play.json")):
        os.remove(os.path.join(nand_dir, "carried_play.json"))
    os.makedirs(nand_dir, exist_ok=True)
    with open(names_file, "w", encoding="utf-8") as f:
        json.dump({"schema": 1, "titles": {"050537E2542E2000": {"name": "File manager", "original": "sphaira"}}}, f)
if SERVER_BACKUP:
    # A Lantern server on the network whose first sign-in gives no right to app backups, nothing of an earlier run.
    env["PLAYGUARD_SIM_LANTERN"] = "old"
    env["PLAYGUARD_SIM_LANTERN_SLOW"] = "600"   # an upload long enough to be seen on its way
    data_dir = os.path.join(run_dir, "playguard_data")
    shelf_dir = os.path.join(data_dir, "sim_lantern")
    vault_file = os.path.join(data_dir, "sd", "config", "boreale", "backup_key.json")
    names_file = os.path.join(nand_dir, "game_names.json")
    shutil.rmtree(shelf_dir, ignore_errors=True)
    for path in [vault_file] + [lantern_file(data_dir, name) for name in ("servers.json", "lantern.json", "backups.json")]:
        if os.path.exists(path):
            os.remove(path)
    os.makedirs(nand_dir, exist_ok=True)
    with open(names_file, "w", encoding="utf-8") as f:
        json.dump({"schema": 1, "titles": {"0100A1B2C3D41000": {"name": "Karts", "original": "Star Kart Racers"}}}, f)
if LINKED_APPS:
    # The agent running, two made-up apps of another author: one waiting, one allowed; and Ask for Time's
    # .nro on the SD card, for "Apps and companions" to say it is there.
    env["PLAYGUARD_SIM_MODULES"] = "agent:running"
    env["PLAYGUARD_SIM_AGENT"] = "running"
    sd = os.path.join(run_dir, "playguard_data", "sd")
    boreale = os.path.join(sd, "config", "boreale")
    linked_apps_fixture.write(boreale)
    os.makedirs(os.path.join(sd, "switch", "Ask-for-Time"), exist_ok=True)
    open(os.path.join(sd, "switch", "Ask-for-Time", "Ask-for-Time.nro"), "wb").close()
if SERVER_MESSAGES:
    # A Lantern server with messages, whose first sign-in gives no right to them; nothing of an earlier run.
    env["PLAYGUARD_SIM_LANTERN"] = "messages-old"
    data_dir = os.path.join(run_dir, "playguard_data")
    shelf_dir = os.path.join(data_dir, "sim_lantern")
    settings_file = os.path.join(data_dir, "sd", "config", "boreale", "messages.json")
    shutil.rmtree(shelf_dir, ignore_errors=True)
    for path in [settings_file, config_file] + [lantern_file(data_dir, name) for name in ("servers.json", "lantern.json", "backups.json", "seen_messages.json")]:
        if os.path.exists(path):
            os.remove(path)
if SERVER_SHARING:
    # A Lantern server that asks what the console may share; nothing of an earlier run.
    env["PLAYGUARD_SIM_LANTERN"] = "messages-sharing"
    data_dir = os.path.join(run_dir, "playguard_data")
    shelf_dir = os.path.join(data_dir, "sim_lantern")
    shutil.rmtree(shelf_dir, ignore_errors=True)
    for path in [config_file, os.path.join(data_dir, "sd", "config", "boreale", "console_ids.json"), os.path.join(nand_dir, "play_journal.json")] + [
            lantern_file(data_dir, name) for name in ("servers.json", "lantern.json", "backups.json", "seen_messages.json", "sharing.json")]:
        if os.path.exists(path):
            os.remove(path)
if SERVER_TERMS:
    # A Lantern server whose owner requires some of what the console may share; nothing of an earlier run.
    env["PLAYGUARD_SIM_LANTERN"] = "messages-sharing-requires"
    data_dir = os.path.join(run_dir, "playguard_data")
    shelf_dir = os.path.join(data_dir, "sim_lantern")
    shutil.rmtree(shelf_dir, ignore_errors=True)
    for path in [config_file, os.path.join(data_dir, "sd", "config", "boreale", "console_ids.json"), os.path.join(nand_dir, "play_journal.json")] + [
            lantern_file(data_dir, name) for name in ("servers.json", "lantern.json", "backups.json", "seen_messages.json", "sharing.json")]:
        if os.path.exists(path):
            os.remove(path)
if SERVER_SERVICES:
    # A Lantern server that requires the encrypted backups; nothing of an earlier run.
    env["PLAYGUARD_SIM_LANTERN"] = ""
    data_dir = os.path.join(run_dir, "playguard_data")
    shelf_dir = os.path.join(data_dir, "sim_lantern")
    shutil.rmtree(shelf_dir, ignore_errors=True)
    os.makedirs(shelf_dir, exist_ok=True)
    with open(os.path.join(shelf_dir, "services"), "w", encoding="utf-8") as f:
        f.write("required")
    for path in [os.path.join(data_dir, "sd", "config", "boreale", "backup_key.json")] + [
            lantern_file(data_dir, name) for name in ("servers.json", "lantern.json", "backups.json", "services.json")]:
        if os.path.exists(path):
            os.remove(path)
if SERVER_MAINTENANCE:
    # A Lantern server with messages, in no maintenance yet; the console's time is the host's, as the server's
    # (kept as it starts); nothing of an earlier run.
    env["PLAYGUARD_SIM_LANTERN"] = "messages"
    env["PLAYGUARD_SIM_NOW"] = str(int(time.time()))
    data_dir = os.path.join(run_dir, "playguard_data")
    shelf_dir = os.path.join(data_dir, "sim_lantern")
    shutil.rmtree(shelf_dir, ignore_errors=True)
    for path in [os.path.join(data_dir, "sd", "config", "boreale", "messages.json")] + [
            lantern_file(data_dir, name) for name in ("servers.json", "lantern.json", "backups.json", "seen_messages.json", "sharing.json")]:
        if os.path.exists(path):
            os.remove(path)
    os.makedirs(data_dir, exist_ok=True)
    with open(config_file, "w") as f:
        json.dump(with_look({"schema": 1, "look_extra": {"schema": 1, "values": {"kit/appearance": "horizon"}}}), f)
if GAME_NAMES:
    # sphaira's two forwarders among the games; no name chosen yet.
    env["PLAYGUARD_SIM_HOMEBREW"] = "2"
    names_file = os.path.join(nand_dir, "game_names.json")
    if os.path.exists(names_file):
        os.remove(names_file)
if GAME_COVERS:
    # sphaira's two forwarders among the games; no picture chosen yet, four files to choose from: a
    # poster named after the game (so the first), one of another name, one that is no picture and one
    # too large to be decoded.
    env["PLAYGUARD_SIM_HOMEBREW"] = "2"
    covers_file = os.path.join(nand_dir, "game_covers.json")
    copies_dir = os.path.join(nand_dir, "covers")
    if os.path.exists(covers_file):
        os.remove(covers_file)
    shutil.rmtree(copies_dir, ignore_errors=True)
    pictures_dir = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "playguard", "icons")
    shutil.rmtree(pictures_dir, ignore_errors=True)
    os.makedirs(pictures_dir)
    def poster(name, size, sky, sun, hill):
        w, h = size
        subprocess.run(IM + ["convert", "-size", f"{w}x{h}", f"gradient:{sky}", "-fill", sun, "-draw",
                       f"circle {w * 2 // 3},{h // 3} {w * 2 // 3},{h // 3 + min(w, h) // 7}", "-fill", hill, "-draw",
                       f"ellipse {w // 3},{h} {w * 2 // 3},{h // 3} 180,360", os.path.join(pictures_dir, name)], check=True)
    poster("Star Kart Racers.png", (800, 1200), "#1b1f5e-#f2795c", "#ffe8a0", "#2a1747")
    poster("a harbour.jpg", (1200, 800), "#0e5a73-#7fd6c2", "#f4f7fa", "#0b3a4a")
    poster("b too large.png", (4000, 3000), "#333333-#444444", "#555555", "#222222")
    with open(os.path.join(pictures_dir, "c damaged.jpg"), "w") as f:
        f.write("no picture\n")
    # Two games given a picture in an earlier run, the pictures deleted since: a good copy, a damaged one.
    before = {"0100A1B2C3D41000": "tent.png", "0100A1B2C3D42000": "gone.jpg"}
    os.makedirs(copies_dir)
    json.dump({"schema": 1, "titles": {t: {"picture": "sdmc:/config/boreale/playguard/icons/" + p, "x": 50} for t, p in before.items()}},
              open(covers_file, "w"))
    subprocess.run(IM + ["convert", "-size", "256x256", "gradient:#143d2b-#9fd38a", "-fill", "#f2c14e", "-draw",
                   "polygon 40,220 128,70 216,220", os.path.join(copies_dir, "0100A1B2C3D41000.jpg")], check=True)
    with open(os.path.join(copies_dir, "0100A1B2C3D42000.jpg"), "w") as f:
        f.write("damaged\n")
if ATLAS_COVERS:
    # Atlas' answers: the web simulator's (web/samples/atlas), Pixel Quest Deluxe's cover damaged.
    env["PLAYGUARD_SIM_FORWARDERS"] = "1"
    atlas_dir = os.path.join(OUT, "atlas")
    atlas_cache = os.path.join(run_dir, "playguard_data", "cache", "atlas_covers")
    atlas_kept = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "playguard", "icons", "atlas")
    for d in (atlas_dir, atlas_cache, atlas_kept):
        shutil.rmtree(d, ignore_errors=True)
    if os.path.exists(atlas_cache + ".json"):
        os.remove(atlas_cache + ".json")
    shutil.copytree(os.path.join(ROOT, "web", "samples", "atlas"), atlas_dir)
    with open(os.path.join(atlas_dir, "pixelquest.jpg"), "w") as f:
        f.write("damaged\n")
    env["PLAYGUARD_SIM_ATLAS"] = os.path.abspath(atlas_dir)
    # The development builds' setting that showed the covers in place of the icons: gone with the next save.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "atlas_covers": True}, open(config_file, "w"))
if GAME_SESSIONS:
    # Months of play in the console's log, sphaira's forwarders among the games, given to nobody.
    env["PLAYGUARD_SIM_JOURNAL"] = "2"
    env["PLAYGUARD_SIM_HOMEBREW"] = "2"
    for f in ("play_journal.json", "homebrew_owners.json"):
        if os.path.exists(os.path.join(nand_dir, f)):
            os.remove(os.path.join(nand_dir, f))
if LIBRARY:
    # A large library: All games builds its first covers, then the rest on
    # "Show every game".
    env.setdefault("PLAYGUARD_SIM_GAMES", "120")
if OUTSIDE or CADRANSTATES:
    # What PlayGuard saw last time (outside_change_logic): 100 min played
    # today (the console says 80), a clock 15 min off the steady one (the
    # simulated steady clock's source is 16 bytes of 0x53), 1 h 30 on
    # Saturday (the console has 3 h), and only Alice of the two accounts
    # (Léo is new).
    env.setdefault("PLAYGUARD_SIM_NOT_COUNTING", "1")
    if OUTSIDE:
        # "Not counting" after 30 s on screen rather than 90: the same
        # screens, a minute sooner (01_outside is taken well before).
        env.setdefault("PLAYGUARD_SIM_STALL_S", "30")
    watch_file = os.path.join(nand_dir, "watch.json")
    os.makedirs(os.path.dirname(watch_file), exist_ok=True)
    json.dump({"schema": 1, "date": "2026-10-08", "spent_s": 6000, "offset_s": 900, "steady_id": "53" * 16,
               "limits": [180, 120, 120, 120, 120, 120, 90],
               "accounts": [{"id": "%016X%016X" % (1, 1), "since": "2026-09-01"}]}, open(watch_file, "w"))
    history_file = os.path.join(nand_dir, "history.json")
    if os.path.exists(history_file):
        os.remove(history_file)   # the outside_* entries must be this run's
if SYSNOTES or AGENTLATEST or LATESTKEPT:
    # A simulated GitHub and switchbrew (util/sys_notes.hpp), shaped like
    # theirs: Atmosphère 1.12.0 runs (1.12.1 is out), hekate 6.5.3 is on the
    # SD card (6.5.4 is out, the first to support 23.0.1), the console runs
    # 22.5.0 (23.0.0 and 23.0.1 are out).
    sim_notes = os.path.join(run_dir, "sys_notes_sim")
    os.makedirs(sim_notes, exist_ok=True)
    # The update homebrews on the SD card: their buttons show on a newer version.
    for nro in ("aio-switch-updater/aio-switch-updater.nro", "daybreak.nro"):
        path = os.path.join(run_dir, "playguard_data", "sd", "switch", nro)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, "wb").write(b"NRO0")
    def release(repo, tag, date, body):
        return {"tag_name": tag, "html_url": f"https://github.com/{repo}/releases/tag/{tag}", "draft": False,
                "prerelease": False, "published_at": date, "body": body.replace("\n", "\r\n")}
    ams = "Atmosphere-NX/Atmosphere"
    json.dump([release(ams, "1.12.1", "2026-10-06T00:05:51Z",
                       "**1.12.1** is Atmosphère's ninety-fourth official release.\n\n"
                       "The following was changed since the last release:\n"
                       "* Support was added for the new \"BatchRead\" storage in `fs.mitm`.\n"
                       "  * Firmware 23.0.0 introduced a new type of filesystem storage.\n"
                       "* General system stability improvements to enhance the user's experience.\n\n"
                       "And the following was changed in 1.12.0:\n* Support was added for 23.0.0."),
               release(ams, "1.12.0", "2026-09-27T23:21:53Z",
                       "**1.12.0** is Atmosphère's ninety-third official release.\n\n"
                       "The following was changed since the last release:\n\n* Support was added for 23.0.0.\n"
                       "    * `mesosphère` was updated to reflect the latest official kernel behavior.\n"
                       "* General system stability improvements to enhance the user's experience."),
               release(ams, "1.11.2", "2026-06-16T22:01:02Z", "* Basic support was added for 22.5.0.")],
              open(os.path.join(sim_notes, "atmosphere.json"), "w"))
    def hekate_notes(v, fw):
        return ("![hekate-nyx-banner](https://example.invalid/banner.png)\n\n"
                "**Supports booting ALL current CFWs, Android, Linux and payload tools.**\n\n"
                f"### Latest HOS supported: {fw}\n\n\nhekate v{v} changes\n-------------\n- **HOS {fw} support**\n\n\n"
                "FAQ\n-------------\n\n- **Which Linux/Android distributions are supported?**\n Many.\n\n"
                "# How to update:\n- Drag n drop `bootloader` folder into sd card root.\n\n\n# Download:")
    json.dump([release("CTCaer/hekate", "v6.5.4", "2026-09-28T00:06:10Z", hekate_notes("6.5.4", "23.0.1")),
               release("CTCaer/hekate", "v6.5.3", "2026-06-16T22:14:44Z", hekate_notes("6.5.3", "22.5.0"))],
              open(os.path.join(sim_notes, "hekate.json"), "w"))
    sp = "impeeza/sys-patch"
    json.dump([release(sp, "v1.6.3.0", "2026-10-19T05:33:00Z",
                       "Thanks to @borntohonk for adding the am hbxfix for firmware 22.0.0"),
               release(sp, "v1.6.2.3", "2026-06-17T08:03:00Z",
                       "Merge pull request #38 from borntohonk/master\n\nerpt fix - latest ams only")],
              open(os.path.join(sim_notes, "syspatch.json"), "w"))
    # PlayGuard's own releases, as its release workflow writes their pages:
    # 1.0.0 runs (the simulated version), 1.1.0 is out.
    def playguard_notes(v, highlight, change, others=""):
        return (f"## [{v}](https://github.com/boreale-labs/PlayGuard/compare/v1.0.0...v{v}) \u00b7 2026-10-14\n\n"
                f"<p>\u2b07\ufe0f <a href=\"https://github.com/boreale-labs/PlayGuard/releases/download/v{v}/playguard.zip\">"
                "<b>Download playguard.zip</b></a> (2.4 MB)</p>\n\n<hr>\n\n### \U0001f31f Highlights\n\n"
                f"* \u23f0 **{highlight}**:  \n  Choose what the console does when the play-time limit is reached.\n\n"
                "<!-- console:hide -->\n> [!IMPORTANT]\n> Summary written automatically.\n<!-- /console -->\n"
                "<!-- console: Summary written automatically. -->\n\n<hr>\n\n"
                f"<details>\n<summary><b>Every change in {v}</b> (1 change)</summary>\n\n### \U0001f680 Features\n\n"
                f"* **play-timer:** {change} ([#134](https://github.com/boreale-labs/PlayGuard/issues/134)) "
                "([cc4b958](https://github.com/boreale-labs/PlayGuard/commit/cc4b958acba7017bb8b178c192d99a1448f66063))\n"
                f"{others}\n</details>\n\n## \U0001f4e6 Install\n\n1. **New install**: download `playguard.zip`.\n")
    pg = "boreale-labs/PlayGuard"
    json.dump([release(pg, "v1.1.0", "2026-10-14T22:31:37Z",
                       playguard_notes("1.1.0", "When time is up", "choose what the console does when the time is up",
                                       # Enough parts of the app for the chips that lead to each
                                       "".join(f"* **{part}:** a change :robot: in it\n" for part in ("activity", "backup", "clock", "forwarders", "home")))),
               release(pg, "v1.0.0", "2026-10-12T20:17:06Z",
                       playguard_notes("1.0.0", "Play-time limit", "the same every day or one per day"))],
              open(os.path.join(sim_notes, "playguard.json"), "w"))
    rows = [("22.0.0", "March 3, 2026"), ("22.1.0", "May 5, 2026"), ("22.5.0", "June 16, 2026"),
            ("23.0.0", "September 10, 2026"), ("23.0.1", "October 1, 2026")]
    open(os.path.join(sim_notes, "System_Versions.wiki"), "w").write(
        "{| class=\"wikitable\"\n|-\n! System version\n! Release date\n" +
        "".join(f"|-\n| [[{v}]]\n| {d} (UTC)\n" for v, d in rows) + "|}\n")
    pages = {
        "22.5.0": ("June 16, 2026", "no", "* General system stability improvements to enhance the user's experience.", "sdb"),
        "23.0.0": ("September 10, 2026", "yes",
                   "* Added \u201cSettings\u201d to Virtual Game Cards from the HOME Menu.\n"
                   "** You can review and edit which of your systems can use virtual game cards.\n"
                   "* General system stability improvements to enhance the user's experience.", "usb, pctl, ns"),
        "23.0.1": ("October 1, 2026", "<fill this in manually>",
                   "* Fixed an issue from system version 23.0.0 where software occasionally took a long time to start.", "sdb"),
    }
    for v, (d, flaws, log_text, sysmodules) in pages.items():
        open(os.path.join(sim_notes, v + ".wiki"), "w").write(
            f"The Switch {v} system update was released on {d} (UTC).\n\nSecurity flaws fixed: {flaws}.\n\n"
            "==Change-log==\n[https://en-americas-support.nintendo.com/ Official] ALL change-log:\n"
            f"{log_text}\n\n==System Titles==\n* The following titles were updated:\n** Sysmodules: {sysmodules}.\n")
    env.setdefault("PLAYGUARD_SIM_SYS_NOTES", sim_notes)
    env.setdefault("PLAYGUARD_SIM_SYS_LATEST", "1.12.1:6.5.4:23.0.1:1.6.3.0")
    # No PlayGuard update offered over the Console tab by the same check.
    env.setdefault("PLAYGUARD_SIM_LATEST", "offline")
    env.setdefault("PLAYGUARD_SIM_FW", "22.5.0")   # behind 23.0.0 and 23.0.1
    update_bin = os.path.join(run_dir, "playguard_data", "sd", "bootloader", "update.bin")
    os.makedirs(os.path.dirname(update_bin), exist_ok=True)
    open(update_bin, "wb").write(b"\0" * 0x40 + b"ICTC" + bytes([ord("0") + 6, ord("0") + 5, ord("0") + 3, 0]))
    # sys-patch 1.6.2.3 installed, its log.ini naming it (1.6.3.0 is out).
    sd = os.path.join(run_dir, "playguard_data", "sd")
    os.makedirs(os.path.join(sd, "atmosphere", "contents", "420000000000000B", "flags"), exist_ok=True)
    open(os.path.join(sd, "atmosphere", "contents", "420000000000000B", "exefs.nsp"), "wb").write(b"PFS0")
    open(os.path.join(sd, "atmosphere", "contents", "420000000000000B", "flags", "boot2.flag"), "wb").close()
    os.makedirs(os.path.join(sd, "config", "sys-patch"), exist_ok=True)
    open(os.path.join(sd, "config", "sys-patch", "log.ini"), "w").write(
        "[stats]\nversion=v1.6.2.3\nfw_version=22.5.0\nis_emummc=1\n")
    notes_cache = os.path.join(run_dir, "playguard_data", "cache", "sys_notes.json")
    if os.path.exists(notes_cache):
        os.remove(notes_cache)   # fetched in this run
    # Checking for updates at start-up (the daily check), not done yet today.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "update_daily": True}, open(config_file, "w"))
if AGENTLATEST:
    # The agent made the checks (check_versions=1) a moment ago: latest.conf
    # names newer ones than the simulated network would (which is cut off).
    # PlayGuard must show them and not check for itself.
    env["PLAYGUARD_SIM_SYS_LATEST"] = "offline"
    agent_dir = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale")
    os.makedirs(agent_dir, exist_ok=True)
    open(os.path.join(agent_dir, "latest.conf"), "w").write(
        f"schema=1\nchecked={int(time.time())}\natmosphere=1.12.2\nhekate=6.5.5\nfirmware=23.0.1\nsyspatch=1.6.3.0\n"
        f"integration=0.9.0\nclock_checked={int(time.time())}\nclock_network=4\nclock_user=4\nclock_server=pool.example.org\n")
if LATESTKEPT:
    # The last check's versions kept on the SD card a moment ago (cache/
    # sys_latest.json), the network cut: Console must show
    # them at once, with no press of Update, and PlayGuard must not check.
    env["PLAYGUARD_SIM_SYS_LATEST"] = "offline"
    kept_dir = os.path.join(run_dir, "playguard_data", "cache")
    os.makedirs(kept_dir, exist_ok=True)
    json.dump({"schema": 1, "checked": int(time.time()), "atmosphere": "1.12.2", "hekate": "6.5.5",
               "firmware": "23.5.0", "syspatch": "1.6.3.0"}, open(os.path.join(kept_dir, "sys_latest.json"), "w"))
if LOCK:
    # PIN › Protect PlayGuard with the PIN › To open PlayGuard: the lock screen comes
    # first, and the right PIN (the simulated PIN screen accepts) opens the
    # app in its place. And without the intro (Preferences): no intro hold.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open", "intro": False}, open(config_file, "w"))
    env["PLAYGUARD_SIM_PIN_MS"] = "8000"   # long enough to see what is behind it
if STARTCHILD_UNLOCKED:
    env.setdefault("PLAYGUARD_SIM_UNLOCKED", "1")
if STARTCHILD:
    # Preferences › Start on the child screen, with the PIN on to open
    # PlayGuard: the child screen comes first, in place of the lock screen.
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "pin_lock": "open", "start_child": True, "intro": False}, open(config_file, "w"))
if LOADING:
    env["PLAYGUARD_SIM_HOLD_LOADING"] = "1"
if STARTGATE:
    # Forwarders made, one protected, by a build that carries its gate and
    # its loader, on a card where the gate takes longer than the freeze
    # watch allows: the main screen must not wait for it (check_freezes).
    env["PLAYGUARD_SIM_FORWARDERS"] = "1"
    env["PLAYGUARD_SIM_GATE_MS"] = "600"
    # Five refusals of today in the gate's log: read with the gate, off the
    # main thread, then told (the day's, and more than the week before).
    os.makedirs(data_dir, exist_ok=True)
    for f in ("history.json", "gate_tally.json"):   # an earlier run's
        if os.path.exists(os.path.join(nand_dir, f)):
            os.remove(os.path.join(nand_dir, f))
    open(os.path.join(data_dir, "gate_log.txt"), "w").write(
        "".join(time.strftime("%Y-%m-%d", time.gmtime(int(env["PLAYGUARD_SIM_NOW"]))) + " 00:0%d\trefused\tsdmc:/switch/sphaira/sphaira.nro\n" % m for m in range(5)))
if ROLLBACK:
    # A build installed in place whose last start never reached its first
    # screen, the build before it kept: the start-up screen offers it before
    # anything else, A asks for the PIN (refused first: nothing swapped),
    # takes it back and hbloader starts it. Then a start that is not after a
    # crash: nothing offered (see the end of the run).
    env.setdefault("PLAYGUARD_SIM_HBLOADER", "1")
    env["PLAYGUARD_SIM_BOOT_CHOICE"] = "a"
    sd_nro = os.path.join(run_dir, "playguard_data", "sd", "switch", "boreale", "playguard.nro")
    os.makedirs(os.path.dirname(sd_nro), exist_ok=True)
    open(sd_nro, "w").write("the build that crashes")
    open(sd_nro + ".previous", "w").write("the build before")
    data = os.path.join(run_dir, "playguard_data")
    json.dump({"label": "1.0.0 (0abc123)"}, open(os.path.join(data, "previous_build.json"), "w"))
    json.dump({"label": "PR #38", "starts": 1}, open(os.path.join(data, "boot_check.json"), "w"))
# Check for updates every day is on by default now; the scenarios keep the checks
# to the ones they ask for (a config file that says update_daily still wins).
env.setdefault("PLAYGUARD_SIM_NO_DAILY", "1")
# The kit's freeze watch runs in every scenario, developer mode or not (check_freezes).
env.setdefault("PLAYGUARD_SIM_FREEZE_WATCH", "1")
log = open(os.path.join(OUT, "app.log"), "w")
def have(tool):
    return subprocess.run(["which", tool], capture_output=True).returncode == 0


# Line-buffered output, so app.log is complete at any moment (messages()).
cmd = (["stdbuf", "-oL", "-eL"] if have("stdbuf") else []) + [APP]
if have("dbus-run-session"):
    cmd = ["dbus-run-session", "--"] + cmd
if ROLLBACK:
    # First the PIN screen left with B: A on the start-up screen does not
    # go back, the build installed starts (its window), the two builds as
    # they are; its start counts again, so the run below is offered too.
    refused_log_file = os.path.join(OUT, "app-pin-refused.log")
    refused_env = dict(env, PLAYGUARD_SIM_FAIL="pin_entry")
    with open(refused_log_file, "w") as refused_log:
        # Its own process group, all of it ended (dbus-run-session's child
        # too), before the run below reads the same files.
        p = subprocess.Popen(cmd, cwd=run_dir, env=refused_env, stdout=refused_log, stderr=subprocess.STDOUT,
                             start_new_session=True)
        for _ in range(40):
            if p.poll() is not None or "start-up: loading screen drawn" in open(refused_log_file, errors="replace").read():
                break
            time.sleep(0.2)
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
        p.wait()
    text = open(refused_log_file, errors="replace").read()
    refused = None
    if "rollback: offered" not in text or "rollback: not gone back, the PIN not entered" not in text:
        refused = "the start-up screen did not ask for the PIN before going back"
    elif "next load: sdmc:" in text or open(sd_nro).read() != "the build that crashes":
        refused = "the two builds were swapped without the PIN"
    elif "start-up: loading screen drawn" not in text:
        refused = "the build installed did not start once the PIN was not entered"
    elif json.load(open(os.path.join(data, "boot_check.json"))).get("starts") != 2:
        refused = "the start after the PIN was not entered was not counted"
    if refused:
        print("SMOKE FAILED:", refused)
        print(text[-3000:])
        sys.exit(1)
# The "Your settings have moved" screen is for a config.json from before the
# key: the scenarios that seed one tell it already seen (their screenshots
# stay as they were), "moved" seeds one that did not, and a language to read it in.
if MOVED:
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    json.dump({"schema": 1, "language": os.environ.get("PLAYGUARD_SMOKE_LANGUAGE", "en-US")}, open(config_file, "w"))
elif os.path.exists(config_file):
    try:
        seeded = json.load(open(config_file))
        if isinstance(seeded, dict) and "screens_seen" not in seeded and not UPGRADE140:
            seeded["screens_seen"] = 99   # whatever the layout: no "settings have moved" screen
            json.dump(seeded, open(config_file, "w"))
    except ValueError:
        pass   # a damaged file on purpose: left as it is
# The look of a new install is Horizon, and its first start asks for one: the
# scenarios walk through the Boréale look, chosen already, unless they say
# another one. "firstlook" and "upgrade140" are the ones that are asked.
if not FIRSTLOOK and not UPGRADE140:
    os.makedirs(os.path.dirname(config_file), exist_ok=True)
    try:
        seeded = json.load(open(config_file)) if os.path.exists(config_file) else {"schema": 1, "screens_seen": 99}
        if isinstance(seeded, dict):
            json.dump(with_look(seeded), open(config_file, "w"))
    except ValueError:
        pass
# How the app itself ended (check_exit): dbus-run-session goes at the first
# SIGTERM without waiting for it, so a shell around the app alone writes its
# status down. The shell outlives the SIGTERM (a trap, which the app does not
# inherit); 128 + N is the signal N.
exit_status_file = os.path.join(OUT, "exit_status")
if os.path.exists(exit_status_file):
    os.remove(exit_status_file)
RECORD = ["sh", "-c", 'trap : TERM; "$@"; echo $? > "$0.part"; mv "$0.part" "$0"', exit_status_file]
wrapper = cmd[:cmd.index("--") + 1] if "--" in cmd else []
# A session of its own: finish() stops the app with its wrappers (stopping
# only dbus-run-session would leave PlayGuard running).
proc = subprocess.Popen(wrapper + RECORD + cmd[len(wrapper):], cwd=run_dir, env=env, stdout=log,
                        stderr=subprocess.STDOUT, start_new_session=True)


def alive():
    return proc.poll() is None


# The pauses around a press (the longest: pause() ends them as soon as the
# screen has settled) and before a screenshot (all of it, shot()). Aurore's longest animation (a
# toast coming in) takes 300 ms, and a label starts scrolling after 1.5 s
# focused: a screenshot comes 0.9 s after the last press at most, every
# animation over, no label moving yet.
KEY_BEFORE = 0.35
KEY_AFTER = 0.1
SHOT_WAIT = 0.45


class _Keys:
    """Key presses through XTest (libXtst, which xdotool uses too): the press
    and its release go together, the release with XTest's delay, which the X
    server itself waits. Sent by xdotool with a sleep between them, a release
    could come late on a busy machine, and a key the app sees held 250 ms is
    repeated (Aurore's BUTTOM_REPEAT_TRIGGER): one Right moved the focus two
    tiles on."""

    def __init__(self):
        self.x11 = ctypes.CDLL(ctypes.util.find_library("X11") or "libX11.so.6")
        self.xtst = ctypes.CDLL(ctypes.util.find_library("Xtst") or "libXtst.so.6")
        self.x11.XOpenDisplay.restype = ctypes.c_void_p
        self.x11.XOpenDisplay.argtypes = [ctypes.c_char_p]
        self.x11.XStringToKeysym.restype = ctypes.c_ulong
        self.x11.XStringToKeysym.argtypes = [ctypes.c_char_p]
        self.x11.XKeysymToKeycode.restype = ctypes.c_ubyte
        self.x11.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
        self.x11.XSync.argtypes = [ctypes.c_void_p, ctypes.c_int]
        self.xtst.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_int, ctypes.c_ulong]
        self.x11.XCloseDisplay.argtypes = [ctypes.c_void_p]
        self.display = self.x11.XOpenDisplay(env["DISPLAY"].encode())
        if not self.display:
            fail("cannot open the display " + env["DISPLAY"])
        # Closed before the script ends: a client still connected kept
        # xvfb-run's Xvfb alive for seconds, its display taken from the next
        # scenario's.
        atexit.register(self.close)

    def close(self):
        if self.display:
            self.x11.XCloseDisplay(self.display)
            self.display = None

    def press(self, name, hold):
        code = self.x11.XKeysymToKeycode(self.display, self.x11.XStringToKeysym(name.encode()))
        if not code:
            fail(f"no key {name!r}")
        self.xtst.XTestFakeKeyEvent(self.display, code, 1, 0)
        self.xtst.XTestFakeKeyEvent(self.display, code, 0, round(hold * 1000))
        self.x11.XSync(self.display, 0)   # back once the server has released it


_keys = None


def _settle():
    """The app's loop number and whether its screen has settled, or None (no
    file yet, a build without AURORE_DEV_TOOLS)."""
    try:
        with open(SETTLE) as f:
            loop, ok = f.read().split()
        return int(loop), ok == "1"
    except (OSError, ValueError):
        return None


def pause(most):
    """Waits for the screen to settle: a loop of the app's, begun after this
    call, with no animation, no task, the input free and nothing to redraw
    (Aurore's Application::isSettled()), `most` seconds at most, the fixed
    pause this used to be. A screen that never settles (a label scrolling
    after 1.5 s focused) gets that pause, no more; one that settles at once
    no longer waits it out."""
    end = time.time() + most
    first = _settle()
    if first is None:
        time.sleep(most)
        return
    while time.time() < end:
        now = _settle()
        if now and now[0] > first[0] + 1 and now[1]:
            return
        time.sleep(0.01)


def key(name, n=1, hold=0.02):
    """Presses `name` n times, each exactly once. A held Down / Up repeats
    (ScrollView scrolls a long text, then moves the focus again); with frames
    as slow as under software GL, even an 80 ms press could. So each press
    waits for the screen to settle (pause(), KEY_BEFORE at most: Aurore's
    animations last 300 ms at most, timed by the clock, not by the frames)
    and is released `hold` seconds later (20 ms by default), timed by the X
    server (_Keys) so a busy machine cannot hold it longer; then for the
    press to be taken in (pause(), KEY_AFTER at most)."""
    global _keys
    if _keys is None:
        _keys = _Keys()
    for _ in range(n):
        pause(KEY_BEFORE)
        _keys.press(name, hold)
        pause(KEY_AFTER)


def focused():
    """The words of the line that has the focus now (PLAYGUARD_SIM_FOCUS_LOG:
    Aurore's cadran/ui/focus_log.cpp), or None."""
    log.flush()
    last = None
    for l in open(os.path.join(OUT, "app.log"), errors="replace"):
        at = l.find("focus: ")
        if at >= 0:
            last = l[at + len("focus: "):].rstrip("\n")
    # A no-break space ("1\u00a0h") as a plain one, as the test writes it.
    return last.replace("\u00a0", " ") if last is not None else None


def focus_moves():
    """How many times the focus moved so far."""
    log.flush()
    return sum("focus: " in l for l in open(os.path.join(OUT, "app.log"), errors="replace"))


def go_to(label, direction="Down", most=25):
    """Presses `direction` until the line `label` has the focus (its words, in
    English), `most` times at most: a list or a sheet whose lines move keeps
    its tests right."""
    pause(KEY_BEFORE)          # the sheet just opened has its focus
    for _ in range(most):
        if focused() == label:
            return
        key(direction)
    if focused() != label:
        fail(f"no line {label!r} reached with {direction} (the focus on {focused()!r})")


def add_server():
    """From Connections' line, the Lantern servers' list (empty): finds the made-up one and keeps it, up to
    its sign-in screen."""
    key("Return")              # the list, on "Find on this network"
    pause(KEY_BEFORE)
    key("Return")
    time.sleep(1.5)
    key("Return")              # the one found


def server_page():
    """From the list just after a server was added: its page."""
    key("Up")                  # its card, above "Find on this network"
    key("Return")
    time.sleep(2)


def homebrew_menu(direction="Down"):
    """From Protected homebrew, opens the homebrew menu's own screen: the focus
    on its card."""
    go_to("Homebrew menu", direction)
    key("Return")
    time.sleep(1.2)            # its entrance over (its card reads as the line did: no move to wait for)


def open_prefs(line, tapped=False):
    """From Preferences' menu, opens the short screen of `line` (its words, in
    English): the focus on its first line. `tapped`: the menu was opened with
    a touch."""
    go_to(line)
    if tapped:                 # after a touch, the first button only shows the focus again
        key("Up")
        go_to(line)
    moves = focus_moves()
    key("Return")
    wait_until(f"Preferences' screen {line!r}", lambda: focus_moves() > moves)
    time.sleep(0.6)            # its entrance over


def tap(x, y):
    """A touch at (x, y): the desktop build reads the left mouse button as one."""
    pause(KEY_BEFORE)
    subprocess.run(["xdotool", "mousemove", str(x), str(y), "mousedown", "1", "sleep", "0.05", "mouseup", "1"], env=env)
    pause(KEY_AFTER)


def zl():
    """ZL: Shift+L on the desktop build's keyboard."""
    pause(KEY_BEFORE)
    subprocess.run(["xdotool", "keydown", "shift", "keydown", "l", "sleep", "0.05", "keyup", "l", "keyup", "shift"], env=env)
    pause(KEY_AFTER)


def zr():
    """ZR: Shift+R on the desktop build's keyboard."""
    pause(KEY_BEFORE)
    subprocess.run(["xdotool", "keydown", "shift", "keydown", "r", "sleep", "0.05", "keyup", "r", "keyup", "shift"], env=env)
    pause(KEY_AFTER)


def screen(name):
    """A screenshot of the screen without the footer (its clock follows the
    host), as <out-dir>/name.png."""
    path = os.path.join(OUT, name + ".png")
    subprocess.run(IM + ["import", "-window", "root", "-crop", "1280x650+0+0", "+repage", path], env=env)
    return path


def key_to_end(name, most=50, hold=0.02):
    """Presses `name` until the screen stops changing (the end of the list:
    the focus and the scroll stay put), `most` times at most. A pixel counts
    as changed past 10 % (the focused tile's shade wavers by a few), as in
    library/boreale-kit/tools/visual_check.py; a screen that never settles gets all `most`
    presses, as key() would."""
    before = screen("_before")
    for _ in range(most):
        key(name, hold=hold)
        now = screen("_now")
        changed = subprocess.run(IM + ["compare", "-fuzz", "10%", "-metric", "AE", before, now, "null:"],
                                 capture_output=True, text=True).stderr.split()
        os.replace(now, before)
        if changed[:1] == ["0"]:   # ImageMagick 7 adds " (0)"
            break
    os.remove(before)


def button_x():
    """Ⓧ: the desktop build reads it from the middle mouse button (the
    keyboard has none), clicked over the title, where nothing takes the focus."""
    pause(KEY_BEFORE)
    subprocess.run(["xdotool", "mousemove", "640", "40", "mousedown", "2", "sleep", "0.05", "mouseup", "2"], env=env)
    pause(KEY_AFTER)


def shot(name):
    # The old fixed pause before a screenshot, whatever pause() says: a view
    # drawing itself on the clock without asking for a frame (a fade in a
    # section's title) is out of Aurore's sight. The presses before it are
    # where the time is won.
    time.sleep(KEY_AFTER + SHOT_WAIT)
    subprocess.run(IM + ["import", "-window", "root", os.path.join(OUT, name + ".png")], env=env)
    if not alive():
        fail(f"app exited while showing {name}")


def messages():
    """What the app told the user so far: every toast (ui::notify) and every
    error dialog (ui::error), both logged."""
    log.flush()
    out = []
    for l in open(os.path.join(OUT, "app.log"), errors="replace"):
        for tag in ("toast: ", "error: "):
            if tag in l:
                out.append(l.split(tag, 1)[1].strip())
    return out


def removal_done(count):
    """A removal's dialog said every game went ("N games removed", its last
    state before it closes by itself, in place of a toast)."""
    log.flush()
    return any("removal: %d games removed" % count in l for l in open(os.path.join(OUT, "app.log"), errors="replace"))


def fail(msg):
    log.flush()
    print("SMOKE FAILED:", msg)
    print(open(os.path.join(OUT, "app.log")).read()[-3000:])
    sys.exit(1)


EXIT_WAIT_S = 20   # the app's own waits at the end are 4 s at most; a sanitizer build is slower


def check_exit():
    """The app, stopped or gone by itself, must have ended its run (main
    returned 0): a crash while its memory is freed comes after the last line
    of its journal and leaves every screen right."""
    end = time.time() + EXIT_WAIT_S
    while not os.path.exists(exit_status_file) and time.time() < end:
        time.sleep(0.1)
    if not os.path.exists(exit_status_file):
        try:
            os.killpg(proc.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
        fail(f"the app was still running {EXIT_WAIT_S} s after it was asked to stop")
    status = int(open(exit_status_file).read())
    if status > 128:
        fail(f"the app crashed as it closed (signal {status - 128})")
    if status:
        fail(f"the app closed with an error (exit status {status})")


if ROLLBACK:
    # No window: PlayGuard ends at once, the previous build in place.
    try:
        proc.wait(20)
    except subprocess.TimeoutExpired:
        proc.kill()
        fail("still running: the previous build was not offered at start-up")
    check_exit()
    log.flush()
    text = open(os.path.join(OUT, "app.log"), errors="replace").read()
    if "Its last start did not finish" not in text or "Go back to 1.0.0 (0abc123)" not in text:
        fail("the start-up screen did not offer the previous build")
    if "next load: sdmc:/switch/boreale/playguard.nro" not in text:
        fail("the previous build was not set as the next homebrew")
    if open(sd_nro).read() != "the build before" or open(sd_nro + ".previous").read() != "the build that crashes":
        fail("the two builds were not swapped")
    if os.path.exists(os.path.join(data, "boot_check.json")):
        fail("the start check was left behind")
    if json.load(open(os.path.join(data, "previous_build.json"))).get("label") != "1.0.0 (1a2b3c4)":
        fail("the build gone back from is not named as the previous one")

    # The next start (no start check left): nothing offered, it goes on to
    # its window, the two builds as they are.
    run_log_file = os.path.join(OUT, "app-again.log")
    with open(run_log_file, "w") as run_log:
        p = subprocess.Popen(cmd, cwd=run_dir, env=env, stdout=run_log, stderr=subprocess.STDOUT)
        for _ in range(40):
            if p.poll() is not None or "start-up: loading screen drawn" in open(run_log_file, errors="replace").read():
                break
            time.sleep(0.5)
        if p.poll() is None:
            p.kill()
        p.wait()
    text = open(run_log_file, errors="replace").read()
    if "start-up: loading screen drawn" not in text:
        fail("the start after going back did not reach its loading screen")
    if "rollback: offered" in text or "next load: sdmc:" in text:
        fail("the previous build was offered at a start that was not after a crash")
    if open(sd_nro).read() != "the build before" or open(sd_nro + ".previous").read() != "the build that crashes":
        fail("a start that was not after a crash swapped the two builds")
    print("desktop smoke test passed:", OUT)
    sys.exit(0)


for _ in range(60):
    if subprocess.run(["xdotool", "search", "--name", "PlayGuard"], env=env, capture_output=True).returncode == 0:
        break
    if not alive():
        fail("app exited during start-up")
    time.sleep(0.5)
else:
    fail("no window after 30 s")
# The window exists before its first frame: wait until the screen is drawn
# (not all black), else the first screenshot can catch an empty window on a
# slow runner. Then a moment more for the first screen to settle.
probe = os.path.join(OUT, "_first_frame.png")
for _ in range(40):
    subprocess.run(IM + ["import", "-window", "root", probe], env=env)
    mean = subprocess.run(IM + ["convert", probe, "-format", "%[fx:mean]", "info:"], capture_output=True, text=True).stdout
    if mean and float(mean) > 0.05:
        break
    if not alive():
        fail("app exited during start-up")
    time.sleep(0.5)
else:
    fail("the window stayed black for 20 s")
os.remove(probe)


def journal_text():
    """This start's session journal, where the kit's own lines are (they are not all on the standard output)."""
    sessions = glob.glob(os.path.join(run_dir, "playguard_data", "logs", "sessions", "session_*.txt"))
    return open(max(sessions), errors="replace").read() if sessions else ""


def logged(text, wait=0):
    """Whether the app logged `text`; the journal is written now and then: up to `wait` seconds for it."""
    end = time.time() + wait
    while True:
        log.flush()
        if any(text in l for l in open(os.path.join(OUT, "app.log"), errors="replace")) or text in journal_text():
            return True
        if time.time() >= end:
            return False
        time.sleep(0.25)


def wait_until(what, check, timeout=10):
    """Waits for check() to be true, `timeout` seconds at most: for what an
    action does after its screen closed (a dialog's button runs when the
    dialog's closing animation ends)."""
    end = time.time() + timeout
    while time.time() < end:
        if check():
            return
        if not alive():
            fail(f"app exited while waiting for {what}")
        time.sleep(0.05)
    fail(f"no {what} after {timeout} s")


# What is drawn first is the loading screen: wait for the screen after it
# (or, holding it, for its last step).
started = "start-up: held on the loading screen" if LOADING else "start-up: first screen ready"
for _ in range(60):
    if logged(started):
        break
    if not alive():
        fail("app exited during start-up")
    time.sleep(0.5)
else:
    fail("no first screen after the loading screen in 30 s")
time.sleep(2)
if not SCENARIO or GAMES:
    # The start-up check of the installed games: the bell counts them.
    for _ in range(40):
        if logged("games: start-up check done"):
            break
        time.sleep(0.25)
    else:
        fail("the installed games were not checked at start-up")
# The intro (Preferences, on by default): the loading screen stays INTRO_US. The
# app logs its length ("start-up: intro, N ms at least"); the checks read it
# there, so the duration lives in one place (LoadingActivity::INTRO_US).
def log_lines():
    log.flush()
    return list(open(os.path.join(OUT, "app.log"), errors="replace"))


def intro_ms():
    """The intro's length the app logged, in ms, or None when it logged none."""
    for l in log_lines():
        m = re.search(r"start-up: intro, (\d+) ms at least", l)
        if m:
            return int(m.group(1))
    return None


intro = intro_ms()
if (LOCK or STARTCHILD or TIMEREQUEST) and intro is not None:
    fail("the intro was shown with \"intro\": false in config.json")
if not (LOCK or STARTCHILD or TIMEREQUEST) and intro is None:
    fail("no intro at start-up")
if not LOADING and not LOCK and not STARTCHILD and not TIMEREQUEST:
    ready = [l for l in log_lines() if "start-up: first screen ready after" in l]
    m = re.search(r"after (\d+) ms", ready[0]) if ready else None
    if not m or int(m.group(1)) < intro:
        fail("the first screen came before the end of the intro: " + (ready[0].strip() if ready else "no line"))

tabs = ["dashboard", "activity", "play_timer", "protection", "console", "connections", "backups", "preferences", "about"]


def steps(a, b):
    """Sidebar presses from tab `a` down to tab `b`, which is under it."""
    n = tabs.index(b) - tabs.index(a)
    assert n >= 0, f"{b} is above {a}"
    return n


FREEZE_LIMIT_MS = 250   # the kit's watch (perf::start_watch default), told in the line itself
# A shared CI runner can stall a whole process for a few hundred ms (CPU taken
# by neighbours), in screens that have nothing to do with the diff. There the
# smoke fails from FREEZE_CI_LIMIT_MS: a real freeze (a blocking read, a long
# layout) is far longer, and tools/smoke_all.py runs a scenario once more before
# it counts a freeze-only failure. Locally the kit's 250 ms stays the limit.
# PLAYGUARD_SMOKE_FREEZE_MS overrides both.
FREEZE_CI_LIMIT_MS = 600


def freeze_fail_ms(watch_ms):
    """The longest freeze (ms) that still passes is below this value."""
    env = os.environ.get("PLAYGUARD_SMOKE_FREEZE_MS")
    if env and env.isdigit():
        return max(int(env), watch_ms)
    return max(FREEZE_CI_LIMIT_MS, watch_ms) if os.environ.get("GITHUB_ACTIONS") else watch_ms


def check_freezes():
    """Fails when the app's exit line, "perf: freezes: N longest_ms: X limit_ms: Y"
    (kit perf::freeze_summary), counts a freeze of Y ms or more outside the
    loading scene. The watch runs in developer mode only: a scenario without it
    says limit_ms 0 (or no line) and is not checked (the scenarios set
    PLAYGUARD_SIM_FREEZE_WATCH=1, so the watch runs in all of them)."""
    # The app is still leaving when its launcher has gone: wait for its line.
    for _ in range(40):
        text = open(os.path.join(OUT, "app.log"), errors="replace").read()
        if "perf: freezes:" in text:
            break
        time.sleep(0.25)
    found = re.findall(r"perf: freezes: (\d+) longest_ms: (\d+) limit_ms: (\d+)", text)
    if not found:
        print("freeze check: no summary line (the app did not exit by itself, or developer mode is off)")
        return
    count, longest, limit = map(int, found[-1])
    if limit == 0:
        print("freeze check: skipped (developer mode off, no freeze watch)")
        return
    print(f"freeze check: {count} freeze(s) of {limit} ms or more, longest {longest} ms")
    fail_ms = freeze_fail_ms(limit)
    if count > 0 and longest < fail_ms:
        print(f"freeze check: longest {longest} ms is under this run's limit of {fail_ms} ms (shared runner): not a failure")
    elif count > 0:
        freezes = [l.strip() for l in text.splitlines() if "[counted]" in l]
        fail(f"{count} UI freeze(s) of {fail_ms} ms or more outside the loading scene (longest {longest} ms): "
             + " | ".join(freezes[:5]))


# What a scenario's journal may cost (kit session_log: the "journal cost" Debug
# line, written at exit when the journal takes Debug). Measured at Verbose in
# developer mode, then about 4 times the figure for lines and 6 times for
# writes: a change that logs far more, or writes the SD card far more often,
# fails here instead of on a console. A scenario without Debug is not checked.
JOURNAL_BUDGET = {"devbuild": (4000, 400)}   # scenario: (lines, writes)
JOURNAL_OVER_16_MS = 5                       # writes longer than a frame; a runner's disk may stall now and then


def check_journal_cost():
    """Fails when the journal's last "journal cost" line is over the scenario's budget."""
    budget = JOURNAL_BUDGET.get(SCENARIO or "smoke")
    if not budget:
        return
    sessions = glob.glob(os.path.join(logs_dir, "sessions", "session_*.txt"))
    text = open(max(sessions), errors="replace").read() if sessions else ""
    m = re.findall(r"journal cost: (\d+) lines .*? (\d+) bytes in (\d+) writes \(total [\d.]+ ms, longest ([\d.]+) ms, (\d+) over 16 ms\)", text)
    if not m:
        fail("the journal has no 'journal cost' line (is the level Debug or Verbose, and did the app exit by itself?)")
    lines, size, writes, longest, over = int(m[-1][0]), int(m[-1][1]), int(m[-1][2]), float(m[-1][3]), int(m[-1][4])
    print(f"journal cost: {lines} lines, {size} bytes, {writes} writes, longest {longest} ms, {over} over 16 ms "
          f"(budget {budget[0]} lines, {budget[1]} writes, {JOURNAL_OVER_16_MS} over 16 ms)")
    if lines > budget[0]:
        fail(f"the journal took {lines} lines, over the budget of {budget[0]}")
    if writes > budget[1]:
        fail(f"the journal wrote the SD card {writes} times, over the budget of {budget[1]}")
    if over > JOURNAL_OVER_16_MS:
        fail(f"{over} journal writes took more than 16 ms (budget {JOURNAL_OVER_16_MS})")


def check_nothing_left():
    """Fails when the app left a task running as it closed: on the console, a
    thread that outlives PlayGuard opened from its HOME menu icon crashes there."""
    left = [l.strip() for l in open(os.path.join(OUT, "app.log"), errors="replace") if "background task(s) still running" in l]
    if left:
        fail("a task went on after the app was asked to close: " + left[-1])


def finish(check=None):
    """Stops the app, which must close cleanly, then runs `check` (on its
    complete log)."""
    try:
        os.killpg(proc.pid, signal.SIGTERM)
    except ProcessLookupError:
        pass   # it closed by itself (a hand-over to another homebrew)
    check_exit()
    if check:
        check()
    check_nothing_left()
    check_freezes()
    check_journal_cost()
    contact_sheet()
    print("desktop smoke test passed:", OUT)
    sys.exit(0)


def contact_sheet():
    """Every screen of the run on one image, contact-sheet.png, each under its
    name: a whole scenario can be looked over at a glance (CI keeps it with
    the screenshots). Not a screen: library/boreale-kit/tools/visual_check.py only reads the
    names of the references."""
    shots = sorted(p for p in glob.glob(os.path.join(OUT, "*.png")) if not p.endswith("contact-sheet.png"))
    if not shots:
        return
    subprocess.run(IM + ["montage", "-label", "%t", "-background", "#1f1f1f", "-fill", "white",
                         "-tile", "4x", "-geometry", "320x180+6+6"] + shots + [os.path.join(OUT, "contact-sheet.png")],
                   env=env, capture_output=True)


if GATE:
    shot("01_gate")            # a release supports the firmware: its cell has the focus
    key("Down")                # Continue in read-only mode
    key("Return")
    shot("02_read_only")       # title "PlayGuard" and the read-only icon
    key("Down", steps("dashboard", "play_timer"))   # the read-only note, no limit editors
    key("Right")
    shot("03_play_timer_read_only")
    key("Left")
    # About: seven presses of Y on Version (its first cell) turn the developer mode on.
    key("Down", steps("play_timer", "about"))
    key("Right")
    key("y", 7)
    shot("04_dev_enabled")
    go_to("Developer")         # its line is there only with developer mode
    shot("04b_about_help_dev")
    key("Return")
    shot("05_dev_top")         # the modes, the system, the reports
    key_to_end("Down", hold=0.15) # down to its last cell
    shot("05_dev_tools")
    # Run the migrations again (its last cell), two of the five chosen: a
    # diagnostic report saved in the logs/ layout before its subfolders, left
    # there while PlayGuard runs, goes to logs/reports/ (then away: the
    # cleanup below counts its files).
    old_report = os.path.join(logs_dir, "20261009_141203.txt")
    with open(old_report, "w") as f:
        f.write("smoke test\n")
    key("Return")
    shot("05b_migrations")     # a line per migration, all checked, then "Run the 6 chosen"
    key("Return")              # the data folder unchecked: the list again, on it
    shot("05c_migrations_two") # "Run the 5 chosen"
    key("Down", 2)             # the system's folder unchecked too
    key("Return")
    key("Down")                # the shared icons too
    key("Return")
    key("Down")                # and the identifiers in the logs
    key("Return")
    key("Down")                # and the Boreale folders
    key("Return")
    key("Up", 5)               # the data folder checked again
    key("Return")
    key("Down", 6)             # Run the 2 chosen (the data folder and the logs' subfolders)
    key("Return")
    shot("05d_migrations_confirm")   # the migrations chosen, Run
    key("Right")               # Run
    key("Return")
    shot("05e_migrations_done")
    key("Return")              # OK
    moved_report = os.path.join(logs_dir, "reports", "report_20261009_141203.txt")
    if os.path.exists(old_report) or not os.path.exists(moved_report):
        fail("Run the migrations again did not move " + old_report)
    os.remove(moved_report)
    log.flush()
    if "dev tools: migrations run again: 2 step(s), 1 entries moved" not in open(os.path.join(OUT, "app.log"), errors="replace").read():
        fail("no migrations line in the log; messages: " + repr(messages()))
    # Turning a developer switch off asks first; B keeps it on (the end of
    # the scenario checks developer mode was saved on).
    key("Up", 14)              # past the firmware cells, the measures, the cleanup cells, the reports' ones and Install another build: Read-only mode
    key("Return")
    shot("06a_read_only_off")  # untested firmware: the "own risk" warning
    key("Escape")
    key("Up")                  # Developer mode
    key("Return")
    shot("06b_dev_mode_off")
    key("Escape")
    key("Down", 3)             # Read-only, Install another build: Show the diagnostic report
    key("Return")
    shot("06_dev_report")
    key("Escape")
    time.sleep(0.6)            # the Developer screen back, its focus restored
    key("Down", 8)             # the two cleanup cells, the measures (five), Console self-test
    key("Return")
    time.sleep(1)
    shot("06_self_test")       # the console, the forwarders, the homebrew menu: each checked; the report written
    self_test = os.path.join(run_dir, "playguard_data", "self-test.md")
    if not os.path.exists(self_test) or not open(self_test).read().startswith("## PlayGuard console self-test"):
        fail("the self-test's report was not written in " + self_test)
    key("Return")              # OK
    key("Down")                # Compare the play-timer block: none saved yet
    key("Return")
    shot("06_dev_block")
    key("Right")               # Save the reference (read-only mode only writes to the SD card)
    key("Return")
    # A dialog's button runs once the dialog has gone (Aurore's Dialog::dismiss
    # calls it when its closing animation ends), which the press's pause()
    # does not wait for: under slow frames the file was not there yet. Wait for
    # the reference itself, not for a fixed time.
    wait_until("the play-timer block reference", lambda: os.path.exists(block_ref), 10)
    time.sleep(4.5)            # its toast gone: the next screens are references
    # The cleanup tools, just above the report (read-only mode allows them:
    # nothing on the console changes): a confirmation, then a result screen.
    # The log files go but the upload links and the block reference just saved;
    # the cache's files go, its folder stays.
    key("Up", 7)               # the self-test, the measures (five; boreale-kit's order): Delete the log files
    key("Return")
    shot("06c_clear_logs")     # how many files, what goes, what stays; Delete in red
    key("Right")               # Delete
    key("Return")
    shot("06d_clear_logs_done")
    key("Return")              # OK
    if any(os.path.exists(p) for p in old_logs):
        fail("Delete the log files left " + repr([p for p in old_logs if os.path.exists(p)]))
    if not os.path.exists(uploads) or not os.path.exists(block_ref):
        fail("Delete the log files removed an upload link or the block reference")
    key("Up")                  # Clear the cache
    key("Return")
    shot("06e_clear_cache")
    key("Right")               # Delete
    key("Return")
    shot("06f_clear_cache_done")
    key("Return")              # OK
    if os.path.exists(stale_cache) or not os.path.isdir(cache_dir):
        fail("Clear the cache left " + stale_cache + " or removed the folder")
    log.flush()
    app_log = open(os.path.join(OUT, "app.log"), errors="replace").read()
    if "cleanup (clear cache)" not in app_log or "cleanup (clear logs)" not in app_log:
        fail("no cleanup line in the log; messages: " + repr(messages()))
    key("Down", 10)            # the log files, the measures, the self-test, the block, the firmware screen: Forget the firmware choice
    key("Return")
    shot("06g_forget")
    key("Right")               # Forget
    key("Return")
    if not any("firmware choice will be asked again" in m for m in messages()):
        fail("Forget the firmware choice did not say so; messages: " + repr(messages()))
    key("Up")                  # Show the firmware screen again
    key("Return")
    shot("07_gate_again")
    key("Return")              # Update (it has the focus): how? (none chosen yet)
    shot("07b_update_method")  # In PlayGuard first, recommended
    key("Down")                # Automatic (sphaira, else the App Store)
    key("Return")
    shot("08_open_store")      # open sphaira?
    key("Right")               # Open sphaira: PlayGuard hands over to hbloader and quits
    key("Return")
    for _ in range(20):
        if not alive():
            break
        time.sleep(0.5)
    else:
        fail("still running after handing over to sphaira")
    log.flush()
    if "next load: sdmc:/switch/sphaira/sphaira.nro" not in open(os.path.join(OUT, "app.log"), errors="replace").read():
        fail("sphaira was not set as the next homebrew")
    try:
        cfg = json.load(open(config_file))
    except (OSError, ValueError) as e:
        fail(f"no config saved: {e}")
    if not os.path.exists(developer_file) or json.load(open(developer_file)).get("on") is not True or "dev_mode" in cfg:
        fail("developer mode was not saved for every Boréale app in " + developer_file)
    if cfg.get("fw_gate_choice"):
        fail("a firmware choice was remembered without the box ticked")
    finish()
if DEVBUILD:
    # About: seven presses of Y on Version turn the developer mode on.
    key("Down", steps("dashboard", "about"))
    key("Right")
    key("y", 7)
    go_to("Developer")
    key("Return")
    key_to_end("Down", hold=0.15) # down to its last cell (Run the migrations again)
    key("Up", 12)              # the firmware cells, the measures, the reports' cells, up to Install another build (under the modes)
    key("Return")              # signed out, the releases and "Sign in"
    time.sleep(1)              # once fetched (the simulated GitHub takes 0.6 s an answer)
    shot("01_dev_builds_signed_out")
    key("Down", 2)             # past the two releases, to Sign in to GitHub
    key("Return")
    shot("02_github_code")     # the code and its QR code (the simulated GitHub approves at once)
    time.sleep(4)
    if not os.path.exists(github_file) or not json.load(open(github_file)).get("token"):
        fail("no GitHub token saved in " + github_file)
    shot("03_dev_builds")      # the same screen filled: the tabs, the release, how old the list is
    key("Up")                  # the tabs
    key("Right")               # main
    key("Return")
    shot("03a_dev_builds_main")   # main's commits: their subjects, kind of change, scope, pull request, checks
    key("Up")
    key("Left")                # back to the releases' tab, as the rest of the run expects
    key("Return")
    cache_file = os.path.join(run_dir, "playguard_data", "cache", "dev_builds.json")
    if not os.path.exists(cache_file) or len(json.load(open(cache_file))["builds"]) != 5:
        fail("the list was not kept in " + cache_file)
    def fetches():
        log.flush()
        return open(os.path.join(OUT, "app.log"), errors="replace").read().count("dev builds: fetching the list")
    fetched = fetches()
    key("Escape")              # closed, then opened again: the list kept is shown at once
    key("Return")              # on the release's tab, its build focused
    key("Up")                  # the tabs
    key("Right", 2)            # Pull requests (the keyboard has no L / R)
    key("Return")
    shot("03b_dev_builds_kept")  # the pull requests' tab, by number
    key("Return")              # A on that tab, shown: the other order
    key("Return")              # and back
    if messages()[-2:] != ["newest build first", "by number"]:
        fail("A on the pull requests' tab did not sort them: %s" % messages()[-2:])
    if fetches() != fetched:
        fail("a list fetched a moment ago was fetched again")
    key("Down")                # the pull request
    button_x()                 # Refresh
    shot("03c_dev_builds_loading")   # the bar over the list kept, while it is fetched again (2.4 s)
    time.sleep(3)
    if fetches() != fetched + 1:
        fail("X did not fetch the list again")
    key("Down")                # back to the controller after the mouse (nothing below the pull request)
    key("Return")              # the pull request, still focused (the screen updated in place)
    shot("04_dev_build_details")   # its date, checks, size, description, and Install
    key("Down", 3)             # below the buttons: the description, half a screen a press
    shot("04b_dev_build_description")   # GitHub's Markdown: headings, lists, tasks, an alert, code, a table
    key("Up", 3)               # back up to the buttons
    key("Left")                # Install
    key("Return")              # Install (focused)
    time.sleep(0.7)
    shot("05_dev_build_downloading")   # the progress bar and Cancel (the simulated download takes 4 s)
    key("Escape")              # B: cancelled; the download stops, nothing is replaced
    time.sleep(2.5)
    if not alive():
        fail("cancelling the download ended the app")
    if "Download cancelled." not in messages():
        fail("no word that the download was cancelled")
    if open(installed_nro, "rb").read() != b"the build before":
        fail("a cancelled download replaced " + installed_nro)
    key("Return")              # Install again (still focused on the build's page)
    for _ in range(20):
        if not alive():
            break
        time.sleep(0.5)
    else:
        fail("still running after installing the build")
    log.flush()
    if "next load: sdmc:" not in open(os.path.join(OUT, "app.log"), errors="replace").read():
        fail("the new build was not set as the next homebrew")
    if open(installed_nro, "rb").read() != pr_content:
        fail("the pull request's build did not replace " + installed_nro)
    # The build replaced is kept, its start checked (action/rollback_flow).
    if not os.path.exists(installed_nro + ".previous") or open(installed_nro + ".previous", "rb").read() != b"the build before":
        fail("the build replaced was not kept as " + installed_nro + ".previous")
    check = os.path.join(run_dir, "playguard_data", "boot_check.json")
    if not os.path.exists(check) or json.load(open(check)).get("starts") != 0:
        fail("the next start of the build installed is not checked")
    for leftover in (".old", ".new", ".new.zip", ".new.zip.part", ".new.zip.part.json"):
        if os.path.exists(installed_nro + leftover):
            fail("a %s file was left next to %s" % (leftover, installed_nro))
    finish()
if UPDATE:
    for _ in range(20):
        if logged("update: offering 1.1.0"):
            break
        time.sleep(0.5)
    else:
        fail("no update screen at start-up")
    shot("01_update_offer")    # 1.1.0, its date and notes; Update focused
    key("Down", 2)             # Later
    key("Return")
    shot("02_update_later")    # 1 day, 1 week, 30 days
    go_to("1 week")
    key("Return")
    time.sleep(1)
    cfg = json.load(open(config_file))
    # The simulated console date is 2026-10-08.
    if cfg.get("update_snooze_version") != "1.1.0" or cfg.get("update_snooze_until") != "2026-10-15":
        fail("Later › 1 week was not saved: " + repr({k: v for k, v in cfg.items() if k.startswith("update")}))
    # Help and about › Updates › Check for updates shows it again, postponed or not.
    key("Down", steps("dashboard", "about"))
    key("Right")
    open_prefs("Updates")      # its first line, Check for updates
    shot("02b_updates")
    key("Return")
    time.sleep(2)
    if sum("update: offering 1.1.0" in l for l in open(os.path.join(OUT, "app.log"), errors="replace")) < 2:
        fail("Check for updates did not show the update screen")
    key("Return")              # Update: how? (none chosen yet)
    shot("03_update_method")   # In PlayGuard (recommended) first
    key("Return")              # In PlayGuard
    shot("04_update_confirm")  # downloads, checks, replaces, restarts
    key("Right")               # Update
    key("Return")
    for _ in range(20):
        if not alive():
            break
        time.sleep(0.5)
    else:
        fail("still running after updating in place")
    log.flush()
    if "next load: sdmc:/switch/boreale/playguard.nro" not in open(os.path.join(OUT, "app.log"), errors="replace").read():
        fail("the new version was not set as the next homebrew")
    if open(installed_nro, "rb").read() != release_content:
        fail("the release did not replace " + installed_nro)
    if json.load(open(config_file)).get("update_via") != "inplace":
        fail("the way to update was not saved")
    finish()
if PACKKEEP:
    def kept():
        try:
            return open(PRESERVE, newline="").read()
        except OSError:
            return None
    ours = "".join(line + "\r\n" for line in ("/config/boreale", "/switch/boreale",
                                               "/atmosphere/contents/4200000000504741"))
    # At start-up: its lines after the user's, which stays as it was.
    wait_until("PlayGuard's lines in preserve.txt", lambda: kept() == PRESERVE_THEIRS + ours)
    note = json.load(open(os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "pack-keep.json")))
    if note.get("schema") != 1 or sorted(note.get("lines", {})) != sorted(ours.split()) or any(
            apps != ["playguard"] for apps in note["lines"].values()):
        fail("pack-keep.json does not say which lines are PlayGuard's: " + repr(note))
    key("Down", steps("dashboard", "about"))
    key("Right")
    open_prefs("Updates")
    go_to("Stay in place when a pack is installed")
    shot("01_updates")         # the line, on, under Check for updates every day
    zl()
    shot("02_help")            # what it does, in practice, its limits
    key("Return")              # OK
    key("Return")              # off: its lines go, the user's stays
    wait_until("only the user's line left in preserve.txt", lambda: kept() == PRESERVE_THEIRS)
    time.sleep(1)
    if json.load(open(config_file)).get("pack_keep") is not False:
        fail("Stay in place when a pack is installed, off, was not saved")
    shot("03_off")
    key("Return")              # on again
    wait_until("PlayGuard's lines back in preserve.txt", lambda: kept() == PRESERVE_THEIRS + ours)
    finish()
if ERRORS:
    shot("01_limit_reached")   # Today: today's limit reached
    key("Down", 2)             # Play timer: the state line says the limit is reached
    key("Right")               # the line marked to do (Network clock)
    go_to("Per-day limits", "Up")
    key("Return")              # their own screen, on the week
    go_to("Same limit every day")
    key("Return")
    shot("02_picker")          # today's limit is selected
    key("Up")                  # another one
    key("Return")
    go_to("Save these limits")
    key("Return")
    shot("03_gate")            # the change needs the temporary unlock
    key("Right")               # Unlock and apply
    key("Return")
    shot("04_unlock_failed")   # a dialog, not a toast
    key("Return")              # OK
    key("Escape")              # nothing was written: asks before leaving
    key("Left")                # Leave without saving (Save has the focus)
    key("Return")
    go_to("Network clock")
    key("Return")              # its own screen
    shot("05_clock_autosync_off")
    # No time server answers: measuring offers the console clock instead,
    # behind the same confirmation as a measured time.
    history_file = os.path.join(nand_dir, "history.json")
    def clock_entries():
        try:
            return [e for e in json.load(open(history_file)).get("entries", []) if e.get("kind") == "clock"]
        except (OSError, ValueError):
            return []
    clock_before = len(clock_entries())
    key("Down", 4)             # past Region, Server, Enter a server name: Measure
    key("Return")
    time.sleep(1)
    shot("06_clock_offline")   # the result's dialog: "No server answered", the console clock offered
    key("Right")               # Use the console clock
    key("Return")
    shot("07_clock_copy_confirm")
    key("Right")               # Set the clock
    key("Return")
    shot("08_clock_copied")
    key("Return")              # OK

    def told_unlock_failed():
        if not any(t.startswith("Could not unlock parental controls") for t in messages()):
            fail("no 'could not unlock' dialog; messages: " + repr(messages()))
        if len(clock_entries()) != clock_before + 1:
            fail("the network clock was not set to the console clock (no history entry)")
    finish(told_unlock_failed)
if SYNC:
    BASE = f"boreale/{SYNC_ID}"
    MOD = f"{BASE}/playguard"   # PlayGuard's module; the device's topics are under BASE

    def mqtt_get(topic, timeout=3):
        """The retained message on `topic`, or None."""
        r = subprocess.run(["mosquitto_sub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", topic, "-C", "1",
                            "-W", str(timeout)], capture_output=True, text=True)
        return r.stdout.rstrip("\n") if r.returncode == 0 and r.stdout.strip() else None

    def mqtt_pub(topic, payload, retain=True):
        subprocess.run(["mosquitto_pub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", topic, "-m", payload]
                       + (["-r"] if retain else []), check=True)

    def wait_for(what, check, timeout=30, running=True):
        end = time.time() + timeout
        while time.time() < end:
            value = check()
            if value:
                return value
            if running and not alive():
                fail(f"app exited while waiting for {what}")
            time.sleep(0.5)
        fail(f"no {what} after {timeout} s")

    def watch(topic, name):
        """Every message on `topic` from now on, one per line, in OUT/<name>."""
        path = os.path.join(OUT, name)
        p = subprocess.Popen(["mosquitto_sub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-v", "-t", topic],
                             stdout=open(path, "w"), stderr=subprocess.STDOUT)
        atexit.register(p.terminate)
        time.sleep(0.5)
        return lambda: [l for l in open(path, errors="replace").read().splitlines() if l.strip()]

    def doc(topic):
        text = mqtt_get(topic)
        try:
            return json.loads(text) if text else None
        except ValueError:
            fail(f"{topic} is not JSON: {text[:200]}")

    wait_for("availability online", lambda: mqtt_get(f"{BASE}/availability") == "online")
    caps = wait_for("the capabilities", lambda: doc(f"{BASE}/capabilities"))
    # Every homebrew's shared bell, PlayGuard's own in it (written at start-up).
    shared = wait_for("the shared bell on the broker",
                      lambda: (d := doc(f"{BASE}/notices")) and any(h.get("module") == "playguard" for h in d.get("homebrews", [])) and d)
    if shared.get("schema") != 1 or "todo" not in shared or "error" not in shared:
        fail(f"the shared bell's document: {shared}")
    if caps.get("platform") != "switch" or caps.get("modules", {}).get("playguard", {}).get("schema") != 1:
        fail(f"capabilities: {caps}")
    # The tree an earlier version left (seeded before PlayGuard started), cleared.
    for topic in OLD_TREE:
        wait_for(f"{topic} cleared", lambda topic=topic: mqtt_get(topic, 1) is None, 20)
    # Then written again as schema 3, without legacy_prefix: nothing of the
    # old left in sync.conf.
    wait_for("sync.conf written as schema 3, without legacy_prefix",
             lambda: "schema=3\n" in open(sync_conf).read() and "legacy_prefix" not in open(sync_conf).read()
             and "\nhost=" not in open(sync_conf).read(), 10)
    if f"\nport={mqtt_port}\n" not in open(link_conf).read():
        fail("link.conf does not hold the broker's settings")
    wait_for("PlayGuard in the Boréale homebrews' registry",
             lambda: os.path.exists(app_conf) and "name=PlayGuard\n" in open(app_conf).read(), 10)
    bell = wait_for("PlayGuard's bell for the other Boréale homebrews",
                    lambda: os.path.exists(bell_file) and json.load(open(bell_file)), 10)
    if bell.get("schema") != 1 or bell.get("module") != "playguard" or not isinstance(bell.get("notices"), list):
        fail(f"the shared bell's file: {bell}")
    # The version the client spoke, as Mosquitto logs it: "as pg-<id>-app (p5, …"
    # (its own numbering: p2 is 3.1.1, p5 is 5.0).
    level = "p2" if MQTT311 else "p5"
    broker_log = open(os.path.join(OUT, "mosquitto.log"), errors="replace").read()
    if f"as pg-{SYNC_ID}-app ({level}," not in broker_log:
        fail(f"the client did not connect with {level}: {broker_log[-600:]}")
    discovery = wait_for("discovery", lambda: doc(f"homeassistant/device/boreale_{SYNC_ID}/config"))
    if "playguard_limit_mon" not in discovery.get("cmps", {}) or discovery["dev"]["name"] != "Smoke":
        fail("the discovery lacks the timer entities or the console's name")
    # The device is the console as Nintendo names it (the simulated OLED).
    dev = discovery["dev"]
    if dev.get("mf") != "Nintendo" or dev.get("mdl_id") != "HEG-001" or "OLED" not in dev.get("mdl", ""):
        fail(f"unexpected device: {dev}")
    state = wait_for("state", lambda: doc(f"{MOD}/state"))
    # PlayGuard publishing: it is what the console is doing.
    if state.get("activity_today", {}).get("now") != "playguard":
        fail(f"the state's now: {state.get('activity_today')}")
    if state.get("source") != "app" or state.get("local_date") != "2026-10-08":
        fail(f"unexpected state: {json.dumps(state)[:300]}")
    wait_for("today's activity", lambda: doc(f"{MOD}/activity"))
    wait_for("names", lambda: doc(f"{MOD}/names"))
    # The console itself (the simulated OLED on Wi-Fi), its entities in the
    # discovery; the serial number only with publish_serial (sync-311).
    system = wait_for("the system document", lambda: doc(f"{BASE}/system"))
    hw, power = system.get("hardware", {}), system.get("power", {})
    # sync-311 leaves the network unpublished: null, its entities removed.
    want_ssid = None if MQTT311 else "Maison"
    if MQTT311 and discovery["cmps"].get("playguard_ip_address") != {"p": "sensor"}:
        fail(f"the network's entities are still offered: {discovery['cmps'].get('playguard_ip_address')}")
    if state.get("link", {}).get("publishes", {}).get("network") is not (not MQTT311):
        fail(f"the state does not say what is published: {state.get('link')}")
    if hw.get("model") != "oled" or power.get("battery_pct") != 87 or system.get("network", {}).get("ssid") != want_ssid \
            or (system.get("storage", {}).get("sd") or {}).get("free_mb") is None \
            or not system.get("versions", {}).get("firmware") or not system.get("boot_ts"):
        fail(f"unexpected system document: {json.dumps(system)[:400]}")
    want_serial = "XAW10000000001" if MQTT311 else None
    if hw.get("serial") != want_serial:
        fail(f"the serial number is {hw.get('serial')!r}, not {want_serial!r}")
    if "/system" not in discovery["cmps"].get("playguard_battery", {}).get("stat_t", ""):
        fail("the discovery lacks the console's own entities")
    games = wait_for("the games document", lambda: doc(f"{MOD}/games"))
    if not games.get("games") or games.get("total_min") is None:
        fail(f"unexpected games document: {json.dumps(games)[:400]}")

    def icons():
        """The retained icons: topic -> bytes (a cleared one is not there)."""
        r = subprocess.run(["mosquitto_sub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", f"{BASE}/icon/+",
                            "-F", "%t %l", "-W", "2"], capture_output=True, text=True)
        return {t: int(n) for t, n in (l.split() for l in r.stdout.splitlines() if l.strip())}

    # Every game installed or played: its icon, the control data's JPEG,
    # retained, over a connection of their own; icons.txt says what was sent.
    shown = wait_for("the games' icons", icons, 30)
    first = sorted(shown)[0]
    icon = subprocess.run(["mosquitto_sub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", first, "-C", "1", "-N",
                           "-W", "3"], capture_output=True).stdout
    # (the control data's JPEG on a console; the simulator's made-up games have PNG ones)
    if not icon.startswith((b"\xff\xd8", b"\x89PNG")) or len(shown) > 512 or first.rsplit("/", 1)[1] != first.rsplit("/", 1)[1].upper():
        fail(f"unexpected icons: {shown}, {first}: {icon[:8]!r}")
    if f"as pg-{SYNC_ID}-icons" not in open(os.path.join(OUT, "mosquitto.log"), errors="replace").read():
        fail("the icons did not come over their own connection")
    # Only games go to the broker: the homebrews played this week
    # (PLAYGUARD_SIM_HOMEBREW) by neither their ID nor their name, their time
    # as one total (homebrew_min), which the totals still count.
    homebrew_ids = ("050537E2542E2000", "052EB87E6426D000")
    week = wait_for("the week", lambda: doc(f"{MOD}/week"))
    if week.get("homebrew_min") != [0, 0, 0, 0, 20, 10, 0]:
        fail(f"the week's homebrew time: {week.get('homebrew_min')}")
    days = {}
    for d in week.get("days", [])[:-1]:
        days[d] = wait_for(f"the finished day {d}", lambda d=d: doc(f"{MOD}/activity/{d}"))
    two_days_ago = days[week["days"][4]]
    if two_days_ago.get("homebrew_min") != 20 or \
            two_days_ago.get("total_s") != sum(a["s"] for a in two_days_ago["per_app"]) + two_days_ago.get("homebrew_s", -1):
        fail(f"a finished day's homebrew time: {json.dumps(two_days_ago)[:300]}")
    # Each account's time: Alice's week has sphaira's 20 minutes of two days
    # ago, that day as published before does not; Leo's is his own.
    alice, leo = ("%016X%016X" % (n, n) for n in (1, 2))
    in_week = {a["uid"]: a["min"] for a in week.get("accounts", [])}
    in_day = {a["uid"]: a["s"] for a in two_days_ago.get("per_account") or []}
    if set(in_week) != {alice, leo} or set(in_day) != {alice, leo} \
            or in_week[alice][4] != (in_day[alice] + 20 * 60) // 60 or in_week[leo][4] != in_day[leo] // 60:
        fail(f"the time per account: week {in_week}, two days ago {in_day}")
    wait_for("the day the owners count from", lambda: json.load(open(owners_json, encoding="utf-8")).get("since") == "2026-10-08", 10)
    owned = {t: e["account"] for t, e in json.load(open(owners_json, encoding="utf-8"))["titles"].items()}
    if owned != {"050537E2542E2000": alice}:
        fail(f"a deleted account still has a homebrew: {owned}")
    games_doc = doc(f"{MOD}/games")
    if games_doc.get("homebrew_min") != 340 or "forwarders" not in games_doc or not isinstance(games_doc.get("homebrews"), int):
        fail(f"the games document's homebrews: {json.dumps(games_doc)[:300]}")
    for topic in ("names", "games", "week", "activity", "state") + tuple(f"activity/{d}" for d in days):
        text = mqtt_get(f"{MOD}/{topic}") or ""
        if any(h in text.upper() for h in homebrew_ids) or "sphaira" in text:
            fail(f"a homebrew on {topic}: {text[:300]}")
    # Sky Kingdom: installed, never played.
    wait_for("an installed game's icon", lambda: f"{BASE}/icon/0100A1B2C3D4A000" in icons(), 30)
    if any(t.endswith(h) for t in icons() for h in homebrew_ids):
        fail("a homebrew's icon on the broker")
    wait_for("icons.txt", lambda: os.path.exists(icons_txt) and first.rsplit("/", 1)[1] in open(icons_txt).read(), 10)

    # One id for the whole console: the documents, the icons and the system
    # document agree, the former one is said and link.conf keeps it.
    identity = system.get("identity", {})
    want_identity = ("stored", None) if MQTT311 else ("nand", FORMER_ID)
    if (identity.get("id_source"), identity.get("former_id")) != want_identity:
        fail(f"the system document's identity: {identity}, not {want_identity}")
    if f"\nconsole_id={SYNC_ID if MQTT311 else FORMER_ID}\n" not in open(link_conf).read():
        fail("link.conf's console id was rewritten")
    if not MQTT311:
        for topic in FORMER_TREE:
            wait_for(f"{topic} cleared", lambda topic=topic: mqtt_get(topic, 1) is None, 20)
        for topic in FORMER_KEPT:
            if mqtt_get(topic, 1) is None:
                fail(f"{topic} was cleared: Home Assistant's entry or another homebrew's")
        if f"pg-{FORMER_ID}-" in open(os.path.join(OUT, "mosquitto.log"), errors="replace").read():
            fail("PlayGuard connected under the former id")
        wait_for("icons.txt under the new id", lambda: f"target={icons_target(mqtt_port, SYNC_ID)}\n" in open(icons_txt).read()
                 and f"former={icons_target(mqtt_port, FORMER_ID)}\n" in open(icons_txt).read(), 10)

    events = watch(f"{MOD}/event", "events.txt")
    discoveries = watch(f"homeassistant/device/boreale_{SYNC_ID}/config", "discoveries.txt")

    # A limit order: applied, answered, cleared, and the state follows.
    mqtt_pub(f"{MOD}/limit_uniform/set", "90")
    wait_for("the order's event", lambda: any('"command_applied"' in e and '"limit_uniform"' in e for e in events()))
    wait_for("the order cleared", lambda: mqtt_get(f"{MOD}/limit_uniform/set", 1) is None)
    wait_for("the new limits in the state",
             lambda: (doc(f"{MOD}/state") or {}).get("timer", {}).get("limits_min") == [90] * 7)
    # Out of range: refused with the reason, cleared too.
    mqtt_pub(f"{MOD}/limit_mon/set", "5000")
    wait_for("the refusal", lambda: any('"command_rejected"' in e and '"out_of_range"' in e for e in events()))
    wait_for("the refused order cleared", lambda: mqtt_get(f"{MOD}/limit_mon/set", 1) is None)
    # Home Assistant restarted: the discovery again.
    before = len(discoveries())
    mqtt_pub("homeassistant/status", "online", retain=False)
    wait_for("the discovery again", lambda: len(discoveries()) > before)

    shot("01_overview")        # Today after the remote change (1 h 30 every day)
    key("Down", steps("dashboard", "connections"))
    key("Right")               # Home Assistant, the first line of Connections
    shot("02_connections")
    key("Return")
    shot("03_remote_access")   # the link online
    # The broker's settings are boreale-kit's screen (link.conf): the same host and port
    # the link runs on, and back to Home Assistant, on its line.
    go_to("Connection")
    key("Return")
    pause(KEY_BEFORE)          # the kit's screen opened: its first row has the focus
    if focused() != "Connect to the broker":
        fail(f"the broker's settings did not open (the focus on {focused()!r})")
    shot("03_broker")
    key("Escape")
    pause(KEY_BEFORE)
    if focused() != "Connection":
        fail(f"B did not come back to the line it came from (the focus on {focused()!r})")
    # Home Assistant integration: the two QR codes (Marketplace, add the console).
    go_to("Home Assistant integration")
    key("Return")
    wait_for("the Home Assistant links", lambda: logged("sync: Home Assistant integration links shown"), 10)
    shot("04_ha_links")
    key("Escape")
    # The integration says which version runs (retained): kept on the SD card,
    # its newer release found, and the same cell opens what changed since.
    mqtt_pub(f"{BASE}/integration", json.dumps({"schema": 1, "version": "0.1.0", "homeassistant": "2026.10.1"}))
    wait_for("the integration's newer release", lambda: logged("ha integration: 0.1.0 installed, 0.2.0 available"), 20)
    wait_for("the integration's document kept", lambda: os.path.exists(integration_json), 10)
    time.sleep(1.5)            # the cell's refresh (every second): "0.1.0 · 0.2.0 available"
    shot("05_ha_cell")
    key("Return")
    wait_for("the integration's update screen", lambda: logged("ha integration: update screen ("), 10)
    if logged("ha integration: update screen (0 lines"):
        fail("the update screen has no changes")
    shot("06_ha_update")
    key("Escape")
    # Orders received: what they may do; the play timer's line only while they do something.
    go_to("Orders received", "Up")
    key("Return")
    pause(KEY_BEFORE)
    shot("09_orders")
    key("Escape")
    # Advanced: the status in full, the journal, the id, the topics; the discovery's prefix
    # only while the console introduces itself.
    go_to("Advanced")
    key("Return")
    pause(KEY_BEFORE)
    shot("10_advanced")        # the integration is there: the discovery greyed
    go_to("Create the device in Home Assistant (MQTT discovery)")
    key("Return")
    wait_for("who decides on the discovery", lambda: logged("discovery: Home Assistant's integration decides"), 10)
    pause(KEY_BEFORE)
    shot("11_discovery_from_ha")
    key("Escape")
    # Journal: its own screen (not a dialog), the lines of the link's log. Its
    # times are the clock's, so the screen is not one of the references.
    go_to("Log", "Up")
    key("Return")
    wait_for("the journal screen", lambda: logged("journal: "), 10)
    if logged("journal: 0 of 0 lines"):
        fail("the journal has no line")
    time.sleep(0.5)
    shot("08_journal")
    key("Escape")
    key("Escape")              # Advanced, then the link's lines again
    # The integration removed: the document cleared, so is the file.
    mqtt_pub(f"{BASE}/integration", "")
    wait_for("the integration's document removed", lambda: not os.path.exists(integration_json), 10)
    # What is published: the games turned off, their document goes from the
    # broker and their entities from the discovery.
    # (its own screen, "Published data", opened from its line)
    go_to("Published data", "Up")
    shot("07_published_line")   # the line and its count
    key("Return")
    pause(KEY_BEFORE)
    shot("07_published")
    go_to("Games (the list, each one's play time)")
    key("Return")
    wait_for("publish_games saved off", lambda: "publish_games=0" in open(sync_conf).read(), 10)
    wait_for("the games document cleared", lambda: mqtt_get(f"{MOD}/games", 1) is None, 20)
    wait_for("the games' entities removed", lambda: (doc(f"homeassistant/device/boreale_{SYNC_ID}/config") or {})
             .get("cmps", {}).get("playguard_games_installed") == {"p": "sensor"}, 20)
    # The icons went with the games: each one cleared from the broker.
    wait_for("publish_icons saved off", lambda: "publish_icons=0" in open(sync_conf).read(), 10)
    shot("07_published_no_games")   # their icons' line gone with them
    wait_for("the icons cleared", lambda: not icons(), 20)
    key("Escape", 2)           # the link's lines, then Connections
    # Boréale agent: both checks on without agent.conf; the clock check turned
    # off is saved (the time server with it), then on again. Under the agent, on Components.
    agent_conf = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "agent.conf")

    def agent_conf_text():
        return open(agent_conf).read() if os.path.exists(agent_conf) else ""
    go_to("Components")
    key("Return")
    pause(KEY_BEFORE)
    go_to("Compare the clock with a time server once a day")
    shot("04_agent_checks")
    key("Return")
    wait_for("agent.conf: the clock check off", lambda: "check_clock=0\n" in agent_conf_text()
             and "check_versions=1\n" in agent_conf_text() and "ntp_server=pool.ntp.org\n" in agent_conf_text(), 10)
    shot("04_agent_clock_off")
    key("Return")
    wait_for("agent.conf: the clock check on again", lambda: "check_clock=1\n" in agent_conf_text(), 10)
    go_to("Time server", "Down")
    shot("04_agent_time_server")   # the server, PlayGuard's own
    # The same picker as the Clock tab (region, then server); the choice is PlayGuard's
    # own setting (config.json) and the agent's copy follows it.
    key("Return")
    pause(KEY_BEFORE)
    shot("04_agent_server_region")
    go_to("Europe", "Down")
    key("Return")
    pause(KEY_BEFORE)
    shot("04_agent_server_list")
    go_to("fr.pool.ntp.org", "Down")
    key("Return")
    wait_for("agent.conf: the server PlayGuard uses", lambda: "ntp_server=fr.pool.ntp.org\n" in agent_conf_text(), 10)
    go_to("Time server", "Down")
    shot("04_agent_server_chosen")

    def checked():
        try:
            entries = json.load(open(os.path.join(nand_dir, "history.json"))).get("entries", [])
        except (OSError, ValueError) as e:
            fail(f"no history written: {e}")
        if not any(e.get("kind") == "limits" and e.get("source") == "remote" for e in entries):
            fail("the remote change is not in the change history")
        if not any(m.startswith("Remote order done:") for m in messages()):
            fail("no toast for the remote order; messages: " + repr(messages()))
        wait_for("availability offline at exit", lambda: mqtt_get(f"{BASE}/availability") == "offline", 15, False)
    finish(checked)
def wait_log(what, text, timeout=30):
    end = time.time() + timeout
    while time.time() < end:
        if logged(text):
            return
        if not alive():
            fail(f"app exited while waiting for {what}")
        time.sleep(0.5)
    fail(f"no {what} after {timeout} s (no '{text}' in the log)")


def open_component(title):
    """From the first tab: Connections › Components › `title`."""
    key("Down", steps("dashboard", "connections"))
    key("Right")               # Home Assistant, the first line of Connections
    go_to("Components")
    shot("01_boreale")         # one line, what the components need under it
    key("Return")
    go_to(title)
    shot("02_components")
    key("Return")


if AGENT_UPDATE:
    wait_log("the old agent's refusal", "sim agent: Hello -> refused (old agent)")
    open_component("Boréale agent")
    shot("03_agent")           # the one on the SD card, the one PlayGuard carries, Update focused
    key("Return")              # Update
    # The new one in place, or, silent for 10 s, the old one back.
    if AGENT_ROLLBACK:
        wait_until("the old agent put back", lambda: open(os.path.join(OUT, "app.log"), errors="replace").read()
                   .count("sim agent: Hello -> refused (old agent)") >= 2, 40)
        time.sleep(1)
    else:
        wait_log("the end of the update", "toast: Agent main smoke00 is in place", 40)
    shot("04_after")
    nsp = open(os.path.join(AGENT_DIR, "exefs.nsp"), "rb").read()
    if nsp != (OLD_NSP if AGENT_ROLLBACK else NEW_NSP):
        fail(f"unexpected agent on the SD card after the update: {nsp!r}")
    if os.path.exists(os.path.join(AGENT_DIR, "exefs.nsp.bak")):
        fail("the backup was left behind")
    if not AGENT_ROLLBACK:
        if "version=9.9.9" not in open(os.path.join(AGENT_DIR, "version.txt")).read():
            fail("version.txt is not the new agent's")
        wait_log("the new agent's session", "sim agent: Hello -> accepted")

    def recorded():
        try:
            entries = json.load(open(os.path.join(nand_dir, "history.json"))).get("entries", [])
        except (OSError, ValueError) as e:
            fail(f"no history written: {e}")
        details = [e.get("detail", "") for e in entries if e.get("kind") == "module"]
        want = "update undone" if AGENT_ROLLBACK else "updated"
        if not any(want in d for d in details):
            fail(f"no '{want}' module entry in the history: {details}")
    finish(recorded)
if AGENT:
    wait_log("the agent's session", "sim agent: Hello -> accepted")
    wait_log("the state pushed", "sim agent: push 2 (")
    wait_log("today's activity pushed", "sim agent: push 3 (")
    wait_log("the names pushed", "sim agent: push 4 (")
    wait_log("the order answered", "sim agent: order 1 -> applied")
    if logged("sync: remote link started"):
        fail("PlayGuard started a session of its own next to the agent")
    if os.path.exists(agent_events):
        fail("the agent's events were not taken: " + agent_events)

    shot("01_overview")        # Today after the order (1 h 30 every day)
    key("Down", steps("dashboard", "connections"))
    key("Right")               # Home Assistant, the first line of Connections
    key("Return")
    shot("02_remote_access")   # online, through the agent
    # The saved profiles as the agent reads them (sync/profiles.txt): each
    # change goes to it while PlayGuard runs, not only at the next start. The
    # file is written for it at the next poll (poll_s=10).
    profile_dir = os.path.join(run_dir, "playguard_data", "profiles")
    profiles_txt = os.path.join(run_dir, "playguard_data", "sync", "profiles.txt")

    def save_profile(stem, name, days):
        os.makedirs(profile_dir, exist_ok=True)
        path = os.path.join(profile_dir, stem + ".json")
        json.dump({"schema": 1, "name": name, "days": days}, open(path + ".tmp", "w"))
        os.replace(path + ".tmp", path)

    def wait_profiles(what, want):
        lines = None
        for _ in range(40):
            if os.path.exists(profiles_txt):
                lines = [l for l in open(profiles_txt).read().splitlines() if not l.startswith("#")]
                if lines == want:
                    return
            time.sleep(0.5)
        fail(f"the agent's profiles after {what}: {lines}, not {want}")

    save_profile("Smoke week", "Smoke week", [60] * 7)
    wait_profiles("a profile added", ["60,60,60,60,60,60,60=Smoke week"])
    wait_log("the agent told of the new name", "sim agent: reload")
    save_profile("Smoke week", "Smoke week", [90, 45, 45, 45, 45, 45, None])
    wait_profiles("its minutes changed", ["90,45,45,45,45,45,65535=Smoke week"])
    os.remove(os.path.join(profile_dir, "Smoke week.json"))
    wait_profiles("its deletion", [])
    # Quit the way a user does (B twice on the sidebar): the session must end.
    key("Escape")
    key("Left")
    key("Escape", 2)
    for _ in range(20):
        if not alive():
            break
        time.sleep(0.5)
    else:
        fail("still running after B twice on the sidebar")

    def checked():
        try:
            entries = json.load(open(os.path.join(nand_dir, "history.json"))).get("entries", [])
        except (OSError, ValueError) as e:
            fail(f"no history written: {e}")
        if not any(e.get("kind") == "limits" and e.get("when") == "2026-10-08 12:00" and e.get("after", [0, 0])[1] == 45
                   for e in entries):
            fail(f"the agent's change is not in the history with its time: {entries}")
        if not any(e.get("kind") == "limits" and e.get("source") == "remote" and e.get("after") == [90] * 7
                   for e in entries):
            fail(f"the order handed over by the agent is not in the history: {entries}")
        rules = json.load(open(agent_rules))
        if rules.get("nominal") != [90] * 7 or rules.get("week_budget_min") != 5000:
            fail(f"the order's limits are not the week the parent set: {rules}")
        if not logged("sim agent: session closed"):
            fail("the session on the agent was not closed at exit")
    finish(checked)
if CLEARTEXT:
    wait_log("the agent's session", "sim agent: Hello -> accepted")
    key("Down", steps("dashboard", "connections"))
    key("Right")               # Home Assistant, the first line of Connections
    time.sleep(3)              # the broker's address judged
    shot("01_connections")     # "Not encrypted" on its line
    key("Return")
    time.sleep(2)
    shot("02_home_assistant")  # why, above the lines
    wait_log("the broker judged", "the broker without TLS is public")
    open(order_file, "w").write("limit_uniform=90")
    time.sleep(3)
    shot("03_order_asked")     # asked although the orders are set to "at once"
    key("Escape")
    time.sleep(1)
    key("Return")              # the broker's screen, the kit's
    time.sleep(2)
    shot("04_broker")
    go_to("Without encryption")
    key("Return")              # the warning: Refuse, selected, or Always
    time.sleep(1.5)
    shot("04b_broker_warning")
    key("Return")              # refused
    time.sleep(1)
    key("Escape")
    time.sleep(1)
    key("Escape")
    time.sleep(1)
    go_to("Linked consoles")
    key("Return")
    time.sleep(2)
    shot("05_linked")          # why they no longer synchronise
    key("Escape")
    time.sleep(1)
    go_to("Lantern servers")
    key("Return")
    time.sleep(1)
    key("Down")                # "Type its address", under "Find on this network"
    key("Return")
    time.sleep(1)
    for _ in range(8):         # "https://", already there
        key("BackSpace")
    pause(KEY_BEFORE)          # typed: ":" and "/" need their Shift
    subprocess.run(["xdotool", "type", "--delay", "60", "http://192.168.1.20:8080"], env=env)
    time.sleep(1)
    key("Return")
    time.sleep(2)
    shot("06_server_warning")  # Refuse, This time, Always for this server
    wait_log("the server's warning", "asking before a server is reached without encryption")
    key("Return")              # refused
    time.sleep(1)
    finish()
if LINKED:
    wait_log("the agent's session", "sim agent: Hello -> accepted")
    key("Down", steps("dashboard", "connections"))
    key("Right")               # Home Assistant, the first line of Connections
    go_to("Linked consoles")
    shot("01_connections")     # a request waits for an answer
    key("Return")
    time.sleep(1.5)
    shot("02_request")         # the Switch 2 asks, the other Switch was only seen
    key("Return")
    time.sleep(1)
    shot("03_answer")          # what accepting does, Accept and Refuse
    key("Return")              # Accept

    def group():
        try:
            return json.load(open(group_json))
        except (OSError, ValueError):
            return {}

    def member(console):
        return next((m.get("state") for m in group().get("members", []) if m.get("id") == console), None)

    wait_until("the link accepted in group.json", lambda: member("7b21c9d4") == "linked")
    if group().get("id") != "c0ffee01" or "quota_min" in group():
        fail(f"this console did not join the group of the one that asked: {group()}")
    try:
        rules = json.load(open(group_rules))
    except (OSError, ValueError) as e:
        fail(f"no rules.json for the agent to lower the day's limit: {e}")
    if not rules.get("active") or len(rules.get("nominal", [])) != 7:
        fail(f"rules.json is not on with the console's week: {rules}")
    wait_log("the agent told", "sim agent: reload")
    time.sleep(6)              # the toast (4 s, at times more) gone, the agent's files read again
    shot("04_linked")          # the week shared, 40 min of today played on the Switch 2
    people_json = os.path.join(nand_dir, "people.json")

    def persons():
        try:
            return json.load(open(people_json)).get("people", [])
        except (OSError, ValueError):
            return []

    go_to("Match accounts by name")
    key("Return")
    time.sleep(1)
    shot("04b_match_ask")       # Alice with Alice, the only shared name
    key("Right")               # Match (Cancel has the focus)
    key("Return")
    wait_until("the accounts matched in people.json", lambda: len([p for p in persons() if len(p["accounts"]) == 2]) == 1)
    time.sleep(4)
    go_to("Mia")
    shot("04c_matched")         # Alice matched; Léo and Mia alone
    key("Return")
    time.sleep(1)
    shot("04d_who")             # the same person as Léo, or on its own
    key("Return")              # the same person as Léo: matched by hand
    wait_until("Mia matched with Léo in people.json", lambda: len([p for p in persons() if len(p["accounts"]) == 2]) == 2)
    time.sleep(4)
    shot("04e_by_hand")
    go_to("Mia's Switch 2")    # Down from who plays: the history kept of the Switch 2
    shot("04g_history")
    key("Return")
    time.sleep(1)
    shot("04h_history_pick")   # Recent days, the default, ticked
    for _ in range(5):
        key("Down")            # Everything
    key("Return")

    def kept():
        try:
            return json.load(open(os.path.join(nand_dir, "group_history.json"))).get("consoles", [])
        except (OSError, ValueError):
            return []

    wait_until("the history choice in group_history.json", lambda: any(c.get("id") == "7b21c9d4" and c.get("mode") == "all" for c in kept()))
    time.sleep(4)
    shot("04i_history_all")    # everything asked, with the days held
    go_to("When the time is up")
    time.sleep(1)
    shot("04f_group_settings") # bedtime, time up and alarm, shared with the group
    go_to("Offline buffer")
    key("Return")
    time.sleep(1)
    shot("05_buffer")          # 15 min, the default, ticked
    key("Down")                # 30 min
    key("Return")
    wait_until("the offline buffer in group.json", lambda: group().get("offline_cap_min") == 30)
    go_to("Living room Switch", "Up")
    key("Return")
    time.sleep(1)
    shot("06_ask")             # it has to be accepted there too
    key("Right")               # Ask for the link (Cancel has the focus)
    key("Return")
    wait_until("the request in group.json", lambda: member("3e9a0f52") == "asked")
    time.sleep(2)
    shot("07_asked")           # waiting for its answer
    key("Escape")
    key("Left")
    key("Up", steps("activity", "connections"))
    key("Right")
    time.sleep(1.5)
    shot("07b_activity_here")  # this console's own figures, and the chip to see the group's
    key("Right", 3)            # past the accounts, to the chip
    key("Return")
    time.sleep(1)
    shot("07c_scope")          # this console, all of them, one console, one person
    key("Down")                # All linked consoles
    key("Return")
    time.sleep(2)
    shot("07d_group")          # the group's figures, each console's part said
    key("Down", 2)             # the cards: this console, then the Switch 2
    shot("07e_group_consoles")
    key("Down", 4)             # who played, then the games
    shot("07f_group_games")
    key("Return")
    time.sleep(1)
    shot("07g_group_game")     # how long on each console
    key("Return")
    time.sleep(1)
    key("Up", 4)
    key("Return")              # the Switch 2 alone
    time.sleep(1.5)
    shot("07h_one_console")
    key("Left")
    key("Down", steps("activity", "connections"))
    key("Up", steps("play_timer", "connections"))
    key("Right")
    time.sleep(1)
    shot("08_play_timer")      # the same settings on the linked consoles, and today's share
    go_to("Per-day limits", "Up")
    key("Return")
    time.sleep(1.2)
    shot("08b_per_day")        # the week says it applies to every linked console
    key("Escape")
    time.sleep(1)
    key("Left")
    key("Up", steps("dashboard", "play_timer"))
    key("Right")               # the first extra-time chip
    key("Return")
    time.sleep(1)
    shot("08c_extra_time")     # given to the group: today's shared limit, before and after
    key("Escape")              # nothing given
    time.sleep(1)

    def hand_order(spec):
        with open(order_file + ".tmp", "w") as f:
            f.write(spec)
        os.replace(order_file + ".tmp", order_file)

    hand_order("group_add_bonus_time_30=PRESS")
    wait_until("the order taken", lambda: not os.path.exists(order_file))
    time.sleep(1.5)
    shot("08d_group_order")    # an order for the group, under "ask": nothing done yet
    key("Right")               # Carry it out (Cancel has the focus)
    key("Return")
    wait_log("the group order accepted", "sim agent: order 2 -> applied")
    wait_until("the extra time in group.json", lambda: group().get("extra_min") == 30)
    time.sleep(4)
    hand_order("group_offline_cap=45")
    wait_until("the second order taken", lambda: not os.path.exists(order_file))
    time.sleep(1.5)
    shot("08e_group_buffer_order")
    key("Return")              # Cancel
    wait_log("the group order declined", "sim agent: order 3 -> not_confirmed")
    if group().get("offline_cap_min") != 30:
        fail(f"a declined order changed the offline buffer: {group()}")
    time.sleep(1)
    key("Left")
    key("Down", steps("dashboard", "play_timer"))
    key("Right")
    time.sleep(1)
    key("Left")
    key("Down", steps("play_timer", "connections"))
    key("Right")
    go_to("Linked consoles")
    key("Return")
    time.sleep(1.5)
    go_to("Mia's Switch 2")
    key("Return")
    time.sleep(1)
    shot("09_unlink")
    key("Right")               # Unlink (Cancel has the focus)
    key("Return")
    wait_until("the Switch 2 unlinked in group.json", lambda: member("7b21c9d4") in ("left", None))
    time.sleep(4)
    shot("10_unlinked")
    go_to("Leo's Switch Lite")  # one that says no
    key("Return")
    time.sleep(1)
    key("Right")               # Ask for the link (Cancel has the focus)
    key("Return")
    wait_log("the refusal", "sim agent: group: refused (5d4c3b2a)")
    if member("5d4c3b2a") is not None:
        fail(f"a refused request is still in group.json: {group()}")
    time.sleep(4)
    shot("11_refused")         # said on its line, to be asked again if wanted

    def checked():
        try:
            entries = json.load(open(os.path.join(nand_dir, "history.json"))).get("entries", [])
        except (OSError, ValueError) as e:
            fail(f"no history written: {e}")
        kinds = [e.get("kind") for e in entries]
        if kinds.count("group") != 8:
            fail(f"expected 8 group entries in the history (accepted, two matches, history, buffer, asked, unlinked, asked), got {kinds}")
        if any(a["console"] == "7b21c9d4" for p in persons() for a in p["accounts"]):
            fail(f"the accounts of the unlinked console are still in people.json: {persons()}")
        # A request still waits: the rules stay on for the day it is accepted.
        if not json.load(open(group_rules)).get("active"):
            fail("rules.json was turned off while a request still waits")
    finish(checked)
if MODULES:
    open_component("Recovery module")
    shot("03_not_installed")     # what it does, Install focused
    key("Return")
    wait_log("the module in place", "toast: Recovery module 9.8.7 is in place")
    time.sleep(1)
    shot("04_restart")           # it only starts with the console: Restart the console
    for f in ("exefs.nsp", "flags/boot2.flag", "toolbox.json", "version.txt"):
        if not os.path.exists(os.path.join(RESCUE_DIR, f)):
            fail("not installed: no " + f)
    if "version=9.8.7" not in open(os.path.join(RESCUE_DIR, "version.txt")).read():
        fail("version.txt is not the bundle's")
    go_to("Remove")
    key("Return")
    shot("05_remove")
    key("Right")                 # Remove (Cancel has the focus)
    key("Return")
    wait_log("the module removed", "toast: Recovery module is removed")
    time.sleep(1)
    shot("06_removed")
    if os.path.exists(RESCUE_DIR):
        fail("the module's folder is still there after Remove")
    key("Escape")                # the components again
    go_to("Boréale agent")
    key("Return")
    shot("07_agent")             # the latest needs a newer PlayGuard: the one before it is offered
    key_to_end("Down")
    shot("08_agent_end")         # its releases, what each one needs

    def recorded():
        try:
            entries = json.load(open(os.path.join(nand_dir, "history.json"))).get("entries", [])
        except (OSError, ValueError) as e:
            fail(f"no history written: {e}")
        kinds = [e.get("kind") for e in entries]
        if kinds.count("module") != 2:
            fail(f"expected 2 module entries in the history, got {kinds}")
    finish(recorded)
def main_opened():
    log.flush()
    return any("main screen opened" in l for l in open(os.path.join(OUT, "app.log"), errors="replace"))


if FORWARDERS:
    # Protection › Protected homebrew: the one another app made (its details), PlayGuard
    # itself put on the HOME menu in one press, a homebrew of /switch from the
    # list (named as its .nro names itself) and protected with the PIN, then
    # both deleted; each change in
    # forwarders.json (PlayGuard's own) and in the change history.
    made_file = os.path.join(nand_dir, "forwarders.json")
    history_file = os.path.join(nand_dir, "history.json")
    def made():
        try:
            return [(e.get("id"), e.get("name")) for e in json.load(open(made_file)).get("forwarders", [])]
        except (OSError, ValueError):
            return []
    def protected():
        try:
            return [(e.get("name"), e.get("gate")) for e in json.load(open(made_file)).get("forwarders", []) if e.get("pin")]
        except (OSError, ValueError):
            return []
    def recorded(kind):
        try:
            return [e.get("detail", "") for e in json.load(open(history_file)).get("entries", []) if e.get("kind") == kind]
        except (OSError, ValueError):
            return []
    self_id = "058d2b60a728e000"   # forwarder_id() of sdmc:/switch/boreale/playguard.nro
    key("Down", steps("dashboard", "protection"))
    key("Right")
    go_to("Protected homebrew")
    shot("00_protection")
    key("Return")
    shot("01_forwarders")      # Save Keeper (another app's), PlayGuard to add, no signature patches
    key("Return")              # Save Keeper: Details or Delete
    shot("02_actions_elsewhere")
    key("Return")              # Details
    shot("03_details_elsewhere")
    tap(640, 160)              # above the sheet: a touch outside it closes it
    key("Right")               # after a touch, a first press only shows the focus again
    if focused() != "Save Keeper":
        fail("a touch outside the details did not close them: the focus on " + repr(focused()))
    key("Down")                # PlayGuard, to add
    key("Return")
    shot("04_patches_first")   # no signature patches here: it would not start yet; Add it anyway, Cancel
    key("Return")              # Add it anyway
    shot("04_add_self")        # the confirmation, with its .nro
    key("Right")               # Add
    key("Return")
    time.sleep(3)              # the toast gone
    if made() != [(self_id, "PlayGuard")]:
        fail("PlayGuard's forwarder was not remembered: " + repr(made()))
    if recorded("add_forwarder") != ["PlayGuard (" + self_id + ")"]:
        fail("the forwarder added is not in the change history: " + repr(recorded("add_forwarder")))
    shot("05_self_added")      # PlayGuard on the HOME menu with its icon, the focus on it
    go_to("Another homebrew")
    key("Return")
    shot("06_pick")            # the made-up homebrew of /switch, PlayGuard's own among them
    key("Down", 5)             # Star Atlas, after sphaira
    key("Return")
    key("Return")              # Add it anyway (no signature patches here, as for PlayGuard's)
    shot("07_name")            # its name from its .nro, to change or keep
    key("Return")              # kept
    shot("08_who")             # who plays it: nobody, an account, or asked at each launch
    go_to("Alice")
    key("Return")
    shot("08_confirm")         # what the HOME menu will show: its icon, name and publisher
    key("Right")               # Add
    key("Return")
    time.sleep(3)
    if [n for _, n in made()] != ["PlayGuard", "Star Atlas"]:
        fail("Star Atlas's forwarder was not remembered: " + repr(made()))
    with open(os.path.join(nand_dir, "homebrew_owners.json"), encoding="utf-8") as f:
        if [e.get("account") for e in json.load(f)["titles"].values()] != ["%016X%016X" % (1, 1)]:
            fail("Star Atlas's play time was not given to Alice when its forwarder was made")
    shot("09_two")             # by group: PlayGuard, Star Atlas (without the PIN), Save Keeper (another app's)
    key("Down")                # Star Atlas
    key("Return")
    shot("10_actions")         # the sheet: its icon; Details, Rename, Change the publisher, Change the icon; Ask for the PIN (off); Install again, Delete
    def version_of_made(name):
        try:
            return [e.get("version", "") for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == name]
        except (OSError, ValueError):
            return []
    go_to("Change the version")
    key("Return")
    shot("10a_version")        # the prompt, with the version its .nro gives
    key("BackSpace", 16)
    key("9")
    key("period")
    key("9")
    key("Return")
    time.sleep(4)              # made again on its own thread, then the toast gone
    if version_of_made("Star Atlas") != ["9.9"]:
        fail("Star Atlas's own version was not remembered: " + repr(version_of_made("Star Atlas")))
    key("Return")
    key("Return")              # Details
    shot("10b_version_set")    # its details say 9.9
    key("Escape")
    key("Return")
    go_to("Use the .nro's own name, publisher and version")
    key("Return")
    time.sleep(3)
    if version_of_made("Star Atlas") != [""]:
        fail("Star Atlas's own version was not given back: " + repr(version_of_made("Star Atlas")))
    shot("10c_own_texts")      # back to what its .nro says
    key("Return")
    go_to("Name on the icon")  # its switch, off
    key("Return")
    time.sleep(3)
    def named():
        try:
            return [e.get("name") for e in json.load(open(made_file)).get("forwarders", []) if e.get("label")]
        except (OSError, ValueError):
            return []
    if named() != ["Star Atlas"]:
        fail("Star Atlas's name was not written on its icon: " + repr(named()))
    shot("10c_name_on_icon")   # its name under its picture, in the list and on the HOME menu
    key("Return")
    go_to("Save as an NSP file")
    added_before = len(recorded("add_forwarder"))
    key("Return")
    time.sleep(3)
    nsp_dir = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "playguard", "nsp")
    nsps = [f for f in (os.listdir(nsp_dir) if os.path.isdir(nsp_dir) else []) if f.startswith("Star_Atlas") and f.endswith(".nsp")]
    if len(nsps) != 1 or os.path.getsize(os.path.join(nsp_dir, nsps[0])) < 16:
        fail("Star Atlas's NSP was not written: " + repr(nsps))
    if [n for _, n in made()] != ["PlayGuard", "Star Atlas"] or len(recorded("add_forwarder")) != added_before:
        fail("the NSP changed what is installed or remembered: " + repr(made()))
    shot("10d_nsp_saved")      # the toast naming the file, nothing installed
    key("Return")              # its sheet again
    go_to("Ask for the PIN")   # its switch, off
    key("Return")
    shot("11_pin_confirm")     # what it asks, and the homebrew menu still starting it
    key("Right")               # Protect with the PIN
    key("Return")
    time.sleep(3)
    if protected() != [("Star Atlas", "sdmc:/switch/boreale/playguard.nro")]:
        fail("Star Atlas was not protected with the PIN: " + repr(protected()))
    if len(recorded("protect_forwarder")) != 1 or [n for _, n in made()] != ["PlayGuard", "Star Atlas"]:
        fail("the protection is not in the change history: " + repr(recorded("protect_forwarder")))
    shot("12_protected")       # Star Atlas: On the HOME menu · PIN, the focus on it
    key("Return")
    go_to("Delete")
    key("Return")
    key("Right")               # Delete, in the confirmation
    key("Return")
    time.sleep(3)
    if [n for _, n in made()] != ["PlayGuard"] or len(recorded("remove_forwarder")) != 1:
        fail("Star Atlas's forwarder was not deleted: " + repr(made()) + " " + repr(recorded("remove_forwarder")))
    key("Down")                # Save Keeper
    key("Return")
    go_to("Delete")
    key("Return")
    key("Right")
    key("Return")
    time.sleep(3)
    if len(recorded("remove_forwarder")) != 2 or made() != [(self_id, "PlayGuard")]:
        fail("the other app's forwarder was not deleted: " + repr(recorded("remove_forwarder")))
    shot("13_left")            # PlayGuard alone
    # A 32-bit homebrew (the last of the list): refused with its reason, before anything is made.
    go_to("Another homebrew")
    key("Return")
    go_to("Zen Arcade")
    key("Return")              # refused at once: no patches warning, no name asked
    time.sleep(1)
    shot("14_32bit_refused")   # no forwarder: it would never open
    if [n for _, n in made()] != ["PlayGuard"]:
        fail("a forwarder was made for a 32-bit .nro: " + repr(made()))
    finish()
if HBMENU:
    # Protection › Protected homebrew › Homebrew menu › Lock the homebrew menu: refused with no way back,
    # then PlayGuard's forwarder and sphaira's (protected with the PIN, free
    # hours on the weekend) made, Star Atlas left unprotected and protected
    # on the way to the lock, the check, unlocked.
    made_file = os.path.join(nand_dir, "forwarders.json")
    history_file = os.path.join(nand_dir, "history.json")
    rules_file = os.path.join(run_dir, "playguard_data", "gate_rules.txt")
    def recorded(kind):
        try:
            return [e for e in json.load(open(history_file)).get("entries", []) if e.get("kind") == kind]
        except (OSError, ValueError):
            return []
    def override():
        try:
            return open(sd_override).read()
        except OSError:
            return ""
    def pinned(flag="pin"):
        return [e.get("name") for e in json.load(open(made_file)).get("forwarders", []) if e.get(flag)]
    restored = recorded("hbmenu_restored")
    if len(restored) != 1 or restored[0].get("detail") != "Atmosphère 1.9.4 → 1.9.5" or \
            os.path.exists(os.path.join(run_dir, "playguard_data", "hbmenu_lock_report.txt")):
        fail("the sysmodule's report was not taken: " + repr(restored))
    refused = recorded("gate_refused")   # the evening's three in one entry
    if len(refused) != 1 or refused[0].get("detail") != "sphaira · 3 times (21:03, 21:04, 21:05)" or \
            refused[0].get("when") != "2026-10-07 21:03":
        fail("the gate's log was not taken: " + repr(refused))
    if len(recorded("hbmenu_lock_removed")) != 1 or os.path.exists(hbmenu_state):
        fail("the lock taken away outside PlayGuard was not told")
    key("Down", steps("dashboard", "protection"))
    key("Right")
    go_to("Protected homebrew")
    key("Return")
    homebrew_menu()
    shot("00_menu")            # the card: open, no way back, what still starts homebrew; its lines
    go_to("Lock the homebrew menu")
    key("Return")
    shot("01_not_ready")       # the steps: PlayGuard's forwarder next, then a protected menu, then started once
    if override():
        fail("the homebrew menu was locked without a way back: " + repr(override()))
    key("Return")              # Next step: PlayGuard on the HOME menu
    key("Right")               # Add
    key("Return")
    time.sleep(3)              # the steps again, a protected menu next
    key("Return")              # Next step: sphaira, found in /switch, made protected
    key("Return")              # its name kept
    shot("01_preview")         # sphaira as the HOME menu will show it, the PIN it asks
    key("Right")               # Add
    key("Return")
    time.sleep(3)
    if pinned() != ["sphaira"]:
        fail("sphaira was not made protected with the PIN: " + repr(pinned()))
    shot("01_steps")           # the steps again: sphaira to start once from the HOME menu
    key("Escape")              # later
    key("Escape")              # back to the list
    go_to("sphaira", "Up")
    key("Return")              # sphaira's actions
    go_to("Hours without the PIN")
    key("Return")
    go_to("Saturday and Sunday")
    key("Return")
    key("Return")              # from 09:00
    key("Return")              # until 20:00
    time.sleep(3)
    # In the forwarder, made again (its gate's argv): the SD card's rules file is gone.
    sphaira = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == "sphaira"]
    if not sphaira or sphaira[0].get("free") != {"days": 65, "from": 540, "to": 1200} or \
            not sphaira[0].get("carried") or os.path.exists(rules_file) or len(recorded("gate_hours")) != 1:
        fail("sphaira's free hours were not set: " + repr(sphaira))
    shot("02_hours")           # sphaira: On the HOME menu · PIN, not asked Sat–Sun 09:00–20:00
    homebrew_menu()
    go_to("Lock the homebrew menu")
    key("Return")              # the steps: sphaira never started from the HOME menu
    if override():
        fail("the homebrew menu was locked before sphaira was seen working: " + repr(override()))
    key("Return")              # Next step: how
    key("Return")              # OK
    key("Escape")              # back to the list
    # sphaira started from the HOME menu, the PIN entered at its gate: the
    # gate's log, read on the way to the lock.
    open(os.path.join(run_dir, "playguard_data", "gate_log.txt"), "w").write(
        "2026-10-07 18:00\tpin\tsdmc:/switch/sphaira/sphaira.nro\n")
    go_to("Another homebrew", "Up")
    key("Return")
    key("Down", 5)             # Star Atlas, after sphaira
    key("Return")
    key("Return")
    key("Return")              # who plays it: nobody in particular
    key("Right")
    key("Return")
    time.sleep(3)
    homebrew_menu()
    go_to("Lock the homebrew menu")
    key("Return")
    shot("03_unprotected")     # Star Atlas not protected: protect them all first, or lock as it is
    key("Return")              # Protect them all, then lock
    key("Right")               # Protect, in its confirmation
    key("Return")
    time.sleep(3)
    time.sleep(3)              # the toast of the protection gone
    shot("04_confirm")         # the checks, Save Keeper still open, the way back from a computer
    key("Right")               # Lock
    key("Return")              # a press is not enough
    time.sleep(1)
    if override():
        fail("the homebrew menu was locked without A held: " + repr(override()))
    key("Return", hold=2.6)    # held 2 s
    time.sleep(3)
    shot("04_rescue")          # the rescue sheet: a computer, the rescue module, the help's QR code
    key("Return")              # OK
    if "<svg" not in open(os.path.join(run_dir, "playguard_data", "rescue.html")).read():
        fail("the rescue sheet's page to print was not written")
    if sorted(pinned()) != ["Star Atlas", "sphaira"]:
        fail("Star Atlas was not protected on the way to the lock: " + repr(pinned()))
    if pinned("verified") != ["sphaira"]:
        fail("sphaira was not seen working through its gate: " + repr(pinned("verified")))
    text = override()
    if "; >>> PlayGuard: the homebrew menu is locked" not in text or "override_any_app=false" not in text:
        fail("override_config.ini is not locked: " + repr(text))
    if not os.path.exists(hbmenu_state) or len(recorded("lock_hbmenu")) != 1:
        fail("the lock's state file or its history entry is missing")
    shot("04_locked")          # the card: locked, the ways back
    key("Escape")
    go_to("Rules")             # right under the homebrew menu's line
    key("Return")
    go_to("Tries this week")
    key("Return")
    shot("08_week")            # sphaira: refused 3 times on the 7th, opened once
    key("Return")              # OK
    key("Escape")
    homebrew_menu("Up")
    go_to("Check the homebrew menu")
    key("Return")
    shot("05_check")           # the album and R closed, the ways back, the module
    key("Return")              # OK
    key("Escape")
    go_to("sphaira", "Up")
    key("Return")
    go_to("Delete")
    key("Return")              # refused: the last way back through a menu
    shot("06_guard")
    key("Return")              # OK
    if "sphaira" not in pinned():
        fail("sphaira, the last way back, was deleted while locked: " + repr(pinned()))
    homebrew_menu()
    go_to("Lock the homebrew menu")
    key("Return")              # unlocked at once (the PIN asked)
    time.sleep(3)
    text = override()
    if "the homebrew menu is locked" in text or "override_any_app=true" not in text or "010000000000100D" not in text:
        fail("override_config.ini is not unlocked: " + repr(text))
    if os.path.exists(hbmenu_state) or len(recorded("unlock_hbmenu")) != 1:
        fail("the state file stayed, or the unlock is not in the history")
    shot("07_unlocked")
    go_to("Check the homebrew menu")
    key("Return")
    shot("09_check_open")      # not locked, said first; the album and R open; Lock offered; the module of PlayGuard 1.2.0
    finish()
if HOMEBREW:
    # A pause lifted, hours it never opens, the pause's rule, an icon from the
    # album, the rescue sheet's page to print: each in the gate's files,
    # forwarders.json and the change history.
    made_file = os.path.join(nand_dir, "forwarders.json")
    history_file = os.path.join(nand_dir, "history.json")
    def recorded(kind):
        try:
            return [e for e in json.load(open(history_file)).get("entries", []) if e.get("kind") == kind]
        except (OSError, ValueError):
            return []
    def data(name):
        try:
            return open(os.path.join(data_dir, name)).read()
        except OSError:
            return ""
    key("Down", steps("dashboard", "protection"))
    key("Right")
    go_to("Protected homebrew")
    key("Return")
    shot("01_in_use")          # the card, the groups, the badges, sphaira paused
    key("Down")                # sphaira
    key("Return")
    shot("02_actions")         # the sheet: this forwarder, its protection (Lift the pause until …, the hours set), Install and delete
    go_to("Lift the pause")
    key("Return")
    time.sleep(3)
    if "sphaira" in data("gate_pause.txt") or len(recorded("gate_pause_lifted")) != 1:
        fail("sphaira's pause was not lifted: " + repr(data("gate_pause.txt")))
    key("Return")              # sphaira's actions again
    go_to("Hours it never opens")
    key("Return")
    go_to("Every day")
    key("Return")
    key("Return")              # from 21:00
    key("Return")              # until 07:00
    time.sleep(3)
    def made(name):
        found = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == name]
        return found[0] if found else {}
    # In the forwarder (it carries its rules): not in the SD card's file.
    if made("sphaira").get("closed") != {"days": 127, "from": 1260, "to": 420} or data("gate_closed.txt") or \
            len(recorded("gate_closed_hours")) != 1:
        fail("sphaira's closed hours were not set: " + repr(made("sphaira")))
    key("Return")              # sphaira's actions again
    go_to("Hours without the PIN")
    key("Return")
    go_to("Monday to Friday, and the weekend apart")
    key("Return")
    key("Return")              # Monday to Friday: from 16:00
    key("Return")              # until 19:00
    key("Return")              # the weekend: from 09:00
    key("Return")              # until 20:00
    time.sleep(3)
    if made("sphaira").get("free") != {"days": 62, "from": 960, "to": 1140} or \
            made("sphaira").get("free2") != {"days": 65, "from": 540, "to": 1200}:
        fail("sphaira's two spans were not set: " + repr(made("sphaira")))
    key("Return")              # sphaira's actions again
    go_to("Closed once today's play time is used up")   # its switch, off
    key("Return")
    time.sleep(3)
    if not made("sphaira").get("limit") or len(recorded("gate_limit_set")) != 1:
        fail("sphaira's limit was not set: " + repr(made("sphaira")))
    time.sleep(3)              # the toast gone
    shot("05_rules")           # sphaira: its rules as icons: the PIN (key), hours without it (open lock), closed hours (stop), the day's time (timer)
    go_to("Rules")
    key("Return")
    shot("06_rules")           # the pause after refused PINs, the opening screen, the week's tries
    key("Return")              # Pause after refused PINs
    shot("03_pause")           # never, 3 tries, 5 tries (the default), 5 tries for an hour, 10 tries
    go_to("5 refused in a row: a pause of 1 h")
    key("Return")
    time.sleep(3)
    if not data("gate_pause.txt").startswith("rule\t5\t60\n") or len(recorded("gate_pause")) != 1:
        fail("the pause's rule was not written: " + repr(data("gate_pause.txt")))
    key("Down")                # Opening screen: 2 s, the default, without its file
    key("Return")
    shot("03_wait")            # off, 1 s, 2 s (the default, checked), 3 s, 5 s
    go_to("3 s")
    key("Return")
    time.sleep(1)
    if data("gate_wait.txt") != "3000\n":
        fail("the opening screen's time was not written: " + repr(data("gate_wait.txt")))
    key("Escape")
    go_to("Star Atlas", "Up")
    key("Return")
    go_to("Change the icon")
    key("Return")
    time.sleep(2)              # the screenshots read and drawn
    shot("04_icon")            # a grid: its .nro's own (checked, in focus), PlayGuard's icons, the covers from Atlas, then the album's screenshots newest first; now and after
    key("x", 2)                # the keyboard's X: to the covers from Atlas, then to the album's newest screenshot
    key("Right")               # today 09:12:00, Star Kart Racers (another the same minute: its seconds)
    time.sleep(1)
    key("e")                   # the keyboard's R: its square a quarter to the right
    time.sleep(1)
    shot("04_icon_moved")      # the cell and the "after" moved along the screenshot
    key("Return")
    time.sleep(3)
    made = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == "Star Atlas"]
    today = time.strftime("%Y/%m/%d/%Y%m%d", time.gmtime(int(env["PLAYGUARD_SIM_NOW"])))
    if [(e.get("icon"), e.get("icon_x")) for e in made] != [
            ("sdmc:/Nintendo/Album/" + today + "09120000-57B4628D2267231D57E0FC1078C0596D.jpg", 75)]:
        fail("Star Atlas's icon from the album was not kept, its square moved: " + repr(made))
    key("Return")              # Star Atlas's sheet again
    go_to("Change the icon")
    key("Return")
    time.sleep(2)
    shot("04_icon_in_use")     # the screenshot in use checked, in focus, its square where it was left
    key("y")                   # the keyboard's Y: its .nro's own again
    time.sleep(3)
    made = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == "Star Atlas"]
    if [e.get("icon") for e in made] != [None]:
        fail("Star Atlas's own icon was not put back: " + repr(made))
    key("Return")              # Star Atlas's sheet again
    go_to("Change the icon")
    key("Return")
    time.sleep(2)
    key("Right")               # PlayGuard's first icon (its name suggests none: Emulators)
    key("Return")
    time.sleep(3)
    made = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == "Star Atlas"]
    if [(e.get("icon"), e.get("icon_x")) for e in made] != [("lib:emulation", None)]:
        fail("Star Atlas's icon from PlayGuard's library was not kept: " + repr(made))
    key("Return")              # Star Atlas's sheet again
    go_to("Change the icon")
    key("Return")
    time.sleep(2)
    key("y")                   # its .nro's own again, for the rest
    time.sleep(3)
    made = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == "Star Atlas"]
    if [e.get("icon") for e in made] != [None]:
        fail("Star Atlas's own icon was not put back after PlayGuard's: " + repr(made))
    key("Return")              # Star Atlas's sheet again
    go_to("Change the icon")
    key("Return")
    time.sleep(2)
    key("x", 3)                # the keyboard's X: to the covers, the album, then the SD card's pictures
    time.sleep(2)              # the pictures read and drawn
    shot("04_icon_files")      # the third part: the two pictures of config/boreale/playguard/icons, two files left out said; the "after" cropped from the middle
    key("e")                   # its square a quarter to the right
    time.sleep(1)
    key("Return")              # "Dawn over the hills", the first by name
    time.sleep(3)
    made = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == "Star Atlas"]
    if [(e.get("icon"), e.get("icon_x")) for e in made] != [("sdmc:/config/boreale/playguard/icons/Dawn over the hills.jpg", 75)]:
        fail("Star Atlas's icon from the SD card's pictures was not kept: " + repr(made))
    key("Return")              # Star Atlas's sheet again
    go_to("Change the icon")
    key("Return")
    time.sleep(2)
    shot("04_icon_files_in_use")   # the picture in use checked, in focus, its square where it was left
    key("y")                   # its .nro's own again, for the rest
    time.sleep(3)
    made = [e for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == "Star Atlas"]
    if [e.get("icon") for e in made] != [None]:
        fail("Star Atlas's own icon was not put back after the SD card's picture: " + repr(made))
    homebrew_menu()
    key("Return")              # the card: what to do about what it says
    shot("05_what_to_do")
    key("Escape")
    go_to("Rescue sheet")
    key("Return")
    time.sleep(2)
    shot("05_rescue")          # the sheet, its page to print on the SD card
    page = data("rescue.html")
    if "<svg" not in page or "override_config.ini" not in page:
        fail("the rescue sheet's page was not written: " + repr(page[:200]))
    key("Return")              # OK
    finish()
if LIBRARY:
    def listed():
        log.flush()
        return [l.split("games list: ", 1)[1].strip()
                for l in open(os.path.join(OUT, "app.log"), errors="replace") if "games list: " in l]
    key("Down", steps("dashboard", "activity"))
    key("Right")               # Every account, the first chip
    go_to("All games")
    key("Return")
    shot("01_games")           # the covers, the first one's figures on top
    if not listed() or not listed()[-1].startswith("50 of ") or not listed()[-1].endswith("(grid)"):
        fail("All games did not open on its first 50 games as covers: " + repr(listed()))
    key("Down", 8)             # the ninth row: the 49th and 50th covers, then "Show every game"
    key("Right", 2)
    shot("02_show_every_game")
    key("Return")
    shot("03_every_game")      # the first cover added, selected
    total = listed()[-1].split(" of ")[1].split()[0]
    if listed()[-1] != f"{total} of {total} games (grid)":
        fail("\"Show every game\" did not list them all: " + repr(listed()))
    key("v")                   # the list instead, on the same game
    shot("04_list")
    if listed()[-1] != f"{total} of {total} games (list)":
        fail("V did not switch to the list: " + repr(listed()))
    # The letters typed go to the game, however far it is ("Game 100", built with every game), in
    # the list as in the covers.
    def typed(text):
        pause(KEY_BEFORE)
        for letter in text:
            _keys.press("space" if letter == " " else letter, 0.02)
        pause(KEY_AFTER)
    def on_row(row):
        if not (focused() or "").startswith(row):
            fail(f"the letters typed did not go to {row}: {focused()!r}")
    typed("game 100")
    on_row("Game 100")
    shot("05_typed_list")
    key("v")                   # back to the covers, on the same game
    time.sleep(1.2)            # past the search under way (a second)
    typed("game 05")
    shot("06_typed_covers")
    time.sleep(1.2)
    key("v")                   # a cover has no words in the log: the list opens on its game
    on_row("Game 050")
    finish()
if MOVED:
    wait_until("where the settings went", lambda: logged("step 1 of 1: moved"))
    time.sleep(1)              # the screen's own entrance over
    shot("01_moved")           # the sections, and the settings that are in each now
    key("Down")                # Continue
    shot("01b_moved_focused")
    key("Return")              # told for good
    time.sleep(1)
    shot("02_dismissed")
    try:
        seen = json.load(open(config_file)).get("screens_seen")
    except (OSError, ValueError) as e:
        fail(f"no config.json written: {e}")
    if seen != 2:              # config::SCREENS_LAYOUT
        fail(f"screens_seen is {seen!r} after the screen was read, not 2")
    finish()
if OUTSIDE:
    def log_text():
        log.flush()
        return open(os.path.join(OUT, "app.log"), errors="replace").read()
    shot("01_outside")         # the amber notice: play time started over, clock, limits
    try:
        kinds = [e.get("kind") for e in json.load(open(history_file)).get("entries", [])]
    except (OSError, ValueError) as e:
        fail(f"no history written: {e}")
    for kind in ("outside_reset", "outside_clock", "outside_limits", "new_account"):
        if kinds.count(kind) != 1:
            fail(f"{kind} recorded {kinds.count(kind)} times in the history: {kinds!r}")
    # The time left stays the same: after 30 s on screen
    # (PLAYGUARD_SIM_STALL_S, above), Today says the console is not counting.
    for _ in range(150):
        if "timer health: not counting" in log_text():
            break
        if not alive():
            fail("app exited while waiting for the timer health check")
        time.sleep(1)
    else:
        fail("Today never said the console is not counting")
    time.sleep(6)              # the next refresh shows it
    shot("02_not_counting")
    # The Play timer says it too: before the PIN below, which pauses
    # parental controls while PlayGuard is open (the time then stays still
    # on purpose, nothing said).
    key("Left")
    key("Down")
    key("Right")
    shot("04_play_timer_not_counting")
    key("y")                   # the notification bell's list (the keyboard's Y): both, the
    # simulated network clock (not accurate) and PIN (1234) to do; the broken
    # games under Console, on one line.
    if not logged("4 to do, ", 10) or not logged("1 about the console to do", 10):
        fail("the notification bell does not hold four notices to do and one about the console")
    shot("03_notices")
    key("Down", 3)             # the weak PIN, the last to do: X ignores it, once confirmed
    button_x()
    # Right twice: after the mouse's Ⓧ, Aurore takes the first key press
    # only to show the focus again.
    key("Right", 2)            # Ignore
    key("Return")
    if not logged("pin_weak ignored", 10):
        fail("the weak PIN was not ignored from the notification bell's list")
    time.sleep(1)              # written in the background
    if "pin_weak:4:" not in open(config_file).read():
        fail("the weak PIN ignored is not in config.json (notices_acked)")
    # The rebuilt list has the focus on its first entry, but after the mouse's
    # Ⓧ Aurore does not scroll to it: the list stays where it was, clamped
    # to its end on whichever frame the new layout landed, a fraction of a
    # pixel apart from one run to the next. Down to the end (past the last
    # entry, a press does nothing) scrolls it from the settled layout.
    key("Down", 10)
    shot("03_notices_ignored")  # under "Ignored", last
    key("Escape")              # back on the Play timer
    key("Left")
    key("Up")                  # back to Today, on the notice's Dismiss line
    key("Right")
    key("Return")
    shot("05_dismissed")
    try:
        watch = json.load(open(watch_file))
    except (OSError, ValueError) as e:
        fail(f"watch.json unreadable: {e}")
    if watch.get("notice"):
        fail("the notice was not dismissed in " + watch_file)
    if [a.get("new", False) for a in watch.get("accounts", [])] != [False, True]:
        fail("Léo was not kept as a new account in " + watch_file)
    key("Left")                # the sidebar, then Activity: Léo flagged under the account filter
    key("Down", steps("dashboard", "activity"))
    key("Right")
    shot("06_new_account")
    finish()
if CADRAN:
    shot("01_today")
    for i, tab in enumerate(tabs[1:], start=2):
        key("Down")
        key("Right")
        shot(f"{i:02d}_{tab}")
        key("Down", 12)        # scroll through the whole tab
        shot(f"{i:02d}_{tab}_end")
        key("Left")            # back to the sidebar

    # Connections › The Boréale universe: the made-up Lantern first, PlayGuard not among the homebrews.
    key("Up", steps("connections", "about"))   # the sidebar, from About up to Connections
    key("Right")               # its first line, Home Assistant
    go_to("The Boréale universe")
    key("Return")
    pause(KEY_BEFORE)
    time.sleep(0.6)            # its lines are cards, which the focus log does not name
    shot("10_universe")
    key("Down", 2)             # past Lantern, onto a site: its code beside the list
    time.sleep(0.6)
    shot("10b_universe_site")
    key("Escape")
    key("Left")                # the sidebar
    key("Down", steps("connections", "about"))  # back on About, as the lines below expect

    # The child screen, then back to the parent's with the PIN (the simulated
    # PIN screen accepts at once), which pauses parental controls while
    # PlayGuard is open (action/session_pause).
    key("Up", steps("dashboard", tabs[-1]))
    key("Right")               # Extra time, the hero's first action
    key("Down")                # Stop for today
    key("Right")               # Show the child
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("11_child")
    key("Return")              # A: back to the parent, the PIN first
    time.sleep(1)
    if not alive() or not logged("pctl_ask_pin returned"):
        fail("the child screen did not ask for the PIN to go back")
    if not logged("session pause: parental controls paused"):
        fail("the PIN entered did not pause parental controls")
    shot("12_today_again")

    # The week edited with the stick: Monday +30 min, saved at once: paused,
    # the timer needs no unlock (the "smoke" scenario has that dialog).
    key("Left", 3)             # the sidebar (Escape there would ask to quit)
    key("Down", steps("dashboard", "play_timer"))
    key("Right")               # the line marked to do (Network clock)
    key("Up", 12)              # to the top: the week, on Monday
    key("Return")              # A: edit the day
    key("Up", 2)               # +30 min
    shot("13_week_edit")
    key("Return")              # A: done
    key("Down")                # Discard, then Save
    key("Right")
    key("Return")
    time.sleep(1)
    written = json.load(open(os.path.join(ROOT, "resources", "i18n", "en-US", "playguard.json")))["play_timer"]["written_days"]
    if not any(m.startswith(written) for m in messages()):
        fail("the week's change was not saved: " + repr(messages()[-3:]))
    time.sleep(3.5)            # the toast gone: the next screen is a reference
    shot("15_week_saved")

    # A restriction level from its tile: the confirmation, cancelled. B to
    # the sidebar: saved with no dialog, the focus stays where Save was.
    key("Escape")
    key("Down", steps("play_timer", "protection"))
    key("Right")               # PIN, to do
    go_to("Age restrictions", "Up")
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("16_restrictions")    # Young child, the first tile
    key("Right", 2)            # Teen
    key("Return")
    shot("16_level_confirm")
    key("Escape")
    # Custom, whose own settings come back: listed in the question, cancelled.
    key("Right")
    key("Return")
    shot("16_custom_confirm")
    key("Escape")

    # Preferences › Text size: its three choices.
    key("Escape")              # Protection
    key("Left")
    key("Down", steps("protection", "preferences"))
    key("Right")               # Appearance, the first line
    shot("17_preferences")
    open_prefs("Language and calendar")
    shot("17h_language")
    key("Escape")
    go_to("Text size")
    key("Return")
    shot("17_text_size")       # its four choices
    key("Escape")
    # At start-up › Start on: the tabs as a grid of tiles; down keeps the
    # column. The child screen first, the tab is not asked, and is back after.
    open_prefs("At start-up")
    shot("17e_start_up")
    go_to("Start on the child screen", "Up")
    key("Return")
    shot("17i_start_on_child")
    key("Return")
    go_to("Start on")
    key("Return")
    key("Down")                # Console, under Today
    key("Right", 2)            # Backups
    shot("17_start_on")
    key("Escape", 2)
    open_prefs("Controllers and sleep")
    shot("17f_controllers")
    key("Escape")
    open_prefs("Notifications")
    shot("17g_notifications")
    key("Escape")
    key("Left")                # the sidebar
    # Help and about › Logs and reports: the level recorded, then this run's
    # journal as a terminal (its lines are the clock's, so it is not a
    # reference).
    key("Down", steps("preferences", "about"))
    key("Right")
    shot("17k_about")
    open_prefs("Updates")
    shot("17l_updates")
    key("Escape")
    open_prefs("Help & diagnostics")
    shot("17m_help")
    key("Escape")
    open_prefs("Logs and reports")
    shot("17j_logs")
    go_to("Level recorded")
    key("Return")
    shot("17a_log_level")      # Error, Warning, Info (Debug and Verbose only in developer mode)
    key("Escape")
    go_to("Open the app's journal", "Up")
    key("Return")
    wait_log("the app's journal", "journal: ", 10)
    if logged("journal: 0 of 0 lines"):
        fail("the app's journal has no line")
    time.sleep(0.5)
    shot("17b_journal_app")
    key("Down", 2)             # into the lines
    time.sleep(0.5)
    shot("17c_journal_lines")
    key("Up", 3)
    time.sleep(0.5)
    shot("17d_journal_up")
    key("Escape", 2)           # the logs, About
    key("Left")                # the sidebar
    key("Up", steps("preferences", "about"))

    # Console › Network clock: both clocks large.
    key("Left", 3)
    key("Up", steps("play_timer", "preferences"))
    key("Right")
    go_to("Network clock")
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("18_clock")
    key("Escape")

    # Activity: a game's own screen from its card.
    key("Left")
    key("Up", steps("activity", "play_timer"))
    key("Right")               # Every account, the first chip
    key("Down")                # the first game's card
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("19_game")
    key("Escape")
    # What is behind its lines: the period's figures, the hours played.
    go_to("Summary")
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("19_play_summary")
    key("Escape")
    go_to("Hours played, last 7 days")
    key("Return")
    time.sleep(1)
    shot("19_play_hours")
    key("Escape")
    key("Up", 6)               # back to the chips, for ← to reach the sidebar

    # The notification bell's list (Y, the keyboard's y), its entries in cards;
    # at its end, another Boréale homebrew's, under its name, then the messages
    # gone by.
    key("y")
    time.sleep(1)              # the screen's own entrance over
    shot("20_notices")
    if not logged("1 other homebrews", 10):
        fail("the bell's list does not read the other homebrew's notices")
    key("Down", 20)            # the messages gone by, last
    time.sleep(1)
    shot("20_notices_others")
    key("Escape")

    # Preferences › Theme and Language, applied at once: every screen made
    # again in the light theme, then in French, on Preferences, the focus on
    # the line it was on, no restart.
    key("Left")
    key("Down", steps("activity", "preferences"))
    key("Right")               # Appearance, the first line
    open_prefs("Appearance")
    go_to("Theme")
    key("Return")
    key("Up")                  # Light, above Dark
    key("Return")
    time.sleep(1)
    shot("21_live_theme")      # the focus back on Theme
    # Preferences › Palette, applied at once too: the presets listed, then
    # Amethyst (it styles both variants: still light), then PlayGuard's own
    # colours again.
    go_to("Palette", "Up", most=6)
    key("Return")
    time.sleep(1)
    shot("21a_palettes")       # Default, then Aurore's presets
    go_to("Amethyst")
    key("Return")
    time.sleep(1)
    shot("21b_live_palette")   # the focus back on Palette
    if json.load(open(config_file)).get("theme_file") != "builtin:amethyst":
        fail("the palette was not set to Amethyst")
    # Landscape, which PlayGuard comes with: its dawn behind the screens, then
    # its night, each with a list and a dialog over it.
    key("Return")
    go_to("Landscape", "Up")
    key("Return")
    time.sleep(1)
    shot("21c_landscape_light")
    if json.load(open(config_file)).get("theme_file") != "@res/themes/landscape/theme.theme":
        fail("the palette was not set to Landscape")
    go_to("Theme", "Down", most=4)
    key("Return")
    key("Down")                # Dark, under Light
    key("Return")
    time.sleep(1)
    shot("21d_landscape_dark")
    go_to("Palette", "Up", most=4)
    key("Return")
    time.sleep(1)
    shot("21e_landscape_picker")
    key("Escape")
    go_to("Theme", "Down", most=4)
    key("Return")
    key("Up")                  # Light again
    key("Return")
    time.sleep(1)
    go_to("Palette", "Up", most=4)
    key("Return")
    go_to("Default", "Up")
    key("Return")
    time.sleep(1)
    key("Escape")
    open_prefs("Language and calendar")
    key("Return")              # Language
    go_to("Français (France)")
    key("Return")
    time.sleep(1)
    shot("22_live_language")
    # To Chinese, with its own font on the console, still without a restart
    # (no screenshot: the desktop's font has no simplified han).
    key("Return")
    go_to("简体中文")
    key("Return")
    time.sleep(1)
    if json.load(open(config_file)).get("language") != "zh-Hans":
        fail("the language was not set to Chinese")
    finish()
if CADRANSTATES:
    # Today and the Play timer in the states "alarm" and "outside" set up:
    # the time over the limit (a warning only) and the changes made outside
    # PlayGuard.
    shot("01_today")
    key("Down")
    key("Right")
    shot("02_play_timer")
    finish()
if CADRANUNLOCKED:
    # Parental controls temporarily unlocked: Today offers to turn them back
    # on first, the icon beside the bell says so on every tab.
    key("Right")               # Today's first action: Turn back on
    shot("01_today")
    # Time given first: the limit is raised and the console stays unlocked,
    # then it is locked again with that time.
    key("Right")               # +15 min
    key("Return")
    shot("01b_extra_asked")
    key("Right")
    key("Return")
    if not logged("daily limits written by extra -> 0x00000000", wait=8):
        fail("extra time was not written while parental controls are unlocked")
    if logged("entry recorded: relock"):
        fail("giving time locked parental controls again")
    time.sleep(1.5)
    shot("01c_extra_given")
    key("Left")                # Turn back on
    key("Return")
    if not logged("entry recorded: relock", wait=8):
        fail("parental controls were not turned back on after the extra time")
    time.sleep(1.5)
    shot("01d_locked_again")
    key("Left")
    key("Down")
    key("Right")
    shot("02_play_timer")
    finish()
if HIDDENTABS:
    shot("01_today")
    key("Down", 2)             # Play timer, Protection: Activity is skipped
    key("Right")
    shot("02_protection")
    key("Left")
    key("Down", 2)             # Console, Preferences
    key("Right")
    shot("03_preferences")
    open_prefs("Sidebar")
    go_to("Backups")
    shot("04_tabs_section")
    key("Return")              # Backups shown again: it joins the sidebar at once
    shot("05_backups_shown")
    go_to("Console", "Up")
    key("Return")
    shot("06_console_hidden")
    def check_sidebar_log():
        sessions = glob.glob(os.path.join(logs_dir, "sessions", "session_*.txt"))
        log = open(max(sessions), errors="replace").read() if sessions else ""
        for needle in ("sidebar tab 'backups' shown", "sidebar tab 'console' hidden"):
            if needle not in log:
                fail(f"the journal has no line for: {needle}")
        kept = json.load(open(config_file))
        if kept.get("hidden_tabs") != ["activity", "console", "connections"] or kept.get("start_tab") != "backups":
            fail("the tabs of before were not taken over: " + repr({k: kept.get(k) for k in ("hidden_tabs", "start_tab")}))
    finish(check_sidebar_log)
if SWITCH2:
    shot("01_today")
    key("Down", 2)             # Play timer
    key("Right")
    shot("02_play_timer")
    go_to("Network clock")     # read and measured there, never set
    key("Return")
    time.sleep(1.2)
    shot("02b_clock")
    key("Escape")
    time.sleep(1)
    key("Left")
    key("Down")                # Protection
    key("Right")
    shot("03_protection")
    go_to("Parental Controls app")   # its state, no unlinking
    key("Return")
    time.sleep(1.2)
    shot("03b_companion")
    key("Escape")
    time.sleep(1)
    key("Left")
    key("Down")                # Console
    key("Right")
    shot("04_console")
    go_to("System versions", "Up")   # the firmware and kaiHEN's release
    key("Return")
    time.sleep(1.2)
    shot("04b_versions")
    key("Escape")
    time.sleep(1)
    go_to("Installed games")   # checked, not changed
    key("Return")
    time.sleep(2.5)
    shot("04c_games")
    key("Escape")
    time.sleep(1)
    key("Left")
    key("Down")                # Connections: no Components line
    key("Right")
    shot("05_connections")
    go_to("Boreale Link")      # the kaiHEN plugin's screen: its state, and whose kaiHEN
    key("Return")
    time.sleep(1.2)
    shot("05b_agent")
    # The cards on the screen: off until turned on, then their words and agent.conf written.
    go_to("Cards on the screen")
    key("Return")
    boreale = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale")
    def written(name, needle):
        path = os.path.join(boreale, name)
        return os.path.exists(path) and needle in open(path, encoding="utf-8").read()
    wait_until("the cards turned on", lambda: written("agent.conf", "notify=1") and written("agent-cards.txt", "warning={} min left today"))
    time.sleep(0.6)
    shot("05c_cards_on")
    key("Escape")
    time.sleep(1)
    key("Left")
    # Written as on a Switch 1: the PIN on the console's own screen, read back.
    key("Up", steps("protection", "connections"))
    key("Right")
    go_to("PIN")
    key("Return")
    time.sleep(1.2)
    go_to("Set or change the PIN")
    key("Return")
    wait_until("the PIN read back", lambda: logged("write of the PIN done and read back"))
    shot("06_switch2_pin_set")
    # Deleting it all: two confirmations, the settings saved first, read back with no PIN left.
    key("Escape")
    time.sleep(1)
    go_to("Advanced")
    key("Return")
    time.sleep(1.2)
    go_to("Delete parental controls from this console…")
    key("Return")
    time.sleep(1)
    shot("07_switch2_delete")
    key("Right")
    key("Return")
    time.sleep(1.2)
    shot("08_switch2_delete_again")
    key("Right")
    key("Return")
    wait_until("the deletion read back", lambda: logged("write of the deletion done and read back"))
    shot("09_switch2_deleted")
    finish()
if SWITCH2HEN:
    shot("01_today")
    key("Down", steps("dashboard", "connections"))
    key("Right")
    shot("02_connections")     # the agent's line says what is needed
    go_to("Boreale Link")
    key("Return")
    time.sleep(1.2)
    shot("03_agent")
    key("Return")              # the state line: why, and what to do
    time.sleep(1)
    shot("04_why")
    key("Return")
    time.sleep(1)
    # State, kaiHEN, its start with kaiHEN, the cards, Remove: no "Update" over the newer plugin, no "Start".
    for line in ("kaiHEN", "Start with kaiHEN", "Cards on the screen", "Remove"):
        key("Down")
        if focused() != line:
            fail(f"expected the line {line!r}, the focus on {focused()!r}")
    shot("05_no_start")
    def check_not_started():
        sessions = glob.glob(os.path.join(logs_dir, "sessions", "session_*.txt"))
        log = open(max(sessions), errors="replace").read() if sessions else ""
        if "the agent is not started" not in log:
            fail("kaiHEN too old was not noticed")
        if "sim kaihen: start" in log:
            fail("the agent was started under an old kaiHEN")
    finish(check_not_started)
if SWITCH2PROBE:
    key("Down", steps("dashboard", "connections"))
    key("Right")
    shot("01_connections")
    go_to("Components")
    key("Return")
    time.sleep(1.5)
    shot("02_components")
    key("Return")              # the probe's page: the one entry
    time.sleep(1.5)
    shot("03_probe")
    def check_probe_alone():
        sessions = glob.glob(os.path.join(logs_dir, "sessions", "session_*.txt"))
        log = open(max(sessions), errors="replace").read() if sessions else ""
        for needle in ("1 component(s) followed", "rescue: not for this console", "agent: not for this console"):
            if needle not in log:
                fail("the Switch 2 components: no " + repr(needle) + " in the log")
    finish(check_probe_alone)
if SWITCH2AGENT:
    key("Down", steps("dashboard", "connections"))
    key("Right")
    go_to("Boreale Link")
    key("Return")
    time.sleep(1.2)
    go_to("Install")
    key("Return")
    wait_until("plugin on the card", lambda: os.path.exists(os.path.join(plugin, "boreale-link.nso"))
               and not os.path.exists(os.path.join(plugin, "flags", "manual.flag")))
    time.sleep(1)
    shot("01_installed")
    go_to("Start")
    key("Return")
    time.sleep(1)
    shot("02_start_question")
    go_to("Start", "Right", 3)
    key("Return")
    wait_until("the agent started", lambda: logged("sim kaihen: start"))
    time.sleep(1)
    shot("03_running")
    go_to("Stop")
    key("Return")
    wait_until("the agent stopped", lambda: logged("sim kaihen: stop"))
    time.sleep(1)
    go_to("Remove")
    shot("04_stopped")
    key("Return")
    time.sleep(1)
    go_to("Remove", "Right", 3)
    key("Return")
    wait_until("plugin gone", lambda: not os.path.exists(plugin))
    time.sleep(1)
    shot("05_removed")
    finish()
if MOSAIC:
    wait_until("the landscape is there", lambda: logged("pictures: 2 of 2 shown"))
    shot("01_home")            # Today in the middle has the focus
    key("Return")
    shot("02_today")           # on Extra time, as its button says
    key("Escape")
    key("Left")                # Activity
    key("Down")                # Protection, under it
    key("Up")                  # and back to Activity
    key("Return")
    shot("03_activity")        # on a screen of its own
    key("Escape")
    shot("04_back")            # on the tile left
    key("Down", 4)             # Protection, Console, a shortcut, and no further
    shot("05_shortcuts")
    tap(180, 400)              # a touch: Protection
    shot("06_protection")
    key("Escape")
    tap(950, 520)              # Preferences
    time.sleep(1)
    shot("07_preferences")     # no Sidebar: the tiles have none
    open_prefs("Appearance", tapped=True)
    go_to("Appearance", "Up")
    key("Return")
    key("Up")                  # its choices: Boréale above Mosaic
    key("Return")
    time.sleep(1)              # every screen made again
    shot("08_sidebar")
    for needle in ("tile 'activity' opened", "tile 'dashboard' opened", "tile 'protection' opened"):
        if not logged(needle):
            fail(f"the log has no line for: {needle}")
    finish()
if HORIZONUNLOCKED:
    # Unlocked temporarily: the open padlock beside the bell says so, Today
    # offers to turn parental controls back on, no words repeat it and the
    # bell does not count it.
    wait_until("the landscape is there", lambda: logged("pictures: 1 of 1 shown"))
    shot("01_today")
    key("r")
    shot("02_week")
    key("r")
    shot("03_rules")
    finish()
if HORIZON:
    wait_until("the landscape is there", lambda: logged("pictures: 1 of 1 shown"))
    shot("01_today")           # the first amount of extra time has the focus: when play would end with it
    key("Right", 5)            # the other amounts, "...", Stop for today, Show the child
    shot("02_child_button")
    key("Return")
    shot("03_child")
    key("Return")              # A: the parent again
    key("Down")                # the clock alert
    shot("04_clock_alert")
    key("r")                   # R: the week, on today's bar
    shot("05_week")
    key("Left")                # yesterday, over its limit
    shot("06_yesterday")
    key("Return")              # A: into that day, on its first game
    shot("07_day_games")
    key("Left")
    key("Down")                # the accounts: every one of them first
    key("Right")
    key("Return")              # Alice's week, no limit over it
    shot("08_account")
    key("Left")
    key("Return")              # everyone again
    key("r")                   # the rules
    shot("09_rules")
    key("Return")              # A: Sunday edited with the stick
    key("Up", 2)               # + 30 min
    shot("10_rules_edit")
    key("Return")              # done with Sunday
    key("Down")                # Discard, Save
    key("Right")
    shot("11_rules_changed")
    key("l")                   # the week, and back: the change is still there
    key("r")
    shot("12_rules_kept")
    key("Escape")              # B: Today, then twice to quit: not without a word about the change
    key("Escape", 2)
    wait_until("what is not saved asked about", lambda: logged("not saved, asked"))
    shot("12b_quit_unsaved")
    key("Escape")              # stay
    key("r", 2)                # the rules, the change still there
    key("p")                   # +: saved, controls being paused already
    wait_until("the week written", lambda: logged("week: written"))
    shot("13_rules_saved")
    key("Escape")              # B: Today
    shot("14_back")
    time.sleep(2)           # "Per-day limits applied." still fading on a slow machine
    key("p")                # the seven sections in a sheet
    shot("15_settings")
    key("Down")                # Protection
    key("Return")
    time.sleep(1)
    shot("15b_protection")
    key("Escape")              # B: the sheet again, on Protection
    shot("15c_settings_back")
    key("Down", 4)             # Preferences
    key("Return")
    time.sleep(1)
    shot("16_preferences")     # no Sidebar: the shore has none
    open_prefs("Appearance")
    shot("16b_appearance")
    go_to("Palette", most=6)
    key("Return")
    time.sleep(1)
    shot("17_palettes")        # no Landscape: the shore has its own picture
    key("Down")                # the first one, under Default
    key("Return")
    time.sleep(1)
    chosen = json.load(open(config_file)).get("theme_file") or ""
    if not chosen.startswith("builtin:"):
        fail(f"the palette under Default is {chosen!r}, not one of Aurore's")
    key("Escape", 3)           # Preferences, the sheet, the shore
    shot("17b_palette")        # its colours, the same shore
    key("p")
    key("Down", 5)
    key("Return")
    time.sleep(1)
    open_prefs("Appearance")
    go_to("Appearance", "Up")
    key("Return")
    key("Up", 2)               # its choices: Boréale above Mosaic and Horizon
    key("Return")
    time.sleep(1)              # every screen made again
    shot("18_sidebar")
    for needle in ("horizon: 3 places, 'today' first", "settings: the sections in the sheet", "place 'activity'", "place 'play_timer'", "-> [210 120 120 120 120 120 180]", "week: written"):
        if not logged(needle):
            fail(f"the log has no line for: {needle}")
    finish()
if CADRANLARGE:
    # Larger text: Today still on one screen, the other tabs' tops laid out
    # again, the child screen at its own sizes.
    shot("01_today")
    key("Down")                # Activity
    key("Right")
    shot("03_activity")
    key("Left")
    key("Down")                # Play timer
    key("Right")
    shot("02_play_timer")
    key("Left")
    # The list screens' tiles, cards and notes, and a screen of its own.
    key("Down", steps("play_timer", "console"))
    key("Right")
    shot("05_console")
    key("Left")
    key("Down", steps("console", "preferences"))
    key("Right")
    shot("06_preferences")
    key("Left")
    key("Down", steps("preferences", "about"))
    key("Right")
    shot("07_about")
    open_prefs("Help & diagnostics")
    shot("08_help")            # its title after where it opened from
    key("Escape")
    key("Left")
    key("Up", steps("dashboard", "about"))   # Today
    key("Right")               # Extra time, the hero's first action
    key("Down")                # Stop for today
    key("Right")               # Show the child
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("04_child")
    finish()
if BEDTIME:
    shot("01_today")
    key("Right")               # Extra time, the hero's first action
    key("Down")                # Stop for today
    key("Right")               # Show the child
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("02_child")           # the ring: 1 h until bedtime
    finish()
def look_saved():
    """The look, the palette and the answer to the look screen, as config.json has them."""
    try:
        saved = json.load(open(config_file, encoding="utf-8"))
    except FileNotFoundError:   # being saved: the SD card's rename needs the old one gone first
        return None, None, None
    values = saved.get("look_extra", {}).get("values", {})
    return values.get("kit/appearance"), saved.get("theme_file"), values.get("kit/look_ask")
LANDSCAPE = "@res/themes/landscape/theme.theme"
if FIRSTLOOK:
    wait_until("the look asked", lambda: logged("looks offered, 'horizon' in use (a new install)"))
    time.sleep(1)
    shot("01_looks")           # Horizon first, with the focus
    key("Right", 2)
    shot("02_mosaic")
    key("Return")              # Mosaic: every screen made again, then the first steps
    wait_until("the first steps", lambda: logged("path step 2 of 2: first steps"))
    if logged("LockActivity: opened"):
        fail("a new install without a PIN showed the lock screen")
    time.sleep(1)
    shot("03_first_steps")
    if look_saved() != ("mosaique", LANDSCAPE, "done"):
        fail(f"Mosaic and its palette were not saved: {look_saved()}")
    key("Escape")
    wait_until("the path over", lambda: logged("path done, 2 step(s)"))
    time.sleep(1)
    shot("04_mosaic_home")
    tap(950, 520)              # Preferences
    time.sleep(1)
    open_prefs("Appearance", tapped=True)
    def wear(name, steps, look, palette):
        go_to("Appearance", "Up")   # the short screen is back after a change, on this line
        key("Return")
        key("Up" if steps < 0 else "Down", abs(steps))
        key("Return")
        wait_until(f"{look} saved", lambda: look_saved()[:2] == (look, palette))
        time.sleep(1.5)        # every screen made again
        shot(name)
    wear("05_boreale", -1, "boreale", LANDSCAPE)   # and still in Preferences, on Appearance
    wear("06_horizon", 2, "horizon", "")   # its own landscape, never the palette's
    wear("07_mosaic_again", -1, "mosaique", LANDSCAPE)
    finish()
if UPGRADE140:
    wait_until("what's new", lambda: logged("path step 1 of 3: what's new"))
    time.sleep(1)
    shot("01_whats_new")
    if look_saved()[0] is not None:
        fail("the look was changed before anything was chosen")
    key("Escape")
    wait_until("the look asked", lambda: logged("looks offered, 'boreale' in use (an update)"))
    time.sleep(1)
    shot("02_looks")
    key("Return")              # Horizon
    wait_until("where the settings went", lambda: logged("path step 3 of 3: moved"))
    time.sleep(1.5)
    shot("02b_moved")
    key("Escape")              # B goes on too
    wait_until("the path over", lambda: logged("path done, 3 step(s)"))
    time.sleep(1.5)
    shot("03_horizon")
    if look_saved()[:2] != ("horizon", ""):
        fail(f"Horizon was not saved: {look_saved()}")

    def next_starts():
        """The same file again, the look kept with B; then a start with nothing to ask."""
        def start(name, keys):
            path = os.path.join(OUT, name + ".log")
            with open(path, "w") as run_log:
                p = subprocess.Popen(cmd, cwd=run_dir, env=env, stdout=run_log, stderr=subprocess.STDOUT, start_new_session=True)
                def said(text, seconds=20):
                    end = time.time() + seconds
                    while time.time() < end and text not in open(path, encoding="utf-8", errors="replace").read():
                        time.sleep(0.2)
                    return text in open(path, encoding="utf-8", errors="replace").read()
                if not said("start-up steps over"):
                    fail(f"{name}: the start-up did not end")
                time.sleep(1.5)
                for k in keys:
                    key(k)
                    time.sleep(1)
                subprocess.run(IM + ["import", "-window", "root", os.path.join(OUT, name + ".png")], env=env)
                os.killpg(p.pid, signal.SIGTERM)
                p.wait()
            newest = max(glob.glob(os.path.join(logs_dir, "sessions", "session_*.txt")))
            return open(newest, encoding="utf-8", errors="replace").read()
        shutil.copy(CONFIG_140, config_file)
        text = start("04_kept", ["Escape", "Escape", "Escape"])
        if "looks offered" not in text or look_saved() != (None, "", "done"):
            fail(f"the look of 1.4.0 was not kept as it was: {look_saved()}")
        text = start("05_not_asked", [])
        if "looks offered" in text or "path step" in text:
            fail("the look was asked twice, or the settings said to have moved twice")
    finish(next_starts)
if HELP:
    MARK = (373, 496)
    # The help of a setting: the "?" beside its name, ZL and a touch open it,
    # OK, B and ZL close it, and nothing is changed on the way.
    def helped(name, n=1):
        wait_until(f"the help {name} opened {n} time(s)",
                   lambda: sum(t.endswith(f"setting help opened: playguard/help/{name}") for t in journal_text().splitlines()) == n)
    key("Down", steps("dashboard", "play_timer"))
    key("Right")
    shot("01_play_timer")
    go_to("When the time is up", "Up")   # the tab opens on the clock's line, in amber
    shot("02_line")            # "?" after the name, Help in the hints
    zl()
    helped("time_up")
    shot("03_help")
    zl()                       # the button that opened it closes it
    tap(*MARK)                 # the mark: its help, not what the line does
    helped("time_up", 2)
    key("Escape")
    shot("03b_touch")
    if logged("time-up"):
        fail("a touch on the mark pressed the line")
    go_to("Weekly limit", "Up")
    zl()
    helped("week_budget")
    shot("04_parts")           # what it does, what it needs
    key("Return")              # OK
    shot("05_back")            # the line kept the focus

    # Protection's "Block all games": its switch only moves once the change is
    # confirmed and made; then the Play timer says so, its days leading here.
    def lock_kept():
        return json.load(open(os.path.join(nand_dir, "state.json"))).get("console_lock")
    key("Left")
    key("Down", steps("play_timer", "protection"))
    key("Right")
    go_to("Block all games")
    zl()
    helped("console_lock")
    key("Escape")
    key("Return")
    shot("06_block_confirm")
    key("Escape")
    if lock_kept():
        fail("the games are blocked though the confirmation was cancelled")
    key("Return")
    key("Right")
    key("Return")
    wait_until("all games blocked", lock_kept)
    time.sleep(4.5)            # the toast gone
    shot("07_blocked")
    key("Left")
    key("Up", steps("play_timer", "protection"))
    key("Right")
    go_to("Per-day limits", "Up")
    shot("08_timer_blocked")
    key("Return")              # to Protection, on the switch
    wait_until("Protection on the switch", lambda: focused() == "Block all games")
    finish()
if BREAKS:
    rules_file = os.path.join(nand_dir, "rules.json")
    def rules():
        try:
            return json.load(open(rules_file))
        except (OSError, ValueError):
            return None
    key("Down", steps("dashboard", "play_timer"))
    key("Right")
    go_to("Eye-care pauses", "Up")   # the tab opens on the clock's line, in amber
    shot("01_timer_line")       # Play timer, the line for the pauses: no agent to give them, it offers to install it
    put_agent()
    time.sleep(6)               # Play timer reads the console again every 5 s
    key("Return")
    shot("02_off")              # the screen: off, no length to choose
    key("Return")               # Remind me after
    shot("03_picker")           # Off, 30, 45, 60, 90, Other…
    shutil.rmtree(AGENT_DIR)    # gone since: said once the pauses are on
    key("Down", 2)              # 45 min
    key("Return")
    time.sleep(1)
    r = rules()
    if not r or r.get("breaks") != {"interval": 45, "pause": 5} or len(r.get("nominal", [])) != 7 or r.get("active") is not True:
        fail("rules.json is not the console's week with the pauses every 45 min: %r" % (r,))
    shot("04_on_no_agent")      # on: 45 min, a 5 min pause; says the agent is not installed
    key("Down")                 # A pause lasts at least
    key("Return")
    key("Down")                 # 10 min
    key("Return")
    time.sleep(1)
    if rules()["breaks"] != {"interval": 45, "pause": 10}:
        fail("the pause is not 10 min in rules.json: %r" % (rules(),))
    # The agent rewrites the key on an order from Home Assistant, and is installed.
    put_agent()
    r = rules()
    r["breaks"] = {"interval": 60, "pause": 15}
    json.dump(r, open(rules_file, "w"))
    key("Escape")               # the screen is read again when it opens
    key("Return")
    time.sleep(1)
    shot("05_adopted")          # 1 h and 15 min: the file's, not a copy kept
    key("Return")               # Remind me after: Off, which turns the pauses off
    key("Up", 3)
    key("Return")
    time.sleep(1)
    if "breaks" in rules():
        fail("the pauses are off but rules.json still has them: %r" % (rules(),))
    if rules().get("nominal") != r["nominal"]:
        fail("the week the parent set changed")
    shot("06_off_again")
    finish()
if FIRSTREAD:
    if not logged("a long operation shown on a whole screen", wait=30):
        fail("not logged: a long operation shown on a whole screen")
    time.sleep(9)              # a few games named, the ring under way
    shot("01_first_read")
    key("Return")              # A: goes on without waiting
    if not logged("the screen left: asked", wait=10):
        fail("not logged: the screen left: asked")
    if not logged("a long operation shown on a card", wait=10):
        fail("not logged: a long operation shown on a card")
    shot("02_first_read_card")
    # Then the installed games' check, still under way: its card in turn.
    if not logged("shown on a card: Reading your installed games", wait=40):
        fail("the installed games' check was not shown")
    time.sleep(2)
    shot("03_games_check_card")
    finish()
if QUIT_CHECK:
    # Closed while the console checks a game's data, minutes for a big game:
    # the check stops there, it is not left running (check_nothing_left).
    key("Down", steps("dashboard", "console"))
    key("Right")
    go_to("Installed games")
    key("Return")
    go_to("Check these 2 games")
    key("Return")               # some 4 s a game here
    shot("01_verifying")        # game 1 of 2
    finish()
if ALARM:
    # Turned back on by itself, said and recorded, and the console locked again.
    wait_until("the alarm turned back on", lambda: '"Time\'s up" alarm turned on.' in messages())
    def alarm_recorded():
        try:
            entries = json.load(open(os.path.join(nand_dir, "history.json"))).get("entries", [])
        except (OSError, ValueError):
            return False
        return any(e.get("kind") == "alarm" and e.get("source") == "keep_alarm" and e.get("after") == [0] for e in entries)
    wait_until("the alarm's history entry", alarm_recorded)
    if json.load(open(config_file)).get("relock_pending"):
        fail("the console was not locked again after the alarm was turned on")
    time.sleep(4.5)            # the toast gone
    shot("01_overview_over")   # Today: the time over the limit, not a time left
    key("Down", 2)             # Play timer: the state line and the banner say so; its pill, not Today's
    shot("02_play_timer_over")
    key("Right")
    go_to("Advanced")
    key("Return")
    shot("02_advanced_alarm_stays")   # no switch for the alarm, and why
    key("Escape")

    # The other way round: suspending, the alarm can be turned off; choosing
    # the warning again must turn it on, before the choice is written.
    def confirmed(what, kinds):
        key("Right")           # Unlock and apply
        key("Return")
        def recorded():
            try:
                entries = json.load(open(os.path.join(nand_dir, "history.json"))).get("entries", [])
            except (OSError, ValueError):
                return False
            return [(e.get("kind"), e.get("after")) for e in entries[-len(kinds):]] == kinds
        wait_until(what, recorded)
    def choose_time_up(choice, direction):
        go_to("When the time is up", "Up")
        key("Return")
        go_to(choice, direction=direction)
        key("Return")
    choose_time_up("Suspend the software", "Up")
    confirmed("the console suspending again", [("time_up", [0])])
    go_to("Advanced")
    key("Return")
    go_to('"Time\'s up" alarm')
    key("Return")
    confirmed("the alarm turned off", [("alarm", [1])])
    key("Escape")
    choose_time_up("Warning only", "Down")
    shot("02_warning_turns_alarm_on")   # the confirmation says that the alarm comes on
    confirmed("the alarm on with the warning", [("alarm", [0]), ("time_up", [1])])
    time.sleep(4.5)            # the toast gone
    key("Left", 2)             # the sidebar
    key("Up")                  # Today again
    key("Right")               # Extra time, the hero's first action
    key("Down")                # Stop for today
    key("Right")               # Show the child
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("03_child_over")      # its ring: time up, not the whole limit left
    finish()
if SYSNOTES:
    def wait_logged(text, what):
        for _ in range(60):
            if logged(text):
                return
            if not alive():
                fail(f"app exited while waiting for {what}")
            time.sleep(0.5)
        fail(f"no {what} in 30 s")
    wait_logged("release notes: lists kept", "release lists from the start-up check")
    key("Down", steps("dashboard", "console"))
    key("Right")
    shot("01_tools_console")   # System versions says in amber which have news
    key("Up")                  # from Installed games, which the bell marks
    open_prefs("System versions")
    shot("01b_versions")       # the firmware 2 versions behind, and 23.0.1 needs hekate 6.5.4 first
    go_to("Firmware")
    key("Return")
    wait_logged("release notes: firmware fetched", "firmware notes")
    shot("02_firmware_next")   # the closest newer one, 23.0.0: security fixes, parental controls changed
    key("Right")               # 23.0.1, the newest: what it needs first, AIO Switch Updater and Daybreak
    key("Return")
    shot("02b_firmware_newest")
    key("Left", 2)             # the installed one's tab: no advice, no update buttons
    key("Return")
    shot("03_firmware_installed")
    key("Escape")
    key("Down")                # Atmosphère
    key("Return")
    # Its list came with the start-up check, today: shown, not fetched again.
    wait_logged("release notes: atmosphere opened", "Atmosphère notes")
    shot("04_atmosphere")
    key("Escape")
    key("Down")                # hekate
    key("Return")
    wait_logged("release notes: hekate opened", "hekate notes")
    shot("05_hekate")
    key("Escape")
    key("Down")                # sys-patch
    key("Return")
    wait_logged("release notes: syspatch opened", "sys-patch notes")
    shot("05_syspatch")        # 1.6.3.0, newer than the installed 1.6.2.3
    # PlayGuard's own, from Help and about › Version (its first line): the closest
    # newer one first.
    key("Escape", 2)           # System versions, Console
    key("Left")
    key("Down", steps("console", "about"))
    key("Right")
    key("Return")
    wait_logged("release notes: playguard fetched", "PlayGuard notes")
    shot("06_playguard_next")  # 1.1.0, newer: its highlights and changes, not its download or install lines
    key("Down")                # the first chip of its parts
    shot("06b_playguard_chips")
    key("Return")              # A: its card
    key("Down")
    shot("06c_playguard_part")
    key("l")                   # L from a chip, which goes with these notes: the installed one's tab
    shot("07_playguard_installed")

    def check_cache():
        if logged("release notes: atmosphere fetched") or logged("release notes: hekate fetched") or \
                logged("release notes: syspatch fetched"):
            fail("Atmosphère's, hekate's or sys-patch's notes fetched again on the day of the start-up check")
        try:
            kept = json.load(open(notes_cache))
        except (OSError, ValueError) as e:
            fail(f"the release notes were not kept: {e}")
        ams_kept = {r["version"]: r for r in kept["atmosphere"]["releases"]}
        if ams_kept.get("1.12.1", {}).get("supports") != "23.0.0" or "And the following" in ams_kept["1.12.1"]["notes"]:
            fail("Atmosphère 1.12.1 kept wrong: " + repr(ams_kept.get("1.12.1")))
        hek = {r["version"]: r for r in kept["hekate"]["releases"]}
        if hek.get("6.5.4", {}).get("supports") != "23.0.1" or "FAQ" in hek["6.5.4"]["notes"]:
            fail("hekate 6.5.4 kept wrong: " + repr(hek.get("6.5.4")))
        fw = {r["version"]: r for r in kept["firmware"]["releases"]}
        for v in ("22.5.0", "23.0.0", "23.0.1"):
            if not fw.get(v, {}).get("notes"):
                fail(f"no notes kept for firmware {v}")
        if not fw["23.0.0"].get("security") or not fw["23.0.0"].get("pctl") or fw["23.0.1"].get("security"):
            fail("firmware 23.0.0 / 23.0.1 flags kept wrong")
        sp = {r["version"]: r for r in kept.get("syspatch", {}).get("releases", [])}
        if "1.6.3.0" not in sp or "1.6.2.3" not in sp:
            fail("sys-patch releases kept wrong: " + repr(sorted(sp)))
        pg_kept = {r["version"]: r for r in kept.get("playguard", {}).get("releases", [])}
        pg_notes = pg_kept.get("1.1.0", {}).get("notes", "")
        if "When time is up" not in pg_notes or "Download" in pg_notes or "Install" in pg_notes or "#134" in pg_notes:
            fail("PlayGuard 1.1.0 kept wrong: " + repr(pg_kept.get("1.1.0")))
    finish(check_cache)
if AGENTLATEST:
    time.sleep(3)
    key("Down", steps("dashboard", "console"))
    key("Right")
    shot("01_tools_console")
    key("Up")                  # from Installed games, which the bell marks
    open_prefs("System versions")
    shot("01b_versions")       # from latest.conf: Atmosphère 1.12.2, hekate 6.5.5, firmware 23.0.1
    key("Escape")
    if logged("system update check"):
        fail("PlayGuard checked for updates itself with the agent's reading less than a day old")
    # The clocks the agent compared: 4 s ahead, which the bell does not tell and
    # the Network clock screen says, with the server it is against.
    if not logged("check: 4 s off", wait=10):
        fail("the agent's clock reading was not taken at start-up")
    key("Left")
    key("Up", steps("play_timer", "console"))
    key("Right")
    go_to("Network clock")
    key("Return")
    time.sleep(1)              # the screen's own entrance over
    shot("02_clock_gap")
    finish()
if LATESTKEPT:
    time.sleep(3)
    key("Down", steps("dashboard", "console"))
    key("Right")
    shot("01_console_kept")
    key("Up")                  # from Installed games, which the bell marks
    open_prefs("System versions")
    shot("01b_versions_kept")  # from the cache: Atmosphère 1.12.2, firmware 23.5.0 in amber
    if logged("system update check"):
        fail("PlayGuard checked for updates itself with its own check less than a day old")
    finish()
if ACTIVITY_IMPORT:
    # Activity › Import: the made-up spreadsheet in the import folder (old-console.csv), the
    # preview, the batch it makes, then the batch taken out again.
    time.sleep(3)
    nand_activity = os.path.join(run_dir, "playguard_data", "nand")
    def batch_rows():
        found = []
        for root, _, names in os.walk(nand_activity):
            if os.path.basename(root) != "activity":
                continue
            for n in names:
                if n.endswith(".json"):
                    with open(os.path.join(root, n), encoding="utf-8") as f:
                        found += [r for r in json.load(f).get("rows", []) if r.get("source", "").startswith("import:")]
        return found
    # The console's older play log (198 to 200 days ago) is in the archive,
    # for every account and for Alice, sphaira's forwarder on no account.
    def journal_rows():
        found = []
        for name in os.listdir(os.path.join(nand_dir, "activity")):
            if name.endswith(".json"):
                with open(os.path.join(nand_dir, "activity", name), encoding="utf-8") as f:
                    found += json.load(f).get("rows", [])
        days = [time.strftime("%Y-%m-%d", time.gmtime(int(env["PLAYGUARD_SIM_NOW"]) - d * 86400)) for d in range(196, 203)]
        return sorted((r.get("account", ""), r["title_id"][:2], r["seconds"]) for r in found if r["date"] in days)
    want = [("", "01", 3600)] * 3 + [("", "05", 3600)] + [("Alice", "01", 3600)] * 3
    if journal_rows() != want:
        fail("the older play log is not in the archive: " + repr(journal_rows()))
    if not os.path.exists(os.path.join(nand_dir, "play_journal.json")):
        fail("how far the play log was read was not noted")
    key("Down", steps("dashboard", "activity"))
    key("Right")               # Every account, the first chip
    key_to_end("Right")        # the row's last chip: Export
    key("Left")                # Import
    key("Return")              # the files of the folder, then Imports made
    shot("01_activity_import_files")
    key("Return")              # old-console.csv
    shot("02_activity_import_preview")
    key("Right")               # Import (Cancel has the focus)
    key("Return")
    time.sleep(2)
    shot("03_activity_imported")
    rows = batch_rows()
    if len(rows) < 10:
        fail("the import did not land in the archive: %d rows" % len(rows))
    key_to_end("Right")
    key("Left")
    key("Return")
    key("Down")                # Imports made (the file stays listed above it)
    key("Return")
    shot("04_activity_batches")
    key("Return")              # the batch
    shot("05_activity_batch_remove")
    key("Right")               # Remove
    key("Return")
    time.sleep(2)
    shot("06_activity_batch_removed")
    if batch_rows():
        fail("the batch was not taken out of the archive")
    if journal_rows() != want:     # the log read again in full: nothing twice
        fail("the play log read again changed the archive: " + repr(journal_rows()))
    finish()
if FULL_BACKUP:
    # Backups › Full backup: everything saved in one file, read here as any zip; then three files made
    # from it: a damaged one and one of a newer version, both refused, and another console's, restored
    # (its accounts, what it changes, the parts; it was linked, so how to link again is said), the state
    # before kept and nothing secret in any file.
    time.sleep(3)
    def read_pack(path):
        with zipfile.ZipFile(path) as z:
            files = {n: z.read(n) for n in z.namelist()}
        return json.loads(files.pop("manifest.json")), files
    def write_pack(name, manifest, files):
        manifest = dict(manifest, files=[{"name": n, "size": len(d), "sha256": hashlib.sha256(d).hexdigest()} for n, d in files.items()])
        with zipfile.ZipFile(os.path.join(full_dir, name), "w", zipfile.ZIP_DEFLATED) as z:   # as a computer packs it
            z.writestr("manifest.json", json.dumps(manifest))
            for n, d in files.items():
                z.writestr(n, d)
    def packs(prefix):
        return sorted(n for n in os.listdir(full_dir) if n.startswith(prefix)) if os.path.isdir(full_dir) else []
    key("Down", steps("dashboard", "backups"))
    key("Right")
    open_prefs("Full backup")
    go_to("Restore from a file…")
    shot("01_history")
    key("Return")              # none yet: said, with the folder
    shot("02_none")
    key("Return")
    go_to("Save everything in one file", "Up")
    key("Return")
    wait_until("the full backup", lambda: packs("playguard_"), 20)
    time.sleep(1)
    shot("03_saved")
    mine = packs("playguard_")[0]
    manifest, files = read_pack(os.path.join(full_dir, mine))
    # No console id in the simulator (set:sys is a console's): none is made up, and the restore asks.
    if manifest["schema"] != 1 or manifest["about"]["system"] != "sysmmc" or manifest["about"]["console"]:
        fail(f"the backup's manifest is not as expected: {manifest}")
    for want in ("settings.json", "controls.json", "accounts.json", "totals.json", "systems/sysmmc/game_names.json"):
        if want not in files:
            fail(f"{want} is not in the backup: {sorted(files)}")
    totals = json.loads(files["totals.json"])["titles"]
    if not any(t["account"] == "Alice" and t["seconds"] for t in totals):
        fail("the totals per account are not in the backup")
    for n, d in files.items():
        if b"pin_" in d or b"token" in d or b"ntp_server" in d:
            fail(f"{n} holds what a backup leaves out")
    # Another console's: 40 days of play there, more than its dated days say, a game renamed otherwise,
    # an account of another name, other settings.
    game = next(t["title_id"] for t in totals if t["name"] == "Star Kart Racers")
    now = int(env["PLAYGUARD_SIM_NOW"])
    rows = [{"date": time.strftime("%Y-%m-%d", time.gmtime(now - d * 86400)), "title_id": game, "name": "Star Kart Racers",
             "account": a, "seconds": 1800, "source": "console"} for d in range(300, 340) for a in ("", "Lilou")]
    theirs = dict(files)
    theirs["accounts.json"] = json.dumps({"schema": 1, "accounts": [{"uid": "0" * 31 + "7", "nickname": "Lilou"}]}).encode()
    theirs["totals.json"] = json.dumps({"schema": 1, "titles": [
        {"title_id": game, "name": "Star Kart Racers", "account": a, "seconds": 180000, "launches": 90, "first": 0, "last": 0} for a in ("", "Lilou")]}).encode()
    for n in [n for n in theirs if n.startswith("systems/sysmmc/activity/")]:
        del theirs[n]
    for year in sorted({r["date"][:4] for r in rows}):
        theirs[f"systems/sysmmc/activity/{year}.json"] = json.dumps({"schema": 1, "rows": [r for r in rows if r["date"][:4] == year]}).encode()
    theirs["systems/sysmmc/game_names.json"] = json.dumps({"schema": 1, "titles": {
        game.upper(): {"name": "The karts", "original": "Star Kart Racers"}, "050537E2542E2000": {"name": "My files", "original": "sphaira"}}}).encode()
    settings = dict(json.loads(files["settings.json"]), extra_amounts=[10, 20, 30], games_grid=False)
    theirs["settings.json"] = json.dumps(settings).encode()
    there = dict(manifest, about=dict(manifest["about"], console="another-console", linked="1"),
                 created="2026-11-02 19:05")
    write_pack("playguard_20990103_000000.zip", dict(there, schema=2), theirs)
    with open(os.path.join(full_dir, mine), "rb") as f:
        whole = f.read()
    with open(os.path.join(full_dir, "playguard_20990102_000000.zip"), "wb") as f:
        f.write(whole[:len(whole) * 2 // 3])
    write_pack("playguard_20990101_000000.zip", there, theirs)
    go_to("Restore from a file…")
    key("Return")
    shot("04_files")
    key("Return")              # the newer version's
    time.sleep(1)
    shot("05_newer")
    key("Return")
    key("Return")
    key("Down")
    key("Return")              # the damaged one
    time.sleep(1)
    shot("06_damaged")
    key("Return")
    if packs("before_restore_"):
        fail("a refused file touched the SD card")
    key("Return")
    key("Down", 2)
    key("Return")              # the other console's
    time.sleep(1)
    shot("07_whose")           # this console's, or another's?
    key("Down")
    key("Return")
    time.sleep(2)
    shot("08_accounts")
    key("Up")                  # Lilou: nobody of that name here
    key("Return")
    go_to("Alice")
    shot("09_account_pick")
    key("Return")
    time.sleep(1)
    key("Down")                # Continue
    key("Return")
    time.sleep(2)
    shot("10_summary")
    key("Right")
    key("Return")
    time.sleep(1)
    shot("11_parts")
    key_to_end("Down")
    key("Return")              # Restore the chosen ones
    shot("12_confirm")
    key("Right")
    key("Return")
    wait_until("the state kept before the restore", lambda: packs("before_restore_"), 20)
    wait_until("the restore", lambda: "The karts" in open(names_file, encoding="utf-8").read(), 20)
    wait_log("how to link again", "how to link again is told")
    time.sleep(2)
    shot("13_restored")        # it was linked, this one is not: how to link again
    if os.path.exists(os.path.join(nand_dir, "group.json")):
        fail("a restore wrote a group")
    key("Return")
    kept, before_files = read_pack(os.path.join(full_dir, packs("before_restore_")[0]))
    if b"File manager" not in before_files["systems/sysmmc/game_names.json"] or b"The karts" in before_files["systems/sysmmc/game_names.json"]:
        fail("the state kept is not the one before the restore")
    names = {t: e["name"] for t, e in json.load(open(names_file, encoding="utf-8"))["titles"].items()}
    if names != {game.upper(): "The karts", "050537E2542E2000": "My files"}:
        fail(f"the names were not put back: {names}")
    brought = []
    for n in os.listdir(os.path.join(nand_dir, "activity")):
        if n.endswith(".json"):
            brought += [r for r in json.load(open(os.path.join(nand_dir, "activity", n), encoding="utf-8"))["rows"] if r["source"].startswith("import:")]
    if len(brought) != 80 or {r.get("account", "") for r in brought} != {"", "Alice"}:
        fail(f"the play history did not come back as an import: {len(brought)} rows, {({r.get('account', '') for r in brought})}")
    carried = json.load(open(os.path.join(nand_dir, "carried_play.json"), encoding="utf-8"))["rows"]
    if sorted((r.get("account", ""), r["seconds"]) for r in carried) != [("", 108000), ("Alice", 108000)]:
        fail(f"the time before the dated history is not as expected: {carried}")
    config = json.load(open(config_file, encoding="utf-8"))
    if config.get("extra_amounts") != [10, 20, 30] or config.get("games_grid") is not False:
        fail("the settings were not put back")
    # Seen in Activity: the total with the other console's part.
    key("Escape", 2)           # the result, Full backup
    key("Left")
    key("Up", steps("activity", "backups"))
    key("Right")
    time.sleep(1)
    shot("14_activity")
    finish()
if LINKED_APPS:
    # Connections › Linked apps: the request allowed, then Apps and companions.
    time.sleep(3)
    grants = os.path.join(run_dir, "playguard_data", "sd", "config", "boreale", "relay-grants.json")
    key("Down", steps("dashboard", "connections"))
    key("Right")
    go_to("Linked apps")
    shot("01_connections")
    key("Return")
    time.sleep(2)
    shot("02_linked_apps")
    key("Return")              # the request waiting
    time.sleep(1)
    shot("03_request")
    go_to("Allow")
    key("Return")
    time.sleep(1)
    shot("04_allow_ask")
    key("Right")
    key("Return")
    time.sleep(2)
    shot("05_allowed")
    with open(grants, encoding="utf-8") as f:
        if not json.load(f)["apps"].get("chores", {}).get("allowed"):
            fail("the request was not allowed in relay-grants.json")
    key("Escape")
    time.sleep(1)
    go_to("Bedside Lamp")      # the allowed one: its activity and the agent's lines
    key("Return")
    time.sleep(2)
    shot("05b_activity")
    key("Escape")
    key("Escape")
    go_to("Apps and companions")
    key("Return")
    time.sleep(2)
    shot("06_works_with")
    finish()
if SERVER_BACKUP:
    # Connections › Lantern server: found, signed in to twice (the first access is without the right to
    # app backups), the phrase written down and checked, a backup sent, restored, then everything stopped.
    time.sleep(3)
    def openssl(*args, data):
        return subprocess.run(["openssl", *args], input=data, capture_output=True, check=True).stdout
    def phrase():
        """The recovery phrase on the screen, from the key this simulated console keeps sealed: opened as
        util/secret_box.cpp does, written as the SDK's SaveKey::phrase()."""
        with open(os.path.join(data_dir, "device.key"), "rb") as f:
            console = f.read()
        vault = json.load(open(vault_file, encoding="utf-8"))
        box = base64.b64decode(next(k["key"] for k in vault["keys"] if k["id"] == vault["current"])[len("v1:"):])
        sealed_by = hmac.new(console, b"boreale secret box: encrypt", hashlib.sha256).digest()[:16]
        raw = openssl("enc", "-d", "-aes-128-ctr", "-K", sealed_by.hex(), "-iv", box[:16].hex(), data=box[16:-32])
        bits = int.from_bytes(raw + hashlib.sha256(b"lantern-save-key" + raw).digest()[:3], "big")
        text = "".join("23456789ABCDEFGHJKLMNPQRSTUVWXYZ"[bits >> 5 * (55 - i) & 31] for i in range(56))
        return [text[i:i + 4] for i in range(0, 56, 4)]
    def kept():
        return sorted(n for n in os.listdir(shelf_dir) if n.endswith(".bak")) if os.path.isdir(shelf_dir) else []
    key("Down", steps("dashboard", "connections"))
    key("Right")
    go_to("Lantern servers")
    shot("01_history")
    key("Return")              # the list: none yet
    pause(KEY_BEFORE)
    shot("01_no_server")
    key("Return")              # Find on this network
    time.sleep(1.5)
    shot("03_found")
    key("Return")
    time.sleep(1.5)
    shot("04_sign_in")
    wait_log("the sign-in", "signed in, uid kept", 15)
    time.sleep(1)
    shot("05_signed_in")
    key("Return")
    time.sleep(2)
    shot("05b_list")
    server_page()
    go_to("Encrypted backups")
    shot("06_offered")
    key("Return")
    time.sleep(2)
    shot("07_sign_in_again")
    key("Return")
    time.sleep(6)
    shot("08_no_backup")
    key("Return")              # Back up now
    time.sleep(1)
    shot("10_agree")
    key("Right")
    key("Return")
    time.sleep(1.5)
    words = phrase()
    shot("11_phrase")
    key("Return")              # I have written it down
    time.sleep(1)
    shot("12_check")
    def type_group(text):
        key("Return")
        time.sleep(1)
        for c in text:
            key(c)
        key("Return")
        time.sleep(1)
    for _ in range(3):         # a wrong one first: what it says names the group asked for
        type_group("2222")
        asked = re.search(r"not group (\d+)", messages()[-1])
        if not asked:
            fail(f"a wrong group of the phrase was not refused: {messages()[-1]!r}")
        key("Return")
        type_group(words[int(asked.group(1)) - 1])
    time.sleep(2)
    shot("12b_sending")        # how far it is, and what it holds
    key("Escape")              # left: it goes on
    time.sleep(1)
    key("Return")
    time.sleep(1)
    shot("12c_back_to_it")
    wait_until("the backup sent", lambda: len(kept()) == 1)
    time.sleep(2)
    shot("13_sent")            # the outcome stays on the screen until Back
    if len(kept()) != 1:
        fail(f"not one backup on the server: {kept()}")
    with open(os.path.join(shelf_dir, kept()[0]), "rb") as f:
        sent = f.read()
    # What the server got: the encrypted container, naming nothing of what it holds.
    for word in (b"PK\x03\x04", b"manifest.json", b"controls.json", b"Alice", b"Karts"):
        if word in sent:
            fail(f"the backup on the server can be read: it holds {word!r}")
    agreed = json.load(open(os.path.join(data_dir, "backups.json"), encoding="utf-8"))
    if not agreed.get("server") or not agreed.get("sent") or not agreed.get("print"):
        fail(f"the backup sent was not noted: {agreed}")
    key("Return")              # Back: the server's page, then the backups again
    time.sleep(1)
    key("Return")
    time.sleep(2)
    shot("13b_backups")
    key("Down", 3)
    key("Left")                # the backup
    key("Return")
    time.sleep(1)
    shot("14_the_backup")
    go_to("See what it holds")
    key("Return")
    time.sleep(2)
    shot("14b_contents")
    key("Return")              # OK
    time.sleep(1)
    suspended = os.path.join(shelf_dir, "suspended")
    with open(suspended, "w", encoding="utf-8") as f:
        json.dump({"reason": "The invoice of the shared shelf is still open.", "language": "en",
                   "until": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime(time.time() + 7 * 86400))}, f)
    key("Escape")              # the server's page, then the backups again
    time.sleep(1)
    key("Return")
    time.sleep(2)
    shot("14c_suspended")
    os.remove(suspended)
    key("Return")              # Try again
    time.sleep(2)
    shot("14d_lifted")
    # A server that asks what the backups hold: said on the screen, chosen part by part.
    asks = os.path.join(shelf_dir, "asks")
    with open(asks, "w", encoding="utf-8") as f:
        f.write("proposed")
    key("Escape")              # the server's page, then the backups again
    time.sleep(1)
    key("Return")
    time.sleep(2)
    shot("14e_asked")          # nothing said yet: a server that only proposes it
    key("Down")                # What my backups hold, under Back up now
    key("Return")
    time.sleep(1.5)
    shot("14f_parts")          # the focus on Save
    key("Left")                # the kinds of data
    time.sleep(1)
    key("Return")              # one left out: the older backups are said to go
    time.sleep(1)
    shot("14g_part_out")
    key("Return")              # and back
    time.sleep(1)
    key("Right")               # Save
    key("Return")
    time.sleep(1.5)
    shot("14h_told")
    agreed = json.load(open(os.path.join(data_dir, "backups.json"), encoding="utf-8"))
    if agreed.get("answered") != "proposed" or agreed.get("tell") is not True or agreed.get("left_out"):
        fail(f"the choice of what the backups hold was not noted: {agreed}")
    os.remove(asks)
    key("Escape")
    time.sleep(1)
    key("Return")
    time.sleep(2)
    key("Down", 3)
    key("Left")
    key("Return")
    time.sleep(1)
    key("Return")              # Restore this backup
    time.sleep(1)
    shot("15_restore_ask")
    key("Down", 3)
    key("Return")              # the chosen names left where they are: only the rest is downloaded
    time.sleep(1)
    shot("15b_names_out")
    key("Right")
    key("Return")
    time.sleep(4)
    if not os.path.exists(os.path.join(shelf_dir, "ranged")):
        fail("a restore in part did not download by ranges")
    shot("16_whose")           # PlayGuard's own restore from here (the full_backup scenario's)
    key("Return")              # this console's
    time.sleep(2)
    shot("17_summary")
    key("Right")
    key("Return")
    time.sleep(1)
    shot("18_parts")
    key_to_end("Down")
    key("Return")              # Restore the chosen ones
    time.sleep(1)
    shot("19_confirm")
    key("Right")
    key("Return")
    time.sleep(3)
    shot("20_nothing_to_change")
    key("Return")
    # As the next start finds them, put back once this run is over; with the server's own list of accesses, from
    # which disconnecting takes this one.
    signed = {}
    for name in ("servers.json", "lantern.json", "backups.json", "sim_lantern/state.json"):
        with open(lantern_file(data_dir, name), "rb") as f:
            signed[name] = f.read()
    key("Down", 3)             # Stop the backups
    key("Return")
    time.sleep(1)
    shot("21_stop")
    key("Return")              # those on the server are kept
    time.sleep(3)
    shot("22_stopped")
    if os.path.exists(os.path.join(data_dir, "backups.json")) and json.load(open(os.path.join(data_dir, "backups.json"), encoding="utf-8")).get("server"):
        fail("the backups are still agreed to after Stop")
    if len(kept()) != 1:
        fail("Stop erased the backup it was to keep")
    key("Escape")              # the server's page
    time.sleep(1)
    before_leaving = kept()
    # Another Boréale app's server in the shared list: this one is renamed, the other moved to another
    # address and used here instead, then this one removed, which keeps the other.
    other = "aaaaaaaaaaaaaaaa"
    def listed():
        with open(lantern_file(data_dir, "servers.json"), encoding="utf-8") as f:
            return json.load(f).get("servers", [])
    with open(lantern_file(data_dir, "servers.json"), encoding="utf-8") as f:
        shared = json.load(f)
    mine = shared["servers"][0]["id"]
    shared["servers"].append({"id": other, "name": "Office shelf", "lan_url": "https://office.example.org"})
    with open(lantern_file(data_dir, "servers.json"), "w", encoding="utf-8") as f:
        json.dump(shared, f)
    key("Escape")              # the list
    time.sleep(3)
    shot("23_two_servers")
    server_page()              # the first card: this one
    go_to("Name", "Down")
    key("Return")
    time.sleep(1)
    for _ in range(40):
        key("BackSpace")
    for c in "attic":
        key(c)
    key("Return")
    time.sleep(1.5)
    shot("23b_renamed")
    wait_until("the new name in servers.json", lambda: listed()[0].get("name") == "attic")
    key("Escape")
    time.sleep(1)
    key("Down")                # the other one's card
    key("Return")
    time.sleep(1.5)
    shot("23c_other_server")
    go_to("Addresses")
    key("Return")
    time.sleep(1)
    key("Return")              # On this network
    time.sleep(1)
    for _ in range(60):
        key("BackSpace")
    pause(KEY_BEFORE)          # typed: ":" and "/" need their Shift
    subprocess.run(["xdotool", "type", "--delay", "60", "https://office2.example.org"], env=env)
    time.sleep(1)
    key("Return")
    time.sleep(1.5)
    shot("23d_address")
    wait_until("the new address in servers.json", lambda: listed()[1].get("lan_url") == "https://office2.example.org")
    key("Escape")              # the addresses
    time.sleep(1)
    key("Escape")              # the list
    time.sleep(1)
    key("Return")              # this one's page again
    time.sleep(1.5)
    go_to("Remove this server")
    key("Return")
    time.sleep(1)
    shot("24_remove_ask")
    key("Right")
    key("Return")
    time.sleep(3)
    shot("25_removed")
    left = [s["id"] for s in listed()]
    if left != [other]:
        fail("removing did not leave the other app's server alone: " + repr(left))
    if mine in left or kept() != before_leaving:
        fail("removing changed the backups on the server: " + repr(kept()))
    if json.load(open(os.path.join(shelf_dir, "state.json"), encoding="utf-8")).get("devices"):
        fail("removing did not withdraw the console's access")
    def next_starts():
        """The backup of the day: sent at the next start once a day has gone by and something changed, then
        refused by a server that takes no new ones, which the bell says."""
        def start(mode, name, done):
            for path, data in signed.items():
                with open(lantern_file(data_dir, path), "wb") as f:
                    f.write(data)
            choice = json.loads(signed["backups.json"])
            choice.update(sent=choice["sent"] - 2 * 86400, print="another")
            json.dump(choice, open(os.path.join(data_dir, "backups.json"), "w", encoding="utf-8"))
            with open(os.path.join(OUT, name + ".log"), "w") as run_log:
                p = subprocess.Popen(cmd, cwd=run_dir, env=dict(env, PLAYGUARD_SIM_LANTERN=mode), stdout=run_log,
                                     stderr=subprocess.STDOUT, start_new_session=True)
                end = time.time() + 30
                while p.poll() is None and time.time() < end and not done():
                    time.sleep(0.5)
                time.sleep(3)
                if mode == "closed":
                    key("y")
                    time.sleep(1)
                subprocess.run(IM + ["import", "-window", "root", os.path.join(OUT, name + ".png")], env=env)
                os.killpg(p.pid, signal.SIGTERM)
                p.wait()
        start("open", "26_next_day", lambda: len(kept()) == 2)
        if len(kept()) != 2:
            fail("no backup of the day at the next start")
        start("closed", "27_closed", lambda: "of the day: closed" in journal_text())
        if len(kept()) != 2:
            fail("a server that takes no new backup got one")
        if "of the day: closed" not in journal_text():
            fail("the backup the server refused is not in the journal")
    finish(next_starts)
if SERVER_MESSAGES:
    time.sleep(3)
    def shelf():
        """What the server keeps: its accesses, what was read, answered and said seen."""
        with open(os.path.join(shelf_dir, "state.json"), encoding="utf-8") as f:
            return json.load(f)
    key("Down", steps("dashboard", "connections"))
    key("Right")
    go_to("Lantern servers")
    add_server()
    wait_log("the sign-in", "signed in, uid kept", 15)
    time.sleep(1)
    key("Return")
    time.sleep(2)
    server_page()
    wait_log("the look at the messages", "this console has no right to them, signing in again asks for it", 15)
    time.sleep(1)
    go_to("Messages")
    shot("01_no_right_yet")
    key("Return")
    time.sleep(2)
    shot("02_sign_in_again")
    key("Return")
    time.sleep(6)
    shot("03_signed_in_again")
    if shelf().get("views"):
        fail("the account agreed to say what was seen without being asked")
    key("Right")               # the only thing this server asks to know: no, thanks
    key("Down")
    key("Return")
    time.sleep(1.5)
    if "answered: []" not in journal_text() or shelf().get("views"):
        fail("the no to what the server asks was not kept, or was sent as a yes")
    accesses = shelf()
    if [d["token"] for d in accesses["devices"]] != ["sim-token-2"] or accesses["withdrawn"] != ["sim-token-1-before"]:
        fail("signing in again left the old access on the server: " + repr(accesses))
    if accesses["devices"][0]["app"].get("name") != "PlayGuard" or not accesses["devices"][0]["app"].get("version"):
        fail("the server was not told the app and its version: " + repr(accesses["devices"]))
    go_to("Messages")
    shot("04_history")
    if accesses.get("read"):
        fail("messages were read before the conversation opened")
    key("Return")
    time.sleep(2.5)
    shot("05_conversation")
    key("Up")
    time.sleep(1)
    shot("06_newest")
    key("Down", 4)             # the rest of the message, then its buttons
    key("Return")              # I will be there
    time.sleep(1)
    key("Right")
    key("Return")              # Send this answer
    time.sleep(2)
    shot("07_answered")
    if shelf().get("chosen") != {"m_50": "yes"}:
        fail("the answer did not reach the server: " + repr(shelf().get("chosen")))
    key("Up", 7)
    time.sleep(1)
    shot("08_older")
    key("Down", 6)             # one with three buttons, two of which PlayGuard has no screen for
    time.sleep(1)
    shot("08b_buttons")
    key("p")
    time.sleep(1.5)
    shot("09_settings")
    if shelf().get("seen"):
        fail("a message was said seen before the account agreed to it")
    # Off then on again: the settings file the next starts read is there even when the sharing question, opened
    # first, held the announcement back.
    go_to("Counted on the bell")
    for _ in range(2):
        key("Return")
        time.sleep(0.5)
    if not os.path.exists(settings_file):
        fail("a changed message setting was not kept")
    go_to("Say that I saw its messages")
    key("Return")
    time.sleep(1)
    key("Right")
    key("Return")              # Yes, say it
    time.sleep(2)
    shot("10_agreed")
    if not shelf().get("views"):
        fail("the agreement to say what was seen did not reach the server")
    key("Escape")
    time.sleep(1)
    key("Escape")
    time.sleep(1)
    shot("11_connections_read")
    key("Escape")              # the Lantern server's lines, then Connections

    def next_starts():
        """What the next starts show, everything unread again: the banner over Today, the poster, the banner over
        the tiles and the shore; and nothing over the PIN, a screen of the parental controls or the child screen."""
        def start(name, config=None, most="banner", mode="messages", then=None, read=(), **more):
            for path, change in ((os.path.join(shelf_dir, "state.json"), lambda j: j.update(read=list(read), seen=[])),
                                 (settings_file, lambda j: [s.update(most=most, told=[]) for s in j["servers"].values()])):
                kept = json.load(open(path, encoding="utf-8"))
                change(kept)
                json.dump(kept, open(path, "w", encoding="utf-8"))
            json.dump(with_look({"schema": 1, "intro": False, "screens_seen": 99, **(config or {})}), open(config_file, "w"))
            path = os.path.join(OUT, name + ".log")
            with open(path, "w") as run_log:
                p = subprocess.Popen(cmd, cwd=run_dir, env=dict(env, PLAYGUARD_SIM_LANTERN=mode, **more), stdout=run_log,
                                     stderr=subprocess.STDOUT, start_new_session=True)
                end = time.time() + (20 if "start_child" not in (config or {}) and "PLAYGUARD_SIM_PIN_MS" not in more else 3)
                while time.time() < end and "start-up steps over" not in open(path, encoding="utf-8", errors="replace").read():
                    time.sleep(0.2)
                time.sleep(1.5)
                subprocess.run(IM + ["import", "-window", "root", os.path.join(OUT, name + ".png")], env=env)
                if then:
                    then()
                os.killpg(p.pid, signal.SIGTERM)
                p.wait()
            with open(path, encoding="utf-8", errors="replace") as f:
                return f.read()
        def after(name, *keys):
            def press():
                for k in keys:
                    key(k)
                time.sleep(2)
                subprocess.run(IM + ["import", "-window", "root", os.path.join(OUT, name + ".png")], env=env)
            return press
        start("20_banner", then=after("21_banner_opened", "Return", "Return"))
        start("22_poster", most="poster", then=lambda: (after("23_game", "Return")(), after("23b_back", "Escape")()))
        start("24_banner_tiles", {"look_extra": {"schema": 1, "values": {"kit/appearance": "mosaique"}}})
        start("24b_image_tiles", {"look_extra": {"schema": 1, "values": {"kit/appearance": "mosaique"}}}, read=["m_49", "m_48"],
              then=after("24c_focus", "Up"))
        start("24d_banner_shore", {"look_extra": {"schema": 1, "values": {"kit/appearance": "horizon"}}}, then=after("24e_focus", "Up"))
        start("24f_image_shore", {"look_extra": {"schema": 1, "values": {"kit/appearance": "horizon"}}}, read=["m_49", "m_48"])
        start("25_pin", {"pin_lock": "open", "start_tab": "protection"}, most="poster",
              then=lambda: (time.sleep(7), after("26_protection")()), PLAYGUARD_SIM_PIN_MS="8000")
        if [m for s in json.load(open(settings_file, encoding="utf-8"))["servers"].values() for m in s["told"]]:
            fail("a message came over the PIN or Protection")
        start("27_child", {"pin_lock": "open", "start_child": True}, most="poster")
        if [m for s in json.load(open(settings_file, encoding="utf-8"))["servers"].values() for m in s["told"]]:
            fail("a message came over the child screen")
        # Suspended with a reason and an end date: the server's page says both, and the conversation stays open.
        suspended = os.path.join(shelf_dir, "suspended")
        with open(suspended, "w", encoding="utf-8") as f:
            json.dump({"reason": "The invoice of the shared shelf is still open.", "language": "en",
                       "until": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime(time.time() + 7 * 86400))}, f)

        def suspended_screens():
            for name, keys in (("30_row", ("Right", "Down", "Down", "Return")), ("31_page", ("Return",)), ("32_talk", ("Return",))):
                after(name, *keys)()
        start("30_suspended", {"start_tab": "connections"}, then=suspended_screens)
        os.remove(suspended)
        start("28_no_messages", {"start_tab": "connections"}, mode="open", then=after("29_no_row", "Right", "Down", "Return"))
    finish(next_starts)
if SERVER_TERMS:
    # A server that requires choices: shown before the code, refused (nothing sent, no code), then agreed to
    # (the code waiting, then entered, with the time left); then a requirement this console no longer meets:
    # the server holds it, PlayGuard says so, refused (not called any more), and agreed to again.
    time.sleep(3)
    def pairing(state):
        """How the sim's pairing goes: None approves it."""
        os.makedirs(shelf_dir, exist_ok=True)
        path = os.path.join(shelf_dir, "pairing")
        if state is None:
            os.remove(path)
        else:
            with open(path, "w") as f:
                f.write(state)
    def wait_log(text, seconds=30):
        end = time.time() + seconds
        while text not in journal_text():
            if time.time() > end:
                fail(f"never logged: {text}")
            time.sleep(0.25)
        time.sleep(2)
    def connect(again=False):
        if again:              # refused: the server stays on the list, its page signs in
            server_page()
            go_to("Sign in", "Down")
            key("Return")
        else:
            add_server()
        time.sleep(4)
    pairing("waiting")
    key("Down", steps("dashboard", "connections"))
    key("Right")
    go_to("Lantern servers")
    connect()
    shot("01_agreement_first")
    key("Return")              # See what it asks for
    time.sleep(2)
    shot("01b_before_the_code")
    key("Right")
    key("Down")                # Refuse
    shot("01c_refuse")
    key("Return")
    time.sleep(2)
    shot("02_refused")
    if os.path.exists(os.path.join(shelf_dir, "signed_in")):
        fail("signed in although what is required was refused")
    key("Down")                # Back: the server stays on the list
    key("Return")
    time.sleep(2)
    shot("02b_list")
    connect(again=True)
    key("Return")
    time.sleep(2)
    key("Right")               # Agree and connect
    key("Return")
    time.sleep(3)
    shot("03_code_waiting")
    pairing("seen")
    time.sleep(4)
    shot("04_code_entered")
    pairing(None)
    time.sleep(8)
    shot("05_connected")
    key("Return")              # the line "one more thing" asks
    key("Right")
    key("Return")              # Accept
    time.sleep(3)

    def next_start():
        """The same server, this console's agreement gone, as for a requirement added since it connected."""
        global proc
        os.remove(lantern_file(data_dir, "sharing.json"))
        # ... and what the server kept of it: a new requirement is not met by the document from before.
        kept_there = os.path.join(shelf_dir, "state.json")
        with open(kept_there, encoding="utf-8") as f:
            state = json.load(f)
        state.pop("telemetry", None)
        with open(kept_there, "w", encoding="utf-8") as f:
            json.dump(state, f)
        os.remove(exit_status_file)
        proc = subprocess.Popen(wrapper + RECORD + cmd[len(wrapper):], cwd=run_dir, env=env, stdout=log,
                                stderr=subprocess.STDOUT, start_new_session=True)
        time.sleep(6)
        shot("06_asked_at_start")
        key("Escape")
        time.sleep(1)
        key("Down", steps("dashboard", "connections"))
        key("Right")
        shot("07_connections_held")
        go_to("Lantern servers")
        key("Return")
        time.sleep(3)
        shot("08_list_held")
        key("Return")          # its page
        time.sleep(3)
        shot("09_held")
        # Its messages stay: they say what waits and lead to the agreement; B comes back.
        go_to("Messages", most=8)
        key("Return")
        time.sleep(4)
        shot("09b_messages_agreement")
        key("Escape")
        time.sleep(2)
        shot("09c_messages_held")
        key("Escape")
        time.sleep(2)
        go_to("Encrypted backups", direction="Up", most=8)
        key("Return")
        time.sleep(4)
        shot("09d_backups_agreement")
        key("Escape")
        time.sleep(2)
        shot("09e_backups_held")
        key("Escape")
        time.sleep(2)
        go_to("See what it asks for", "Up", most=8)
        key("Return")
        time.sleep(2)
        key("Right")
        key("Down")
        key("Return")          # Refuse
        time.sleep(2)
        shot("10_refused")
        key("Return")
        time.sleep(3)
        shot("11_away")
        if not any(e.get("away") for e in json.load(open(lantern_file(data_dir, "sharing.json"), encoding="utf-8"))["servers"].values()):
            fail("refused, and the server is still called")
        go_to("See what it asks for", most=8)
        key("Return")
        time.sleep(2)
        key("Right")
        key("Return")          # Agree
        time.sleep(4)
        shot("12_back")
        if any(e.get("away") for e in json.load(open(lantern_file(data_dir, "sharing.json"), encoding="utf-8"))["servers"].values()):
            fail("agreed again, and the server is still not called")
        # The setting: what the server requires is on, greyed, and A says what turning it off does.
        go_to("Sharing with the server", most=8)
        key("Return")
        time.sleep(4)
        shot("13_setting_required_greyed")
        key("Return")          # the system, required: not switched by itself
        time.sleep(2)
        shot("14_setting_required_warned")
        key("Escape")          # left as it was
        time.sleep(2)
        shot("15_setting_kept")
        key("Escape")
        time.sleep(2)
        os.killpg(proc.pid, signal.SIGTERM)
        check_exit()

    finish(next_start)
if SERVER_SERVICES:
    # A required service (SPEC.md § 5.12): said before the code; accepted, it is on; turning it off
    # warns, and past the warning PlayGuard no longer uses the server.
    time.sleep(3)
    key("Down", steps("dashboard", "connections"))
    key("Right")
    go_to("Lantern servers")
    add_server()
    time.sleep(4)
    shot("01_required_first")
    key("Return")
    time.sleep(2)
    shot("02_before_the_code")
    if os.path.exists(os.path.join(shelf_dir, "signed_in")):
        fail("signed in before the required service was agreed to")
    key("Right")               # Agree and connect
    key("Return")
    wait_until("the sign-in", lambda: "signed in, uid kept" in journal_text())
    time.sleep(3)
    shot("03_connected")
    server_page()
    go_to("Encrypted backups")
    shot("04_service_on")
    agreed = json.load(open(lantern_file(data_dir, "backups.json"), encoding="utf-8"))
    if not agreed.get("server"):
        fail(f"the required backups are not on after the pairing: {agreed}")
    key("Return")
    time.sleep(3)
    shot("05_backups")
    key("Down", 2)             # Stop the backups
    key("Return")
    time.sleep(1.5)
    shot("06_warned")
    key("Right")               # Turn off and stop using it
    key("Return")
    time.sleep(1.5)
    key("Return")              # those on the server are kept
    wait_until("the server left", lambda: "a server is called no more" in journal_text())
    time.sleep(2)
    key("Escape")              # the server's page
    time.sleep(3)
    shot("07_left")
    finish()
if SERVER_SHARING:
    # What a server asks of the console: asked once after the sign-in, nothing sent before; all of it accepted,
    # what then leaves; the setting, one thing stopped, then everything; and the server disconnected, there too.
    time.sleep(3)
    def told():
        """What the server knows of this console, {} when nothing."""
        with open(os.path.join(shelf_dir, "state.json"), encoding="utf-8") as f:
            return json.load(f).get("telemetry", {})
    def wait_told(what, test):
        for _ in range(40):
            if test(told()):
                return told()
            time.sleep(0.5)
        fail(f"{what}: the server has {told()!r}")
    def connect(question, accepted):
        """Adds the server from the list, then accepts all it asks for; what it was then told."""
        key("Return")          # Find on this network
        time.sleep(1.5)
        key("Return")
        for _ in range(100):   # approved by itself, and its screen closes
            if journal_text().count("sharing asked: [") >= (2 if question.startswith("12") else 1):
                break
            time.sleep(0.25)
        time.sleep(3)
        shot(question)
        if told():
            fail("something was shared before anybody agreed")
        key("Up")              # Turn it all on (the focus is on Choose)
        key("Return")
        kept = wait_told("the document after the yes", lambda t: "document" in t)
        shot(accepted)
        return kept
    key("Down", steps("dashboard", "connections"))
    key("Right")
    go_to("Lantern servers")
    key("Return")              # the list
    pause(KEY_BEFORE)
    kept = connect("01_question", "02_accepted")
    document = kept["document"]
    if sorted(document) != sorted(["schema", "consent", "uses", "history_days", "rankings_accounts", "app", "system", "play"]):
        fail("not the sections PlayGuard says it sends: " + repr(sorted(document)))
    if document["app"].get("name") != "PlayGuard" or set(document["system"]) - {"model", "version", "custom", "modules"}:
        fail("the system says more than its version, its model, Atmosphère and the agent: " + repr(document["system"]))
    if not document["play"]["titles"] or any(set(t) != {"title_id", "weeks"} for t in document["play"]["titles"]):
        fail("the minutes by week are not there, or say more than the game and the week: " + repr(document["play"]))
    server_page()
    go_to("Sharing with the server", direction="Up")   # the Messages line, focused first, is under it
    shot("03_history")
    key("Return")
    time.sleep(2)
    shot("04_setting")
    go_to("The time played", most=30)
    key("Return")
    shot("05_time_played_off")
    key("Right")               # Save
    shot("06_before_save")
    key("Return")
    time.sleep(1)
    shot("07_stop_asked")
    key("Right")
    key("Return")
    wait_told("the time played stopped", lambda t: "play" not in t["document"])
    time.sleep(1.5)
    shot("08_stopped")
    key("Right")
    key("Down", 3)             # Stop and erase it all
    key("Return")
    time.sleep(1)
    key("Right")
    key("Return")
    wait_told("everything stopped", lambda t: "document" not in t)
    time.sleep(1.5)
    shot("09_all_stopped")

    def goodbye(up):
        """Removes the server: its access and what was shared go there too, or what the person is told
        when it does not answer."""
        if up:
            key("Escape")      # the setting
            time.sleep(1)
        else:
            server_page()
        go_to("Remove this server")
        key("Return")
        time.sleep(1)
        shot("10_disconnect" if up else "14_disconnect_down")
        key("Right")
        key("Return")
        for _ in range(60):
            if not json.load(open(lantern_file(data_dir, "servers.json"), encoding="utf-8")).get("servers"):
                break
            time.sleep(0.5)
        time.sleep(1)
        shot("11_disconnected" if up else "15_disconnected_down")
    goodbye(True)
    with open(os.path.join(shelf_dir, "state.json"), encoding="utf-8") as f:
        kept = json.load(f)
    if kept["devices"] or kept["withdrawn"] != ["sim-token-1"] or "telemetry" in kept:
        fail("the server still has this console: " + repr(kept))
    if json.load(open(lantern_file(data_dir, "servers.json"), encoding="utf-8")).get("servers"):
        fail("the server is still in servers.json")
    # Shared again, then disconnected while the server does not answer.
    connect("12_question_again", "13_accepted_again")
    with open(os.path.join(shelf_dir, "down"), "w"):
        pass
    goodbye(False)
    if json.load(open(lantern_file(data_dir, "servers.json"), encoding="utf-8")).get("servers"):
        fail("the server that does not answer is still in servers.json")
    finish()
if SERVER_MAINTENANCE:
    time.sleep(3)
    flag = os.path.join(shelf_dir, "maintenance")
    def put_in(what):
        with open(flag, "w") as f:
            f.write(what)
    key("p")                   # Horizon's sections in a sheet: Connections
    key("Down", steps("play_timer", "connections"))
    key("Return")
    time.sleep(1)
    go_to("Lantern servers")
    add_server()
    wait_log("the sign-in", "signed in, uid kept", 15)
    time.sleep(3)
    key("Right")               # what it asks to know: no, thanks
    key("Down")
    key("Return")
    time.sleep(2)
    server_page()
    go_to("Messages")
    shot("01_no_maintenance")
    put_in("planned")
    key("Return")              # the conversation is a call to the server: it learns of it
    time.sleep(3)
    key("Escape")
    time.sleep(4)
    shot("02_planned")
    put_in("now")
    go_to("Messages")
    key("Return")              # sooner than it said: the next call learns of it
    time.sleep(3)
    shot("03_messages_wait")
    key("Escape")
    wait_log("the start of the maintenance", "maintenance: what needs the server waits", 15)
    time.sleep(2)
    shot("04_under_way")
    go_to("Try again", direction="Up")
    key("Return")
    time.sleep(3)
    shot("05_still")
    key("Escape")              # the list
    time.sleep(2)
    shot("05b_list_maintenance")
    key("Escape")
    time.sleep(4)
    shot("06_connections")
    go_to("Lantern servers")
    key("Return")
    time.sleep(1)
    os.remove(flag)
    wait_log("the end of the maintenance", "maintenance: over, what waited goes on", 60)
    time.sleep(1)
    shot("07_over")
    put_in("now")              # and a start in the middle of one

    def next_start():
        path = os.path.join(OUT, "20_start.log")
        earlier = journal_text()
        def journal_now():     # this start's, once it has one
            text = journal_text()
            return "" if text == earlier else text
        with open(path, "w") as run_log:
            p = subprocess.Popen(cmd, cwd=run_dir, env=env, stdout=run_log, stderr=subprocess.STDOUT, start_new_session=True)
            end = time.time() + 80   # told at the main screen's first minute at the latest
            while time.time() < end and "maintenance: what needs the server waits" not in journal_now():
                time.sleep(0.5)
            time.sleep(3)
            subprocess.run(IM + ["import", "-window", "root", os.path.join(OUT, "20_start.png")], env=env)
            os.killpg(p.pid, signal.SIGTERM)
            p.wait()
        said = journal_now()
        if "maintenance: what needs the server waits" not in said:
            fail("a start during a maintenance did not tell of it")
        if "no answer" in said or "signed out" in said:
            fail("a maintenance was taken for a failure at the start")
    finish(next_start)
if ACTIVITY_HISTORY:
    # Activity › This year and Whole history, from the made-up archive and the spreadsheet
    # imported (old-console.csv): the periods, the total with "including … imported", and a
    # game's months.
    time.sleep(3)
    key("Down", steps("dashboard", "activity"))
    key("Right")               # Every account, the first chip
    key("Return")              # the imported rows have no account: they belong to every account
    time.sleep(1)
    key_to_end("Right")        # the row's last chip: Export
    key("Left")                # Import
    key("Return")              # the files of the folder
    key("Return")              # old-console.csv
    key("Right")               # Import (Cancel has the focus)
    key("Return")
    time.sleep(2)
    shot("01_activity_all_time")     # the total tile with its imported part
    key_to_end("Right")
    key("Left", 2)             # the period
    key("Return")
    shot("02_activity_periods")
    key("Up", 6)               # the picker keeps the last choice: back to Today
    key("Down", 3)             # This year
    key("Return")
    time.sleep(1)
    shot("03_activity_year")
    key("Return")
    key("Up", 6)
    key("Down", 5)             # Whole history
    key("Return")
    time.sleep(1)
    shot("04_activity_history")
    key("Down")                # the first card: Star Kart Racers
    key("Return")
    time.sleep(1)
    shot("05_activity_game")
    key("Down", 12)
    shot("06_activity_game_months")
    finish()
if HOMEBREW_OWNER:
    # Activity › Who plays the homebrews: the two forwarders of sphaira as one line, given to
    # Alice; the file it is kept in; then Alice's figures with it, and its own screen.
    time.sleep(3)
    key("Down", steps("dashboard", "activity"))
    key("Right")               # Every account, the first chip
    key("Return")
    time.sleep(1)
    shot("01_everyone")
    go_to("Who plays the homebrews", most=40)
    shot("02_line")
    key("Return")
    time.sleep(1)
    shot("03_list")
    key("Return")              # sphaira, the most played
    shot("04_who")
    key("Down")                # Alice
    key("Return")
    time.sleep(1)
    shot("05_given")
    given = json.load(open(owners_file, encoding="utf-8"))
    alice = "%016X%016X" % (1, 1)
    if given.get("schema") != 1 or {t: e.get("account") for t, e in given["titles"].items()} != \
            {"050537E2542E2000": alice, "0505A1B2C3D4E000": alice}:
        fail(f"sphaira's two forwarders not given to Alice: {given}")
    key("Escape")
    key("Up", 12)              # back to the accounts' chips
    key("Right")               # Alice
    key("Return")
    time.sleep(2)
    shot("06_alice")
    key_to_end("Down")         # the last line: Account shown first
    go_to("All games", "Up")
    key("Return")
    time.sleep(1)
    shot("06_games")
    key("Right", 3)            # sphaira's cover
    key("Return")              # its own screen: Played by, and the time as Alice's
    time.sleep(1)
    shot("07_game")
    go_to("By user account")
    key("Return")
    time.sleep(1)
    shot("08_game_accounts")
    key("Escape")
    key("Up", 12)
    key("Return")              # taken back
    key("Up", 3)
    key("Return")
    time.sleep(1)
    shot("09_taken_back")
    if json.load(open(owners_file, encoding="utf-8")).get("titles"):
        fail("sphaira is still given to an account")
    finish()
if GAME_SESSIONS:
    # Activity › All games, a game's screen › Sessions: everyone's, then sphaira's, then Alice's.
    time.sleep(3)
    def sessions(name, right=0):
        go_to("All games", "Up")
        key("Return")
        time.sleep(1)
        if right:
            key("Right", right)
        key("Return")
        time.sleep(1)
        go_to("Sessions")
        shot(name)
        key("Return")
        time.sleep(1)
    key("Down", steps("dashboard", "activity"))
    key("Right")               # Every account, the first chip
    key("Return")
    time.sleep(1)
    key_to_end("Down")         # the last line: Account shown first
    sessions("01_game")
    shot("02_everyone")
    key("Down", 8)
    shot("03_everyone_latest")
    key_to_end("Down")
    shot("04_everyone_end")
    key("Escape", 3)
    time.sleep(1)
    key_to_end("Down")
    sessions("05_homebrew_game", 4)
    shot("06_homebrew")
    key("Escape", 3)
    key("Up", 12)              # back to the accounts' chips
    key("Right")               # Alice
    key("Return")
    time.sleep(2)
    key_to_end("Down")
    sessions("07_alice_game")
    shot("08_alice")
    key("Down", 8)
    shot("09_alice_latest")
    finish()
if GAME_NAMES:
    # Activity › All games, a game's screen › Rename: the name typed over its own, seen there, in
    # the list and in the file; then back to its own; then sphaira, whose two forwarders share theirs.
    time.sleep(3)
    def chosen():
        return {t: (e.get("name"), e.get("original")) for t, e in
                json.load(open(names_file, encoding="utf-8")).get("titles", {}).items()}
    def look():                # from a game's screen, its name and picture
        go_to("Name and picture")
        key("Return")
        time.sleep(1)
    def rename(length, name):
        go_to("Rename")
        key("Return")          # the keyboard, on the name it has
        time.sleep(1)
        key("BackSpace", length)
        for c in name:
            key({" ": "space"}.get(c, c))
        shot("02_keyboard" if name.startswith("k") else "06_keyboard")
        key("Return")
        time.sleep(1)
    key("Down", steps("dashboard", "activity"))
    key("Right")
    key_to_end("Down")         # the last line: Account shown first
    go_to("All games", "Up")
    key("Return")
    time.sleep(1)
    key("Return")              # the first: the most played this week
    time.sleep(1)
    shot("01_game")
    own = "Star Kart Racers"
    look()
    shot("01b_look")
    rename(len(own), "karts of dad")
    shot("03_renamed")
    if list(chosen().values()) != [("karts of dad", own)]:
        fail(f"the game was not renamed: {chosen()}")
    key("Escape")
    time.sleep(1)
    shot("03b_game_renamed")   # its screen says the new name
    key("Escape")
    time.sleep(1)
    shot("04_list")
    key("Return")
    time.sleep(1)
    look()
    go_to("Restore the original name")
    key("Return")
    time.sleep(1)
    shot("05_restored")
    if chosen():
        fail(f"the game kept the name chosen: {chosen()}")
    key("Escape", 2)
    time.sleep(1)
    key("Right", 4)            # sphaira's cover
    key("Return")
    time.sleep(1)
    look()
    rename(len("sphaira"), "file manager")
    shot("07_homebrew")
    if chosen() != {"050537E2542E2000": ("file manager", "sphaira"), "0505A1B2C3D4E000": ("file manager", "Sphaira")}:
        fail(f"sphaira's two forwarders were not renamed: {chosen()}")
    # A name of PlayGuard's own: in no other file (the archive, what the agent reads).
    for root, _, files in os.walk(nand_dir):
        for f in files:
            with open(os.path.join(root, f), "rb") as read:
                if f != "game_names.json" and b"file manager" in read.read():
                    fail(f"the name chosen is in {f}")
    key("Escape", 2)
    time.sleep(1)
    shot("08_homebrew_list")
    finish()
if GAME_COVERS:
    # Activity › All games, a game's screen › Change the picture: the files that cannot be used refused,
    # the poster chosen, seen there and on the covers; then sphaira, whose two forwarders share theirs;
    # then the game's own icon again.
    time.sleep(3)
    def chosen():
        return {t: (os.path.basename(e.get("picture", "")), e.get("x")) for t, e in
                json.load(open(covers_file, encoding="utf-8")).get("titles", {}).items() if t not in before}
    def copies():
        return sorted(f[:-4] for f in os.listdir(copies_dir) if f[:-4] not in before)
    key("Down", steps("dashboard", "activity"))
    key("Right")
    key_to_end("Down")         # the last line: Account shown first
    go_to("All games", "Up")
    key("Return")
    time.sleep(1)
    shot("01_covers")
    key("Return")              # the first: the most played this week
    time.sleep(1)
    shot("02_game")
    go_to("Name and picture")
    key("Return")
    time.sleep(1)
    go_to("Change the picture")
    key("Return")
    time.sleep(3)
    shot("03_pictures")        # its own, then the poster of its name before the others
    key("Right", 3)
    time.sleep(1)
    shot("04_too_large")
    key("Return")              # refused
    time.sleep(1)
    shot("05_refused")
    key("Return")
    if chosen():
        fail(f"a picture too large was kept: {chosen()}")
    key("Left", 2)
    key("q")                   # its square a quarter up
    time.sleep(1)
    shot("06_poster")
    key("Return")
    time.sleep(3)
    shot("07_chosen")
    game = list(chosen())[0]
    if chosen() != {game: ("Star Kart Racers.png", 25)} or copies() != [game]:
        fail(f"the poster was not kept: {chosen()}, copies {copies()}")
    key("Escape")
    time.sleep(1)
    shot("07b_game_chosen")    # the poster on its screen too
    key("Escape")
    time.sleep(1)
    shot("08_covers_chosen")
    key("Right", 4)            # sphaira's cover
    key("Return")
    time.sleep(1)
    go_to("Name and picture")
    key("Return")
    time.sleep(1)
    go_to("Change the picture")
    key("Return")
    time.sleep(3)
    key("Right")               # "a harbour", the first by name
    key("Return")
    time.sleep(3)
    shot("09_homebrew")
    both = {"050537E2542E2000", "0505A1B2C3D4E000"}
    if {t: p for t, p in chosen().items() if t != game} != {t: ("a harbour.jpg", 50) for t in both}:
        fail(f"sphaira's two forwarders do not share the picture: {chosen()}")
    if copies() != sorted(both | {game}):
        fail(f"the copies do not match: {copies()}")
    key("Escape", 2)
    time.sleep(1)
    shot("10_homebrew_covers")
    key("Left", 4)
    key("Return")
    time.sleep(1)
    go_to("Name and picture")
    key("Return")
    time.sleep(1)
    go_to("Restore the original icon")
    key("Return")
    time.sleep(3)
    shot("11_restored")
    if game in chosen() or game in copies():
        fail(f"the game kept its picture: {chosen()}, copies {copies()}")
    finish()
if ATLAS_COVERS:
    # Protection › Protected homebrew › Star Atlas › Change the icon: the covers asked for, one chosen, then used
    # again with nothing left in the cache nor to be had.
    time.sleep(3)
    made_file = os.path.join(nand_dir, "forwarders.json")
    def files(folder):
        return sorted(os.listdir(folder)) if os.path.isdir(folder) else []
    def icon_of(name):
        return [e.get("icon") for e in json.load(open(made_file)).get("forwarders", []) if e.get("name") == name]
    def change_icon():
        key("Return")
        go_to("Change the icon")
        key("Return")
        time.sleep(2)
    key("Down", steps("dashboard", "activity"))
    key("Right")
    time.sleep(1)
    shot("01_activity")        # the games with their own icons, whatever the setting of before said
    key("Escape")
    key("Down", steps("activity", "protection"))
    key("Right")
    go_to("Protected homebrew")
    key("Return")
    time.sleep(1)
    key("Down", 2)             # sphaira, Star Atlas
    change_icon()
    key("x")                   # the keyboard's X: from its own icon to the covers' part
    shot("02_ask")
    key("Return")
    time.sleep(1)
    shot("03_what_is_sent")
    key("Escape")
    time.sleep(1)
    if files(atlas_cache) or os.path.exists(atlas_cache + ".json"):
        fail("something of Atlas' was read without the parent's word")
    key("Return")
    time.sleep(1)
    key("Right")               # Show
    key("Return")
    end = time.time() + 15
    while len(files(atlas_cache)) < 3 and time.time() < end:
        time.sleep(0.3)
    time.sleep(2)
    if "pixelquest.jpg" in files(atlas_cache) or len(files(atlas_cache)) < 3:
        fail(f"covers kept: {files(atlas_cache)}")
    shot("04_covers")          # the sheet again, on the first cover: the game played most
    key("Right")
    time.sleep(1)
    shot("05_second")
    key("Return")
    time.sleep(3)
    chosen = files(atlas_kept)
    if len(chosen) != 1 or icon_of("Star Atlas") != ["sdmc:/config/boreale/playguard/icons/atlas/" + chosen[0]]:
        fail(f"the cover chosen was not kept: {chosen}, {icon_of('Star Atlas')}")
    shot("06_chosen")
    # The cache cleared, nothing to be had from the network: made again with the same cover.
    shutil.rmtree(atlas_dir)
    shutil.rmtree(atlas_cache)
    key("Return")
    go_to("Install again")
    key("Return")
    time.sleep(3)
    if "the .nro's icon instead" in open(os.path.join(OUT, "app.log"), errors="replace").read():
        fail("the cover was lost with the cache")
    change_icon()
    shot("07_in_use")          # the one in use checked, read from its own copy
    key("y")                   # its .nro's own again
    time.sleep(3)
    if icon_of("Star Atlas") != [None]:
        fail(f"Star Atlas's own icon was not put back: {icon_of('Star Atlas')}")
    if "atlas_covers" in json.load(open(config_file)):
        fail("the setting of before is still in config.json")
    finish()
if WEEK_BUDGET:
    # Play timer › Weekly limit: the screen with no budget, the picker, 10 h chosen (rules.json
    # holds the budget, the week the parent set and the first day), then the week on Play timer
    # (the nominal one, not the week the budget lowered), then the budget switched off again:
    # at once, the PIN entered for the first change pauses parental controls until PlayGuard is
    # left (action/session_pause), so there is no unlock left to confirm.
    time.sleep(3)
    def rules_json():
        for root, _, names in os.walk(os.path.join(run_dir, "playguard_data", "nand")):
            if "rules.json" in names:
                with open(os.path.join(root, "rules.json"), encoding="utf-8") as f:
                    return json.load(f)
        return None
    key("Down", steps("dashboard", "play_timer"))
    key("Right")               # the first line marked to do
    go_to("Weekly limit", "Up")
    shot("00_no_agent")        # nothing would hold the week: the line offers to install the agent
    key("Return")
    wait_until("the components for the agent", lambda: logged("play timer: the agent is not installed, components opened"))
    time.sleep(1)
    shot("00_components")
    key("Escape")
    put_agent()
    time.sleep(6)              # Play timer reads the console again every 5 s
    shot("01_play_timer_line")
    key("Return")
    time.sleep(1)
    shot("02_week_budget_off")
    key("Return")              # the picker: Off, 3 h, 5 h, 7 h, 10 h, Enter a duration
    shot("03_week_budget_pick")
    key("Down", 4)             # 10 h: 2 h 43 are left, Saturday is lowered
    key("Return")
    time.sleep(2)
    shot("04_week_budget_confirm")   # the days that change, the unlock the console needs
    key("Right")               # Unlock and apply
    key("Return")
    time.sleep(3)
    shot("05_week_budget_10h")
    rules = rules_json()
    if not rules or rules.get("week_budget_min") != 600 or not rules.get("active") or "week_first_day" not in rules \
            or len(rules.get("nominal", [])) != 7:
        fail("rules.json does not hold the 10 h budget: " + repr(rules))
    key("Escape")              # back to Play timer
    time.sleep(1)
    if not logged("session pause: parental controls paused"):
        fail("the PIN entered for the budget did not pause parental controls")
    shot("06_play_timer_week")
    # Today's limit changed from Today while the budget applies: the week the
    # parent set takes it (rules.json), or the agent would lower it again within a minute.
    nominal = rules["nominal"]
    key("Left")
    key("Up", steps("dashboard", "play_timer"))
    key("Right")
    key("Down")                # from the extra time to the actions under it
    go_to("Today's limit…", "Right")
    key("Return")
    key("Down")                # the next quick limit
    key("Return")
    shot("06a_today_confirm")  # the day that changes, what the weekly limit leaves
    key("Right")
    key("Return")
    wait_until("today's limit in the week the parent set", lambda: sum(a != b for a, b in zip(rules_json()["nominal"], nominal)) == 1)
    nominal = rules_json()["nominal"]
    key("Left", 3)             # back over the actions to the sidebar
    key("Down", steps("dashboard", "play_timer"))
    key("Right")
    # Without the agent: the budget kept, said not to be applied; only it or Off is offered.
    shutil.rmtree(AGENT_DIR)
    time.sleep(6)
    go_to("Weekly limit", "Up")   # the tab opens on the clock's line, in amber
    shot("06b_kept_no_agent")
    key("Return")
    time.sleep(1)
    shot("06c_screen_no_agent")
    key("Return")
    shot("06d_pick_no_agent")
    key("Escape", 2)
    put_agent()
    time.sleep(6)
    key("Return")              # Weekly limit again
    key("Return")              # the picker
    key("Up", 4)               # Off
    key("Return")
    time.sleep(3)
    shot("07_week_budget_removed")   # the nominal week put back
    written = sum("week budget: limits written, result 0x00000000" in l
                  for l in open(os.path.join(OUT, "app.log"), errors="replace"))
    if written != 2:
        fail("the limits were not written twice: the budget's week, then the nominal one")
    rules = rules_json()
    if rules and rules.get("nominal") != nominal:
        fail("the week the parent set changed with the budget: " + repr(rules))
    if rules and (rules.get("week_budget_min") or rules.get("active")):
        fail("rules.json still holds the budget: " + repr(rules))
    finish()
if LOADING:
    shot("01_loading")         # the icon, the wordmark, the bar at its last step
    finish()
if LOCK:
    shot("00_pin_backdrop")    # what the console's PIN screen opens over, in place of the lock screen
    if logged("pctl_ask_pin returned"):
        fail("the PIN screen closed before its backdrop was seen")
    wait_until("the PIN entered", lambda: logged("pctl_ask_pin returned"), 20)
    shot("01_unlocked")        # the PIN screen answered: Today
    if not main_opened():
        fail("the right PIN left the lock screen up; messages: " + repr(messages()))
    finish()
if STARTGATE:
    wait_until("start-up check of the forwarders", lambda: logged("start-up steps over"), 15)
    if not logged("hbmenu lock: 3 forwarder(s) to make again"):
        fail("the forwarders made with another loader were not told")
    wait_until("the gate's log taken off the card", lambda: not os.path.exists(os.path.join(data_dir, "gate_log.txt")), 10)
    tally = list(json.load(open(os.path.join(nand_dir, "gate_tally.json")))["days"].values())
    if len(tally) != 1 or [c.get("refused") for c in tally[0].values()] != [5]:
        fail("the day's refusals are not in the week's tries: " + repr(tally))
    refused = [e for e in json.load(open(os.path.join(nand_dir, "history.json")))["entries"] if e["kind"] == "gate_refused"]
    if len(refused) != 1 or "5 times" not in refused[0]["detail"]:
        fail("the day's refusals are not one line of the history: " + repr(refused))
    bell = os.path.join(data_dir, "sd", "config", "boreale", "notices", "playguard.json")
    def told():
        return {n["id"] for n in json.load(open(bell))["notices"]} if os.path.exists(bell) else set()
    wait_until("the refusals and their climb in the bell", lambda: {"gate_refusals", "gate_climb"} <= told(), 10)
    finish()
if STARTCHILD:
    time.sleep(1)
    shot("01_child_first")     # the child screen, the PIN not asked
    if STARTCHILD_UNLOCKED:
        # Still unlocked: the offer to lock again comes with the screen, once
        # (not as the child quits); Turn back on, then the screen is clear.
        if not logged("child screen while unlocked: asking to lock again"):
            fail("the child screen did not offer to lock again while unlocked")
        key("Return")          # Turn back on when I quit
        time.sleep(1)
        shot("01b_child_after_offer")
    elif logged("child screen while unlocked"):
        fail("the lock was offered with parental controls locked")
    if logged("pctl_ask_pin"):
        fail("the PIN was asked before the parent came in")
    key("Return")              # A: open PlayGuard, the PIN first
    time.sleep(1)
    shot("02_parent_in")       # Today
    if not logged("pctl_ask_pin returned"):
        fail("the child screen did not ask for the PIN to open PlayGuard")
    finish()
if TIMELINK:
    topic = f"boreale/{SYNC_ID}/playguard"

    def retained():
        r = subprocess.run(["mosquitto_sub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", topic + "/time_request",
                            "-C", "1", "-W", "3"], capture_output=True, text=True)
        return json.loads(r.stdout) if r.stdout.strip() else None

    def wait_status(status):
        end = time.time() + 30
        while time.time() < end:
            doc = retained()
            if doc and doc["status"] == status:
                return doc
            time.sleep(0.5)
        fail(f"no {status} request on the broker: {retained()}")

    def ask_first_amount():
        button_x()
        key("Up")              # out of the pointer mode Ⓧ (a mouse button) starts
        time.sleep(1)
        key("Return")

    def answer(payload):
        subprocess.run(["mosquitto_pub", "-h", "127.0.0.1", "-p", str(mqtt_port), "-t", topic + "/time_request_answer/set",
                        "-m", payload], check=True)

    wait_log("the link up", "sync: remote link started", 30)
    time.sleep(3)
    ask_first_amount()
    doc = wait_status("pending")
    time.sleep(3)
    shot("01_asked")
    answer(f"{doc['id']}:15")
    doc = wait_status("granted")
    if doc["granted_min"] != 15:
        fail(f"not the time given: {doc}")
    time.sleep(6)
    shot("02_granted")
    ask_first_amount()
    doc = wait_status("pending")
    answer(f"{doc['id']}:0")
    wait_status("declined")
    time.sleep(6)
    shot("03_declined")
    if "status=declined" not in open(request_file).read():
        fail("the request is not kept on the SD card")
    finish()
if TIMEREQUEST:
    def ask():
        button_x()
        key("Up")              # out of the pointer mode Ⓧ (a mouse button) starts
        time.sleep(1)

    def answer(payload):
        open(order_file, "w").write("time_request_answer=" + payload)

    time.sleep(2)
    shot("01_child")
    ask()                      # off: it says what a parent has to do
    shot("02_ask_off")
    if not logged("no time request: requests_off"):
        fail("the button did not say that time requests are off")
    key("Return")              # OK: the dialog closes
    time.sleep(2)
    key("Return")              # A: open PlayGuard, the PIN first
    wait_log("the parent in", "pctl_ask_pin returned")
    time.sleep(3)              # Today built under the child screen's way out
    key("Down", steps("dashboard", "connections"))
    key("Right")               # Home Assistant, the first line of Connections
    key("Return")
    go_to("Orders received")
    key("Return")
    go_to("Time requests")
    key("Return")
    shot("03_confirm")
    go_to("Turn on", "Right", 3)
    key("Return")
    time.sleep(1.5)
    shot("04_orders_on")
    if not logged("time requests turned on"):
        fail("time requests were not turned on")
    key("Escape", 2)
    key("Left")
    key("Up", steps("dashboard", "connections"))
    key("Right")               # Extra time, the hero's first action
    key("Down")                # Stop for today
    key("Right")               # Show the child
    key("Return")
    time.sleep(1.5)
    ask()
    shot("05_pick")
    key("Return")              # the first amount
    wait_log("the request published", "sim agent: time request of")
    time.sleep(3)
    shot("06_asked")
    answer("*:15")             # accepted by the parent: applied with no question here
    wait_log("the answer applied", "-> applied", )
    time.sleep(6)              # the screen's own refresh
    shot("07_granted")
    ask()
    key("Down")
    key("Return")
    time.sleep(3)
    answer("*:0")
    wait_log("the refusal", "sim agent: time request declined")
    time.sleep(6)
    shot("08_declined")
    ask()
    shot("09_cooldown")
    if not logged("no time request: cooldown"):
        fail("a refused request could be asked again at once")
    key("Return")
    if not any(e.get("kind") == "limits" and e.get("source") == "remote_extra"
               for e in json.load(open(os.path.join(nand_dir, "history.json")))["entries"]):
        fail("the granted time is not in the history")
    finish()
if FORGED:
    shot("01_recovery_unconfirmed")   # what the file says, no action offered
    def log_text():
        log.flush()
        return open(os.path.join(OUT, "app.log"), errors="replace").read()
    if "rescue report not confirmed" not in log_text():
        fail("a hand-written rescue report was trusted")
    if "pctl_ask_pin" in log_text():
        fail("the PIN was asked before leaving the recovery screen")
    key("Return")              # Open PlayGuard, the only thing left
    shot("02_opened")
    if "pctl_ask_pin returned" not in log_text():
        fail("an unconfirmed rescue report skipped the lock screen")
    if not main_opened():
        fail("the app did not open after the lock screen")
    finish()
if RESCUE:
    shot("01_recovery")        # the recovery screen, in place of the usual first screen
    key("Down", 2)             # past Set a new PIN / Delete: Open PlayGuard
    key("Return")              # proceed to the app
    shot("02_opened")          # Today: the app opened after the rescue
    if not alive():
        fail("app exited instead of opening after recovery")
    if not main_opened():
        fail("the app did not open after recovery")
    report_path = os.path.join(run_dir, "playguard_data", "rescue_report.txt")
    if os.path.exists(report_path):
        fail("the rescue report was not removed after it was read")
    if "rescue report confirmed by the console (proof valid" not in open(os.path.join(OUT, "app.log"), errors="replace").read():
        fail("the sysmodule's proof was not checked")
    try:
        if open(os.path.join(run_dir, "playguard_data", "rescue_nonce")).read().strip() == nonce:
            fail("the challenge was not replaced once the report was read")
    except OSError:
        fail("no new challenge after the report was read")

    def recorded():
        history = os.path.join(nand_dir, "history.json")
        try:
            entries = json.load(open(history)).get("entries", [])
        except (OSError, ValueError) as e:
            fail(f"no history written: {e}")
        if not any(e.get("kind") == "rescue" for e in entries):
            fail("recovery was not recorded in the change history")
        if not any(e.get("kind") == "relock" for e in entries):
            fail("\"Turn back on and quit\" did not lock again")

    # Still unlocked (the sysmodule's unlock): quitting asks to lock again.
    def asked_to_relock():
        log.flush()
        return "asking to lock again" in open(os.path.join(OUT, "app.log"), errors="replace").read()
    for _ in range(4):         # back to the sidebar first, then B twice
        if asked_to_relock():
            break
        key("Escape")
        time.sleep(0.3)
    time.sleep(4.5)            # the "Press B again" toast gone: the dialog is a reference
    shot("03_quit_unlocked")
    if not alive() or not asked_to_relock():
        fail("quitting while unlocked did not ask to lock again")
    key("Return")              # Turn back on and quit, the first button: focused
    for _ in range(50):
        if not alive():
            break
        time.sleep(0.1)
    if alive():
        fail("\"Turn back on and quit\" did not quit")
    if "exit to HOME" not in open(os.path.join(OUT, "app.log"), errors="replace").read():
        fail("\"Turn back on and quit\" went back to hbmenu, not to the HOME menu")
    finish(recorded)

if not GAMES:
    shot("01_dashboard")
    # Left (not Escape) goes back to the sidebar: Escape there asks to quit, so a
    # step that went wrong could close the app.
    for i, tab in enumerate(tabs[1:], start=2):
        key("Down")
        key("Right")
        shot(f"{i:02d}_{tab}")
        key("Down", 12)   # scroll through the whole tab
        shot(f"{i:02d}_{tab}_end")
        key("Left")       # back to the sidebar

    # Play timer: the per-day editor, one of its quick fills cancelled, a
    # day's picker there and an exact duration with the stepper, discarded.
    # (Extra time is Today's.)
    key("Up", steps("play_timer", tabs[-1]))   # from the last tab back to Play timer
    key("Right")               # the first line marked to do (Network clock)
    go_to("Per-day limits", "Up")
    key("Return")
    shot("21_per_day")         # the editor, on the first day
    go_to("Same limit every day")
    go_to("Monday to Friday…", "Right")
    key("Return")
    shot("21_split")           # the Monday–Friday picker
    key("Escape")              # no value
    key("Up")                  # back on the week
    button_x()                 # Ⓧ: the day's picker
    shot("19_day_picker")
    key("Down", 15)            # to the end of the list (No limit) …
    key("Up")                  # … then Enter a duration…: the stepper
    key("Return")
    shot("22_stepper")
    key("Up", 2)               # 30 minutes more
    key("Return")              # OK
    shot("22_staged")          # the day 30 minutes longer, drawn as unsaved; "+ Save (1)" in the footer
    key("Escape")              # unsaved: asks before leaving
    shot("23_discard")         # what changed: save it, or leave without
    key("Left")                # Leave without saving
    key("Return")
    shot("23_back")            # the tab, on Per-day limits again

    # When the time is up: its two choices (on "Suspend the software"), and the
    # confirmation of the other one, cancelled.
    go_to("When the time is up")
    key("Return")
    shot("23_time_up_picker")
    go_to("Warning only")      # a long confirmation, with the unlock
    key("Return")
    shot("23_time_up_confirm") # the text wraps inside the dialog (ui::dialog measures it)
    key("Escape")              # cancelled: nothing written

    # Bedtime: the alarm set with the stick (from 21:00), 21:30, confirmed with
    # the unlock the running timer needs; its screen must then show it.
    go_to("Bedtime", "Up")
    key("Return")
    shot("23_bedtime")         # its screen: the alarm, by day, allowed again at
    key("Return")
    shot("23_bedtime_picker")
    key("Up", 2)               # 21:30
    key("Return")              # OK
    shot("23_bedtime_confirm")
    key("Right")               # Unlock and apply
    key("Return")
    shot("23_bedtime_done")
    if not any(m.startswith("Bedtime alarm changed.") for m in messages()):
        fail("the bedtime alarm was not changed: " + repr(messages()[-3:]))

    # By day (its own line; Y in the bedtime dialog too): the weekend alone at
    # 22:30; the weekdays keep 21:30, and the screen says the days differ.
    go_to("By day")
    key("Return")
    shot("23_bedtime_by_day")  # each set of days with its time
    key("Down")                # Saturday and Sunday
    key("Return")
    key("Up", 4)               # 21:30 → 22:30
    key("Return")              # OK
    key("Right")               # Unlock and apply
    key("Return")
    # The write and its toast come after the unlock, off the UI thread: a
    # slow runner may not have logged it yet.
    for _ in range(20):
        if sum(m.startswith("Bedtime alarm changed.") for m in messages()) >= 2:
            break
        time.sleep(0.5)
    else:
        fail("the weekend's bedtime alarm was not changed: " + repr(messages()[-3:]))
    time.sleep(4.5)            # its toast gone: the next screens are references
    shot("23_bedtime_days")
    key("Escape")              # back to the tab

    # Play timer › Advanced: its own screen, the switch next to the actions it
    # shows; turned on, then off again (backups restore the alarm only with it on).
    go_to("Advanced")
    key("Return")
    shot("23_advanced")
    def advanced_saved(on):
        # The config is written off the UI thread (ui::save_config).
        for _ in range(25):
            try:
                if bool(json.load(open(config_file)).get("advanced")) == on:
                    return True
            except (OSError, ValueError):
                pass
            time.sleep(0.2)
        return False
    key("Return")              # Show advanced play-timer actions: on
    shot("23_advanced_on")     # the "Time's up" alarm, pause and resume below it
    if not advanced_saved(True):
        fail("the advanced actions switch was not saved on")
    key("Return")              # and off again
    if not advanced_saved(False):
        fail("the advanced actions switch was not saved off")
    key("Escape")              # back to the Play timer tab

    # Settings backup (Backups): save one, open the list and the restore summary (cancelled).
    key("Left")                # back to the sidebar
    key("Down", steps("play_timer", "backups"))
    key("Right")
    go_to("Back up the settings")
    backups = os.path.join(nand_dir, "backups")
    before = len(os.listdir(backups)) if os.path.isdir(backups) else 0
    key("Return")              # Back up the settings
    shot("24_backup_saved")
    if (len(os.listdir(backups)) if os.path.isdir(backups) else 0) != before + 1:
        fail("Return on 'Back up the settings' saved no backup (wrong cell focused?)")
    # Made to differ from the console (the restriction level and the VR mode), so that the restore lists items to choose from.
    newest = sorted(os.listdir(backups))[-1]
    with open(os.path.join(backups, newest), encoding="utf-8") as f:
        saved = json.load(f)
    rest = saved.setdefault("restrictions", {})
    rest["level"] = (rest.get("level", 0) + 1) % 5
    rest["vr_restricted"] = not rest.get("vr_restricted", False)
    with open(os.path.join(backups, newest), "w", encoding="utf-8") as f:
        json.dump(saved, f)
    key("Down")                # Restore a backup…
    key("Return")
    shot("25_backup_list")
    key("Return")              # the backup: the items it would write, all chosen
    shot("26_backup_restore")
    key("Return")              # untick the first item
    shot("26_backup_restore_untick")
    key("Escape")              # nothing written: back
    shot("27_back")

    # The change history (the bedtime alarm changed twice above): every change,
    # then only the refused ones (none: the line hidden), then every change
    # again (the same line shown again).
    def history_listed(text, times=1):
        """Whether the list was built `times` times showing `text` (logged)."""
        for _ in range(20):
            log.flush()
            if sum(("history list: " + text) in l for l in open(os.path.join(OUT, "app.log"), errors="replace")) >= times:
                return True
            time.sleep(0.25)
        return False
    go_to("Change history", "Up")
    key("Return")
    shot("27_history")
    if not history_listed("2 of 2 changes"):
        fail("the change history did not list the bedtime alarm changes")
    key("Return")              # Show: the kinds of change
    key("Down", 5)             # Refused by the console
    key("Return")
    shot("27_history_refused")
    if not history_listed("0 of 2 changes"):
        fail("the change history did not filter the refused changes")
    key("Return")
    key("Up", 5)               # Everything
    key("Return")
    if not history_listed("2 of 2 changes", times=2):
        fail("the change history did not list every change again")
    shot("27_history_again")
    key("Escape")
    finish()

# The "games" scenario, from the sidebar on Today.
# Send a report online: signing in to GitHub first, the confirmation, then the link and its QR codes.
uploads = os.path.join(run_dir, "playguard_data", "logs", "uploads")
def upload_count():
    # One file per link (logs/uploads/upload_<date>.url, an Internet shortcut); a run pruned by the
    # default limit (the 20 newest) counts the same.
    if not os.path.isdir(uploads):
        return 0
    return sum(1 for f in os.listdir(uploads) if f.startswith("upload_") and f.endswith(".url")
               and "https://" in open(os.path.join(uploads, f)).read())
uploads_before = upload_count()
reports = os.path.join(run_dir, "playguard_data", "logs", "reports")
def saved_reports():
    return [f for f in (os.listdir(reports) if os.path.isdir(reports) else []) if f.startswith("report_") and f.endswith(".txt")]
saved = saved_reports()
key("Down", steps("dashboard", "about"))
key("Right")
open_prefs("Help & diagnostics")
# Send a report online is Help & diagnostics' first line (boreale-kit's order; First steps follows it)
key("Return")
if saved:                  # reports saved by an earlier local run: this report is the first choice
    key("Return")
shot("27_upload_sign_in")  # signed out of GitHub: signing in comes first
key("Escape")              # not now
if upload_count() != uploads_before:
    fail("a report was sent while signed out of GitHub")
# Signed in: what goes to the secret gist, then its link and QR codes.
github_sign_in()
key("Return")              # Send a report online (still focused)
if saved_reports():
    key("Return")          # this report, the first choice
shot("27_upload_confirm")
key("Right")               # Send
key("Return")
shot("27_upload_link")
if upload_count() != uploads_before + 1:
    fail("the gist link was not recorded in " + uploads)
key("Return")              # OK
github_sign_out()

# Installed games: the simulated console's broken games in four sections
# (fixed here, to check, to reinstall, firmware or SD card), the fixes of the
# first, the data of the second checked one game and then both at once (the
# section picked, the corrupt game kept as such), a removal of the games
# picked and one of a single game (recorded in the change history), the
# third all at once, the fourth.
key("Escape")              # back to About
key("Left")                # back to the sidebar
key("Up", steps("console", "about"))
key("Right")
go_to("Installed games")
os.remove(games_cache)     # made by the start-up check: this screen's first check, game by game
key("Return")
time.sleep(0.8)
shot("27_games_checking")  # the games shown as they are checked, with the count
time.sleep(3)              # 15 games, 150 ms each
shot("27_games")           # Fix here: Robot Factory, Moon Racer; To check: Forest Tales, an unnamed game; Reinstall; …
if not os.path.exists(games_cache):
    fail("the installed games check was not cached in " + games_cache)
# Opened again: the cache at once, nothing to check again.
key("Escape")
key("Return")
time.sleep(0.6)
shot("27_games_cached")
# The same games as covers, then back to the list (L3: the V key), the
# focus kept on the first game.
key("v")
time.sleep(0.6)
shot("27_games_grid")      # covers with their problem, by section
key("v")
time.sleep(0.6)
# Robot Factory (the first game): only its update needs a newer firmware;
# removing the update (the fix, the first button) makes it work again.
key("Return")
shot("27_games_update")    # Remove the update (version 2.1.0)
key("Return")              # the fix
key("Right")               # Remove
key("Return")
time.sleep(1.5)            # the toast follows the games read again
shot("27_games_update_removed")
if not any(m.endswith("works again.") and m.startswith("Robot Factory") for m in messages()):
    fail("the update removal did not fix the game: " + repr(messages()[-3:]))
# Moon Racer: the console asks for a removed update; accepting the installed
# version again (the fix, no question) makes it work again.
key("Up", 7)               # the first game, at the top
key("Return")
shot("27_games_launch")
key("Return")              # Accept the installed version again
time.sleep(1.5)            # the toast follows the games read again
if not any(m.endswith("works again.") and m.startswith("Moon Racer") for m in messages()):
    fail("the launch version reset did not fix the game: " + repr(messages()[-3:]))
# Forest Tales: the console found corrupt data; its check runs in a dialog
# with its progress and Cancel, here cancelled.
key("Up", 7)               # Check these 2 games, at the top
key("Down")                # the first game of To check
key("Return")              # icon, why, what to do
shot("27_games_details")   # Check the data (the fix, focused), Other actions
key("Return")              # Check the data (the fix)
key("Escape")              # B: cancel, well before its 4 s end
time.sleep(1)
if not any(m == "Check cancelled." for m in messages()):
    fail("the check was not cancelled: " + repr(messages()[-3:]))
# Both games of To check picked (Ⓨ: the Y key), then their data checked
# one after the other: Forest Tales corrupt, the unnamed game intact; both
# kept as such, out of To check.
key("Up", 7)               # Check these 2 games, at the top
key("Down")                # Forest Tales
key("y")
key("Down")                # the unnamed game
key("y")
shot("27_games_selected")  # 2 games selected, their check marks, the line above the sections
key("Up", 7)               # 2 games selected, at the top
key("Return")
shot("27_games_selection_menu")   # Check their data (2), Remove these games (2), …
key("Return")              # Check their data
time.sleep(2.6)            # past the first seconds: the time left shows
shot("27_games_verifying_batch")  # game 1 of 2
time.sleep(8)
shot("27_games_verified_batch")   # 2 of 2 checked: 1 corrupt (Forest Tales), 1 intact
key("Return")              # Cancel: the corrupt game stays, as such
time.sleep(1.5)            # both read again
shot("27_games_after_verify")     # Forest Tales "Corrupt (checked)" in Reinstall, still picked
with open(games_cache, "rb") as f:
    if f.read(8)[4:8] != (4).to_bytes(4, "little"):
        fail("the games cache is not the version that keeps what the check found")
# The two games picked, removed at once (their list saved first).
key("Up", 7)               # 2 games selected, at the top
key("Return")
key("Down")                # Remove these games (2)
key("Return")
shot("27_games_remove_selected")
key("Right")               # Remove
key("Return")
time.sleep(1.4)
shot("27_games_removed_selected")   # its last state: a check, 2 games removed, what that freed
time.sleep(2)              # it closes by itself
if not removal_done(2):
    fail("the games picked were not removed: " + repr(messages()[-3:]))
# To reinstall: Garden Defenders (an update without its game), removed.
key("Up", 7)               # Reinstall's buttons, at the top
key("Down", 2)             # Hedgehog Rush
shot("27_games_reinstall")
key("Return")
shot("27_games_actions")   # Remove the game (the fix), Other actions
key("Return")              # Remove the game from the console
key("Right")               # Remove
key("Return")
time.sleep(1.5)
shot("27_games_removed")
if not any(m.endswith("removed") for m in messages()):
    fail("the broken game was not removed: " + repr(messages()[-3:]))
# The rest of Reinstall: their list saved, then all of them removed at once
# (the list saved again first), each in the change history.
exports_dir = os.path.join(run_dir, "playguard_data", "exports")
key("Up", 2)               # past Hedgehog Rush: Save the list of these games, above the games
shot("27_games_reinstall_actions")
key("Return")
time.sleep(0.5)
# The newest: the games picked and removed above left one of their own.
lists = sorted(glob.glob(os.path.join(exports_dir, "games_to_reinstall_*.json")), key=os.path.getmtime)
if not lists or not os.path.exists(lists[-1][:-4] + "txt"):
    fail("the list of the games to reinstall was not saved in " + exports_dir)
with open(lists[-1], encoding="utf-8") as f:
    if "Ocean Explorer" not in f.read():
        fail("the saved list does not name Ocean Explorer: " + lists[-1])
# The same list to a secret gist (signed in): its link and QR code.
github_sign_in()
uploads_before = upload_count()
key("Right")               # Send the list online, next to it
key("Return")
shot("27_games_send_confirm")
key("Right")               # Send
key("Return")
shot("27_games_send_link")
if upload_count() != uploads_before + 1:
    fail("the gist link of the list was not recorded in " + uploads)
key("Return")              # OK
github_sign_out()
key("Right")               # Remove these 3 games, last
key("Return")
shot("27_games_remove_all")
key("Right")               # Remove
key("Return")
time.sleep(4.5)            # a step a game, the dialog's last state, then it closes by itself
shot("27_games_removed_all")
if not removal_done(3):
    fail("the games to reinstall were not all removed: " + repr(messages()[-3:]))
# Firmware or SD card: Star Pilots, the last game.
key("Down", 4)
shot("27_games_system")
key("Escape")

# Activity: All games, one game's screen, then a PDF export to the (simulated) SD card.
exports = os.path.join(run_dir, "playguard_data", "exports")
def pdfs():
    return {f for f in (os.listdir(exports) if os.path.isdir(exports) else []) if f.endswith(".pdf")}
pdfs_before = pdfs()   # the run folder is kept between local runs
key("Left")                # back to the sidebar
key("Up", steps("activity", "console"))
key("Right")               # Every account, the first chip
go_to("All games")
key("Return")              # the covers, on the first game
shot("28_activity_games")
key("Return")
shot("28_activity_game")   # its own screen: icon, figures, seven days, then a line a subject
go_to("By user account")
key("Return")
shot("28b_activity_game_accounts")   # Alice, Léo, and the time on no account
key("Escape")
key("Escape")
key("v")                   # All games as a list
shot("28c_activity_games_list")
# ZL takes what is shown (all, games, homebrew), ZR the order; both are said on the screen,
# with the way back to the default.
zl()
shot("28d_activity_games_games_only")
zr()
shot("28e_activity_games_recent")
zl()
zl()                       # all again
zr()
zr()                       # most played again
key("v")                   # covers again (the config keeps the choice)
key("Escape")
key_to_end("Up", hold=0.15)   # the top: the accounts' chips
key_to_end("Right")        # the row's last chip: Export
key("Return")              # what to export: the figures shown
shot("29a_activity_export_what")
key("Return")              # the formats
go_to("PDF")
key("Return")
shot("29_activity_export")
if not pdfs() - pdfs_before:
    fail("no new PDF export in " + exports)

# The day-by-day log: the made-up months of the archive, as the exchange format.
def journals():
    return {f for f in (os.listdir(exports) if os.path.isdir(exports) else []) if f.startswith("journal_daily_") and f.endswith(".json")}
journals_before = journals()
key_to_end("Right")        # the row's last chip: Export
key("Return")
go_to("The day-by-day log")
key("Return")
go_to("JSON", "Up")   # the formats open on the last one chosen (PDF)
key("Return")
shot("29b_activity_export_journal")
fresh = sorted(journals() - journals_before)
if not fresh:
    fail("no day-by-day log export in " + exports)
with open(os.path.join(exports, fresh[-1]), encoding="utf-8") as f:
    exported = json.load(f)
days = {r["date"] for r in exported.get("rows", [])}
if exported.get("schema") != 1 or len(days) < 90 or not any(r.get("account") == "Alice" for r in exported["rows"]):
    fail("the day-by-day log is not the made-up history: schema %r, %d days" % (exported.get("schema"), len(days)))

finish()

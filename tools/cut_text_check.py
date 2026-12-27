#!/usr/bin/env python3
"""Checks that no text of the main screen's tabs, of a few common dialogs and
of the child screen is cut short ("…"), in the console's 15 languages, at the
normal text size and the larger one.

For each language and size, starts the desktop build (build-desktop/playguard)
on the tabs, shows the short screens of Preferences, Backups, Console, Play timer and
Connections (the link on, the agent on the SD card), every tab of the rail and what the
lines of Help and about open (top to bottom), then, from Today, Stop for today:
its picker, the confirmation of the unlock it needs and the failure dialog
of that unlock (PLAYGUARD_SIM_FAIL=unlock); then Show the child. It reads
what PLAYGUARD_SIM_CUT_TEXT=1 gathered in the run folder's cut_text.txt
(Aurore's cadran/ui/cut_text.cpp: every label its box cuts, by screen; "dashboard ›
dialog" for a dialog over Today). A cut not listed in
tests/cut_text/allowed.txt fails the check; a listed one that no longer
happens is reported (the line can go). One seen on a single start of two is
only noted.

Then the main screens of the appearances that have their own (HOME_LOOKS), and
the choice of a look, where the settings went and the first steps (CHOICE), each on a start of its own.

Usage: tools/cut_text_check.py <out-dir> [language ...]
       (needs DISPLAY and xdotool: xvfb-run in CI)

tests/cut_text/allowed.txt: one cut a line, "<language> <size> <screen> <text>"
separated by tabs, "*" for any language or size; "#" starts a comment.
"""
import glob
import os
import re
import shutil
import signal
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APP = os.path.join(ROOT, "build-desktop", "playguard")
ALLOWED = os.path.join(ROOT, "tests", "cut_text", "allowed.txt")
SIZES = ("normal", "large")
HOME_LOOKS = ("mosaique", "horizon")   # the appearances with a main screen of their own
CHOICE = "choice"          # as after an update, nothing set up: the look asked, where the settings went, the first steps
TABS = 9                # the rail: Today … About
PREFS_LINES = 8          # Preferences' menu: Appearance … Sidebar
LISTS = (2, 3)           # Text size and Density open a list, not a screen (from 0)
TIMER_LINES = 7          # Play timer's lines: Per-day limits … Advanced (no pauses, the timer suspends)
ABOUT_LINES = 4          # Help and about's lines that open a screen, developer mode on: Updates … Developer
CONSOLE = 4              # the rail's tabs (from 0)
CONNECTIONS = 5
LINK_LINES = 6           # Home Assistant's lines, the link on: Connection … Advanced
LINK_ACTIONS = (3, 4)    # those that open no screen: Sync now, the integration's codes
TAB_WAIT_S = 1.3         # a tab drawn, then a sample (once a second)
# The failure dialog's line in the log (ui::error), whatever the language:
# the simulated service's refusal, as rc_text gives it.
FAILURE_LOGGED = "0x0000C88E"


def languages():
    # Aurore's ui::LANGUAGES, which config::LANGUAGES names.
    prefs = os.path.join(ROOT, "library", "aurore", "library", "include", "aurore", "cadran", "ui", "prefs.hpp")
    with open(prefs, encoding="utf-8") as f:
        m = re.search(r"LANGUAGES\[\]\s*=\s*\{([^}]*)\}", f.read())
    return [l for l in re.findall(r'"([^"]+)"', m.group(1)) if l != "system"]


def allowed():
    rules = []
    if os.path.exists(ALLOWED):
        with open(ALLOWED, encoding="utf-8") as f:
            for line in f:
                line = line.rstrip("\n")
                if not line.strip() or line.lstrip().startswith("#"):
                    continue
                parts = line.split("\t")
                if len(parts) != 4:
                    sys.exit(f"{ALLOWED}: not 4 tab-separated fields: {line!r}")
                rules.append(tuple(parts))
    return rules


def matches(rule, cut):
    return all(r in ("*", c) for r, c in zip(rule, cut))


def key(name):
    subprocess.run(["xdotool", "key", "--delay", "60", name], check=False)


# A press held this long, then this long for the screen to follow: under
# software GL on a busy machine, a press shorter than a frame can be missed.
HOLD_S = 0.06
MOVE_S = 0.35


def press(name):
    subprocess.run(["xdotool", "keydown", name, "sleep", str(HOLD_S), "keyup", name], check=False)
    time.sleep(MOVE_S)


def logged(log, text, seconds):
    """Whether `text` reaches the app's log within `seconds`."""
    end = time.time() + seconds
    while True:
        with open(log, encoding="utf-8", errors="replace") as lf:
            if text in lf.read():
                return True
        if time.time() > end:
            return False
        time.sleep(0.25)


def walk_tabs(lang, size, log):
    """Every tab of the rail, Developer, the dialogs of Stop for today, the child screen."""
    for _ in range(TABS - 1):
        key("Down")
        time.sleep(TAB_WAIT_S)
    # About, last of the rail (dev_mode in the config): under the hero, what
    # Updates, Help & diagnostics, Logs and reports and Developer open, the
    # last one down to its last line.
    press("Right")
    for line in range(ABOUT_LINES):
        press("Down")
        press("Return")
        time.sleep(TAB_WAIT_S)
        if line == ABOUT_LINES - 1:     # Developer, the only one longer than the screen
            subprocess.run(["xdotool", "key", "--delay", "40"] + ["Down"] * 40, check=False)
            time.sleep(TAB_WAIT_S)
        press("Escape")
    press("Left")
    # Today's hero: Extra time, then Stop for today below it.
    for name in ["Up"] * (TABS - 1) + ["Right", "Down", "Return"]:
        press(name)
    time.sleep(TAB_WAIT_S)          # its picker: now, or in 5 minutes
    press("Return")                 # now
    time.sleep(TAB_WAIT_S)          # the confirmation, with the unlock it needs
    press("Right")
    press("Return")                 # Unlock and apply: the unlock fails
    if not logged(log, FAILURE_LOGGED, 10):
        with open(log, encoding="utf-8", errors="replace") as lf:
            print("".join(lf.readlines()[-25:]), file=sys.stderr)   # what the app did instead
        sys.exit(f"{lang} {size}: the failure dialog did not open (see {log})")
    time.sleep(TAB_WAIT_S)          # the failure dialog
    press("Return")                 # OK
    press("Right")                  # Show the child
    press("Return")
    time.sleep(TAB_WAIT_S + 0.5)    # its entrance, then a sample


def walk_prefs():
    """Preferences' short screens (PREFS_LINES of its menu open one), then those
    of Backups and Console; from Today on the rail, and back to it."""
    for _ in range(TABS - 2):
        press("Down")
    press("Right")
    for line in range(PREFS_LINES):
        if line not in LISTS:           # a screen
            press("Return")
            time.sleep(TAB_WAIT_S)
            press("Escape")
        press("Down")
    press("Left")
    press("Up")                         # Backups: the full backup, its last line but one
    press("Right")
    for _ in range(4):
        press("Down")
    press("Up")
    press("Return")
    time.sleep(TAB_WAIT_S)
    press("Escape")
    press("Left")
    press("Up")
    press("Up")                         # Console: the versions, then the information, its last line
    press("Right")
    for way in ("Up", "Down"):
        press(way)
        press(way)
        press("Return")
        time.sleep(TAB_WAIT_S)
        press("Escape")
    press("Left")
    for _ in range(CONSOLE):
        press("Up")


def walk_timer():
    """What each line of Play timer opens (its short screens, When the time is
    up's list); from Today on the rail, and back to it."""
    press("Down")
    press("Down")
    press("Right")                      # the line marked to do
    subprocess.run(["xdotool", "key", "--delay", "60"] + ["Up"] * 12, check=False)   # the week
    for _ in range(TIMER_LINES):
        press("Down")
        press("Return")
        time.sleep(TAB_WAIT_S)
        press("Escape")
    press("Left")
    press("Up")
    press("Up")


def walk_protection():
    """Protection's screens, a homebrew protected: the PIN and its picker, the
    age restrictions and Custom's settings, the protected homebrew and their
    rules, Advanced; from Today on the rail, and back to it."""
    def screen(then=()):
        press("Return")
        time.sleep(TAB_WAIT_S)
        for name in then:
            press(name)
            time.sleep(TAB_WAIT_S)
        press("Escape")
    for _ in range(3):
        press("Down")
    press("Right")                      # PIN, to do
    screen()
    press("Up")
    # Age restrictions: Custom, the last tile, chosen: its settings come up by themselves.
    screen(["Right", "Right", "Right", "Return", "Right", "Return", "Escape"])
    for _ in range(3):                  # the PIN, Block all games, Protected homebrew
        press("Down")
    press("Return")
    time.sleep(TAB_WAIT_S)
    for _ in range(12):                 # its last line, the rules
        press("Down")
    screen()
    press("Escape")
    for _ in range(5):                  # the last line, Advanced
        press("Down")
    screen()
    press("Left")
    for _ in range(3):
        press("Up")


def walk_connections():
    """Connections' screens, the link on and its broker not answering: Home
    Assistant and what its lines open, the Lantern server, the components with
    the agent's checks; from Today on the rail, and back to it."""
    for _ in range(CONNECTIONS):
        press("Down")
    press("Right")
    press("Return")                     # Home Assistant
    time.sleep(TAB_WAIT_S)
    for line in range(LINK_LINES):
        if line not in LINK_ACTIONS:
            press("Return")
            time.sleep(TAB_WAIT_S)
            press("Escape")
        press("Down")
    press("Escape")
    for _ in range(2):                  # the Lantern server, the components
        press("Down")
        press("Return")
        time.sleep(TAB_WAIT_S)
        press("Escape")
    press("Left")
    for _ in range(CONNECTIONS):
        press("Up")


def walk_activity():
    """Activity's Summary and Hours played; from Today on the rail, and back to it."""
    press("Down")
    press("Right")                      # the accounts' chips
    for _ in range(4):                  # two rows of games, All games, Summary
        press("Down")
    for _ in range(2):
        press("Return")
        time.sleep(TAB_WAIT_S)
        press("Escape")
        press("Down")
    subprocess.run(["xdotool", "key", "--delay", "60"] + ["Up"] * 10, check=False)   # the chips
    press("Left")
    press("Up")


def walk_shore():
    """The places of the "horizon" main screen, its settings, then its child screen."""
    press("r")                      # the week
    time.sleep(TAB_WAIT_S)
    press("Left")                   # yesterday, over its limit
    time.sleep(TAB_WAIT_S)
    press("r")                      # the rules
    time.sleep(TAB_WAIT_S)
    press("Return")                 # a day edited: the keys, then what is not saved
    press("Up")
    time.sleep(TAB_WAIT_S)
    press("Return")
    press("l")                      # back to Today
    press("l")
    time.sleep(TAB_WAIT_S)
    press("p")                      # the seven sections in the sheet of +
    time.sleep(TAB_WAIT_S)
    press("Escape")
    time.sleep(TAB_WAIT_S)
    for _ in range(5):
        press("Right")              # Show the child
    press("Return")
    time.sleep(TAB_WAIT_S + 0.5)


def run(out, lang, size, look=None):
    """The cuts of one language at one size: (lang, size, screen, text); with
    `look`, those of that appearance's main screen alone, or of the first
    screens (CHOICE)."""
    base = os.path.join(out, f"{lang}-{size}" + (f"-{look}" if look else ""))
    shutil.rmtree(base, ignore_errors=True)
    data = os.path.join(base, "run", "playguard_data")
    os.makedirs(data)
    with open(os.path.join(data, "config.json"), "w") as f:
        f.write('{"schema": 1, "language": "%s", "theme": "dark", "text_size": "%s", "screens_seen": %d, "dev_mode": true, '
                '"extra_auto_restore": false, "pin_pauses": false, "pin_ask_again": false%s}'
                % (lang, size, 0 if look == CHOICE else 99, ', "look_extra": {"schema": 1, "values": {"kit/appearance": "%s"}}' % (look or "boreale") if look != CHOICE else ""))
    if not look:                        # Connections' screens with all their lines (walk_connections)
        shared = os.path.join(data, "sd", "config", "boreale")
        agent = os.path.join(data, "sd", "atmosphere", "contents", "4200000000504741")
        os.makedirs(shared)
        os.makedirs(agent)
        with open(os.path.join(shared, "link.conf"), "w") as f:
            f.write("schema=1\nenabled=1\nhost=127.0.0.1\nport=9\nallow_anonymous=1\n")
        with open(os.path.join(agent, "exefs.nsp"), "wb") as f:
            f.write(b"agent")
        with open(os.path.join(agent, "version.txt"), "w") as f:
            f.write("version=9.9.9\n")
    cuts = os.path.join(base, "run", "cut_text.txt")   # the app's working directory
    log = os.path.join(base, "app.log")
    env = dict(os.environ, LIBGL_ALWAYS_SOFTWARE="1", TZ="UTC", PLAYGUARD_SIM_NOW="1791475200",
               PLAYGUARD_SIM_STILL_FOCUS="1", PLAYGUARD_SIM_NO_FESTIVE="1", PLAYGUARD_SIM_VERSION="1.0.0:1a2b3c4",
               PLAYGUARD_SIM_CHECK_MS="0", PLAYGUARD_SIM_CUT_TEXT="1",
               # The unlock Stop for today needs fails: its failure dialog.
               PLAYGUARD_SIM_FAIL="unlock",
               PLAYGUARD_SIM_NTP="offline",
               PLAYGUARD_SIM_FORWARDERS="1",   # homebrews to protect: their rules
               # No daily update check: it would ask GitHub's real API, which answers 403
               # once a runner has used its 60 unauthenticated requests per hour. Whatever
               # still asks (the Later > Check button) finds nothing, offline.
               PLAYGUARD_SIM_NO_DAILY="1", PLAYGUARD_SIM_LATEST="offline",
               PLAYGUARD_SIM_SYS_LATEST="offline")
    if look == CHOICE:
        env["PLAYGUARD_SIM_NOT_SET_UP"] = "1"
    with open(log, "w") as lf:
        # Line-buffered, so "first screen ready" reaches the log at once; in
        # a D-Bus session of its own, as tools/desktop_smoke.py starts it.
        cmd = (["stdbuf", "-oL", "-eL"] if shutil.which("stdbuf") else []) + [APP]
        if shutil.which("dbus-run-session"):
            cmd = ["dbus-run-session", "--"] + cmd
        app = subprocess.Popen(cmd, cwd=os.path.join(base, "run"), env=env, stdout=lf, stderr=subprocess.STDOUT,
                               start_new_session=True)
    try:
        for _ in range(60):
            time.sleep(0.5)
            if app.poll() is not None:
                sys.exit(f"{lang} {size}: the app exited at start-up (see {log})")
            with open(log, encoding="utf-8", errors="replace") as lf:
                if "first screen ready" in lf.read():
                    break
        else:
            sys.exit(f"{lang} {size}: no first screen in 30 s (see {log})")
        time.sleep(TAB_WAIT_S)
        if look:
            time.sleep(TAB_WAIT_S)      # its pictures, then a sample
            if look == "horizon":
                walk_shore()
            elif look == CHOICE:
                for _ in range(2):      # the look kept: where the settings went, then the first steps
                    press("Escape")
                    time.sleep(TAB_WAIT_S)
        else:
            walk_prefs()
            walk_timer()
            walk_activity()
            walk_protection()
            walk_connections()
            walk_tabs(lang, size, log)
    finally:
        for how in (signal.SIGTERM, signal.SIGKILL):   # the D-Bus session and the app in it
            try:
                os.killpg(app.pid, how)
                app.wait(5)
            except subprocess.TimeoutExpired:
                continue
            except ProcessLookupError:
                break
    if not look:                        # the journal, written whole once the app is closed
        journal = "".join(open(path, encoding="utf-8", errors="replace").read()
                          for path in glob.glob(os.path.join(data, "logs", "sessions", "*.txt")))
        for screen in ("look", "language", "start", "controllers", "notices", "sidebar", "logs"):
            if f"screen 'pf_screen_{screen}' opened" not in journal:
                sys.exit(f"{lang} {size}: Preferences' screen '{screen}' was not opened (see {data}/logs)")
        if "protection: age restrictions opened" not in journal:
            sys.exit(f"{lang} {size}: the age restrictions were not opened (see {data}/logs)")
        for screen in ("advanced", "custom level", "homebrew rules"):
            if f"protection: screen '{screen}' opened" not in journal:
                sys.exit(f"{lang} {size}: Protection's screen '{screen}' was not opened (see {data}/logs)")
        for screen in ("link", "published", "orders", "advanced"):
            if f"Home Assistant: screen '{screen}' opened" not in journal:
                sys.exit(f"{lang} {size}: Home Assistant's screen '{screen}' was not opened (see {data}/logs)")
        for logged_line in ("broker's settings opened", "Lantern server: screen opened"):
            if logged_line not in journal:
                sys.exit(f"{lang} {size}: no '{logged_line}' in the journal (see {data}/logs)")
        for screen in ("summary", "hours"):
            if f"activity screen '{screen}' opened" not in journal:
                sys.exit(f"{lang} {size}: Activity's screen '{screen}' was not opened (see {data}/logs)")
        for screen in ("bedtime", "extra", "advanced"):
            if f"play timer: screen '{screen}' opened" not in journal:
                sys.exit(f"{lang} {size}: Play timer's screen '{screen}' was not opened (see {data}/logs)")
    found = []
    if os.path.exists(cuts):
        with open(cuts, encoding="utf-8") as f:
            for line in f:
                screen, _, text = line.rstrip("\n").partition("\t")
                found.append((lang, size, screen, text))
    return found


def confirmed(out, lang, size, look, rules):
    """The cuts of a start, those no rule allows seen again on a second one:
    a sample can fall between two layouts (the footer's hints, drawn anew as
    the minute changes), and a text that is really cut is cut every time."""
    cuts = run(out, lang, size, look)
    unexpected = {c for c in cuts if not any(matches(r, c) for r in rules)}
    if not unexpected:
        return cuts
    again = set(run(out, lang, size, look))
    for cut in sorted(unexpected - again):
        print("note: cut once, not on a second start:", chr(9).join(cut))
    return [c for c in cuts if c not in unexpected or c in again]


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = os.path.abspath(sys.argv[1])
    langs = sys.argv[2:] or languages()
    rules = allowed()
    used = set()
    new = []
    for lang in langs:
        for size in SIZES:
            cuts = [cut for look in (None, *HOME_LOOKS, CHOICE) for cut in confirmed(out, lang, size, look, rules)]
            for cut in cuts:
                hit = [r for r in rules if matches(r, cut)]
                used.update(hit)
                if not hit:
                    new.append(cut)
            print(f"{lang} {size}: {len(cuts)} cut")
    # A "*" rule only when every language ran (CI splits them in shards).
    every = set(langs) >= set(languages())
    for rule in rules:
        if rule not in used and ((rule[0] == "*" and every) or rule[0] in langs):
            print(f"note: no longer cut, the line can go: {chr(9).join(rule)}")
    if new:
        print(f"{len(new)} text(s) cut short (add a line to tests/cut_text/allowed.txt only if it is meant):")
        for cut in new:
            print("\t".join(cut))
        return 1
    print(f"cut text check: {len(langs)} languages, {len(SIZES)} sizes, nothing cut that is not allowed")
    return 0


if __name__ == "__main__":
    sys.exit(main())

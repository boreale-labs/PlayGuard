#!/usr/bin/env python3
"""Static checks on the layout of source/ (run in CI and by `make check`).

Errors:
- an include going up the layers: source/ui, source/view and source/util
  never include activity/ or tab/ (they ask the screens through ui::app_hooks,
  ui/app_hooks.hpp, or Aurore's ui::hooks); source/action includes only the screens a flow opens
  itself, listed below with why;
- a C file of source/core that needs no console service (every one but the
  CONSOLE_ONLY ones below) missing from the desktop build's list
  (CMakeLists.txt, which leaves source/core/*.c out and adds those back by
  hand: the simulator shares them) unless NOT_ON_DESKTOP says why, or from
  the host tests' sources (Makefile); a name below that is no file any more;
- a suite of tests/ that does not return what CHECK_DONE says: it cannot fail;
- a submodule of library/ (every one .gitmodules lists: Aurore, boreale-kit,
  boreale-link, boreale-site) pointing at a commit that is no `vX.Y.Z` tag of
  its repository (a release of the app follows the releases of its libraries;
  main may follow a commit). Tags that cannot be listed (no network) are an
  error too: the pin is not known to be a release. With
  --allow-unreleased-pins (the host tests on a pull request) it is a warning,
  tags that cannot be listed a note, and the `release-gate` job
  (release-gate.yml), which runs without the flag on release pull requests labelled
  `release-ready` only, keeps one from merging until every pin is a release.

Usage: tools/check_sources.py [--allow-unreleased-pins] [repo-root]
"""
import glob
import os
import re
import subprocess
import sys

ARGS = [a for a in sys.argv[1:] if not a.startswith("--")]
ALLOW_UNRELEASED_PINS = "--allow-unreleased-pins" in sys.argv[1:]
ROOT = ARGS[0] if ARGS else "."
errors = []

# --------------------------------------------------------------- includes
# Below the screens: never activity/ nor tab/.
LOWER = ["source/ui", "source/view", "source/util"]
UPWARD = re.compile(r'^\s*#\s*include\s+"((?:activity|tab)/[^"]+)"', re.M)

# A flow that opens its own screen includes it (the flow is the screen's way
# in); nothing else of source/action includes a screen.
ACTION_SCREENS = {
    "source/action/clock_check.cpp": {"tab/clock_tab.hpp"},                     # opens the network clock's screen
    "source/action/folders_flow.cpp": {"activity/init_error_activity.hpp"},     # the screen of a move that stopped
    "source/action/first_read.hpp": {"activity/task_screen.hpp"},                # the first reads' screen
    "source/action/fw_gate.cpp": {"activity/firmware_gate_activity.hpp"},       # the firmware screen
    "source/action/game_cover.cpp": {"activity/icon_sheet.hpp"},                # the sheet of pictures
    "source/action/game_notice.cpp": {"activity/game_check_activity.hpp"},      # the installed games check
    "source/action/ha_update_flow.cpp": {"activity/ha_update_activity.hpp"},    # the integration's What's new
    "source/action/message_links.cpp": {"activity/game_activity.hpp",           # what a message's button opens
                                        "activity/about_screens.hpp"},
    "source/action/notice_sources.cpp": {"activity/onboarding_activity.hpp",           # what the bell's entries open:
                                  "activity/pin_activity.hpp",                  # First steps, the PIN,
                                  "activity/companion_activity.hpp",            # the phone app, the network clock,
                                  "activity/console_screens.hpp",               # Console's Information
                                  "tab/clock_tab.hpp"},
    "source/action/profile_flow.cpp": {"activity/profiles_activity.hpp"},       # the profiles' screen
    "source/action/sys_notes_flow.cpp": {"activity/sys_notes_activity.hpp"},    # the release notes' screen
}


def sources(folder):
    for path in sorted(glob.glob(f"{ROOT}/{folder}/**/*", recursive=True)):
        if path.endswith((".c", ".cpp", ".h", ".hpp")):
            yield os.path.relpath(path, ROOT).replace(os.sep, "/"), open(path, encoding="utf-8").read()


for folder in LOWER:
    for rel, text in sources(folder):
        for inc in UPWARD.findall(text):
            errors.append(f'{rel} includes "{inc}": {folder}/ is below the screens (ask them through ui/app_hooks.hpp)')
seen = set()
for rel, text in sources("source/action"):
    allowed = ACTION_SCREENS.get(rel, set())
    for inc in UPWARD.findall(text):
        seen.add((rel, inc))
        if inc not in allowed:
            errors.append(f'{rel} includes "{inc}": a flow includes only a screen it opens '
                          "(else through ui/app_hooks.hpp; or list it in tools/check_sources.py, ACTION_SCREENS)")
for rel, allowed in sorted(ACTION_SCREENS.items()):
    for inc in sorted(allowed - {i for r, i in seen if r == rel}):
        errors.append(f'tools/check_sources.py: ACTION_SCREENS lists "{inc}" for {rel}, which does not include it')

# ------------------------------------------------------------ source/core
# The console's own that are PlayGuard's, here or in its module (the kit's are checked by its own CI): the simulator stands in for them on the desktop
# (source/sim/), or the desktop has no use for them.
CONSOLE_ONLY = {
    "play_totals.c": "the play times kept between the console's reads (playstats.c); tested in boreale-link",
    "album.c": "sim_album.cpp",
    "console_author.c": "sim_author.c",
    "console_info.c": "sim_console.c",
    "forwarder.c": "sim_forwarder.cpp",
    "gamecheck.c": "sim_gamecheck.c",
    "gate_nx.c": "the PIN gate's .nro",
    "owned_log_nx.c": "sim_playstats.c",
    "pctl_dump.c": "sim_pctl.c",
    "pctl_ops.c": "sim_pctl.c",
    "play_journal_nx.c": "sim_playstats.c",
    "playstats.c": "sim_playstats.c",
    "time_ops.c": "sim_time.c",
}
# Console-free, host-tested, but not in the desktop build.
NOT_ON_DESKTOP = {
    "gate_screen.c": "the PIN gate's screen (stb, built for the console only)",
    "gate_text.c": "the PIN gate's texts",
    "playstats_logic.c": "the raw play log: sim_playstats.c makes the figures themselves",
}


def read(path):
    try:
        return open(f"{ROOT}/{path}", encoding="utf-8").read()
    except OSError:
        errors.append(f"{path} not found")
        return ""


# PlayGuard's service layer is in two folders: the app's (source/core) and its module of the shared agent
# (library/boreale-link/modules/playguard/core, $(PG) in the Makefile, ${PLAYGUARD_MODULE} in CMakeLists.txt).
MODULE_CORE = "library/boreale-link/modules/playguard/core"
cmake = set(re.findall(r"\$\{(?:CMAKE_CURRENT_SOURCE_DIR\}/source|PLAYGUARD_MODULE\})/core/(\w+\.c)\b", read("CMakeLists.txt")))
make = set(re.findall(r"(?:\bsource|\$\(PG\))/core/(\w+\.c)\b", read("Makefile")))
core = {os.path.basename(p) for p in glob.glob(f"{ROOT}/source/core/*.c") + glob.glob(f"{ROOT}/{MODULE_CORE}/*.c")}
if not cmake or not make or not core:
    errors.append("no source/core/*.c found in CMakeLists.txt, the Makefile or source/core")
for name in sorted(set(CONSOLE_ONLY) | set(NOT_ON_DESKTOP)):
    if name not in core:
        errors.append(f"tools/check_sources.py names source/core/{name}, which is not there any more")
for name in sorted(core - set(CONSOLE_ONLY)):
    if name not in NOT_ON_DESKTOP and name not in cmake:
        errors.append(f"source/core/{name} needs no console service but the desktop build leaves it out: add it "
                      "to CMakeLists.txt's console-free list (or, if the console needs it, to CONSOLE_ONLY in "
                      "tools/check_sources.py)")
    if name not in make:
        errors.append(f"source/core/{name} needs no console service but no host test builds it (Makefile)")
for name in sorted(cmake & set(CONSOLE_ONLY)):
    errors.append(f"CMakeLists.txt adds source/core/{name} to the desktop build, which "
                  f"tools/check_sources.py says is the console's ({CONSOLE_ONLY[name]})")

# ------------------------------------------------------- the libraries' tags
def git(*args):
    return subprocess.run(["git", "-C", ROOT, *args], capture_output=True, text=True, timeout=60)


def submodules():
    """[(path, url)] of the submodules .gitmodules lists, in file order."""
    listed = git("config", "-f", ".gitmodules", "--get-regexp", r"^submodule\..*\.path$")
    found = []
    for line in listed.stdout.splitlines():
        name, path = line.split(None, 1)
        url = git("config", "-f", ".gitmodules", "--get", name[:-len("path")] + "url").stdout.strip()
        found.append((path, url))
    return found


def check_library_tag(path, url):
    pin = git("ls-tree", "HEAD", path)
    fields = pin.stdout.split()
    if pin.returncode != 0 or len(fields) < 3 or fields[0] != "160000":
        return  # not a git checkout, or no such submodule
    sha = fields[2]
    if not url:
        errors.append(f".gitmodules has no url for {path}")
        return
    try:
        tags = subprocess.run(["git", "ls-remote", "--tags", url], capture_output=True, text=True, timeout=60)
    except subprocess.TimeoutExpired:
        tags = None
    if tags is None or tags.returncode != 0:
        message = f"the tags of {url} could not be listed, {path}'s pin not checked"
        if ALLOW_UNRELEASED_PINS:
            print("sources check:", message)
        else:
            errors.append(message)
        return
    release = re.compile(r"^refs/tags/v\d+\.\d+\.\d+(\^\{\})?$")
    if not any(line.split()[0] == sha for line in tags.stdout.splitlines() if release.match(line.split()[1])):
        message = (f"{path} points at {sha[:12]}, which is no vX.Y.Z tag of {url.rsplit('/', 1)[-1].removesuffix('.git')}: "
                   "a release of the app follows the releases of its libraries (the pins-repin workflow "
                   "points it at the tag once the library has one: merge the library's release pull request first)")
        if ALLOW_UNRELEASED_PINS:
            print("WARNING:", message, "(allowed here, a release pull request needs a tag)")
        else:
            errors.append(message)


for lib_path, lib_url in submodules():
    check_library_tag(lib_path, lib_url)

# ------------------------------------------------------------- host tests
# CHECK_DONE (boreale-kit's tests/check.h) hands main() the exit status: not
# returned, the suite says how many checks failed and still passes.
UNRETURNED = re.compile(r"^(?![ \t]*(?://|\*|#))(?![^\n]*\breturn[ \t]+CHECK_DONE\b)[^\n]*\bCHECK_DONE[ \t]*\(", re.M)
for rel, text in sources("tests"):
    for match in UNRETURNED.finditer(text):
        line = text.count("\n", 0, match.start()) + 1
        errors.append(f"{rel}:{line}: CHECK_DONE without `return`: the suite passes whatever its checks say")

for e in errors:
    print("ERROR:", e)
print(f"sources check: {len(errors)} error(s)")
sys.exit(1 if errors else 0)

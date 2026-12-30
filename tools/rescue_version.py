#!/usr/bin/env python3
"""The recovery sysmodule's own version (sysmodule/rescue/version.json):
"version", which the app compares to know whether the module on the card is the
one it carries, and "sources", a fingerprint of what the module is built from.

The number goes up only when the module changes, so that a new PlayGuard with
the same module asks for no update and no restart. The host test
(tools/test_rescue_version.py) fails when the sources no longer match the
fingerprint; then:

  rescue_version.py --bump            # 2.0.0 -> 2.0.1 (or --bump minor, major)

The sources are the module's .c files, every header of the repository and its
submodules they include, its Makefile and its program description. C comments
and spacing do not count. The toolchain (libnx) does not either: bump by hand
when a new one has to reach the consoles.

  rescue_version.py [--check] [--root <repository>]
"""
import argparse
import hashlib
import json
import os
import re
import sys

VERSION_JSON = "sysmodule/rescue/version.json"
# As sysmodule/rescue/Makefile: SOURCES with its CFILES, and INCLUDES.
C_FILES = ("sysmodule/rescue/source/main.c", "library/boreale-link/modules/playguard/core/rescue.c",
           "source/core/hbl_lock.c")
INCLUDES = ("source/core", "library/boreale-link/modules/playguard/core", "library/boreale-kit/source")
BUILT_WITH = ("sysmodule/rescue/Makefile", "sysmodule/common.mk", "sysmodule/rescue/playguard-rescue.json")

COMMENT_OR_STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/', re.S)


def read(root, path):
    with open(os.path.join(root, path), encoding="utf-8") as f:
        return f.read()


def code_of(text):
    """C without its comments and spacing; strings stay as they are."""
    text = COMMENT_OR_STRING.sub(lambda m: " " if m.group(0)[0] == "/" else m.group(0), text)
    return "\n".join(line for line in (" ".join(raw.split()) for raw in text.split("\n")) if line)


def sources(root):
    """The files, repository-relative and sorted."""
    seen, todo = set(), list(C_FILES)
    while todo:
        path = todo.pop()
        if path in seen:
            continue
        seen.add(path)
        for name in re.findall(r'^\s*#\s*include\s+"([^"]+)"', read(root, path), re.M):
            for folder in (os.path.dirname(path), *INCLUDES):
                found = os.path.normpath(os.path.join(folder, name)).replace(os.sep, "/")
                if os.path.isfile(os.path.join(root, found)):
                    todo.append(found)
                    break
            else:
                sys.exit(f"rescue_version.py: {path} includes {name}, not found (git submodule update --init?)")
    return sorted(seen | set(BUILT_WITH))


def fingerprint(root):
    digest = hashlib.sha256()
    for path in sources(root):
        text = read(root, path)
        if path.endswith((".c", ".h")):
            text = code_of(text)
        # The file's name, not its folder: a move changes nothing in the module.
        digest.update(f"{os.path.basename(path)}\0{text}\0".encode())
    return digest.hexdigest()


def stored(root):
    return json.loads(read(root, VERSION_JSON))


def bumped(version, part):
    major, minor, patch = (int(n) for n in version.split("."))
    return {"major": f"{major + 1}.0.0", "minor": f"{major}.{minor + 1}.0", "patch": f"{major}.{minor}.{patch + 1}"}[part]


def write(root, version, digest):
    with open(os.path.join(root, VERSION_JSON), "w", encoding="utf-8") as f:
        f.write(json.dumps({"version": version, "sources": digest}, indent=2) + "\n")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--root", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
    how = p.add_mutually_exclusive_group()
    how.add_argument("--check", action="store_true")
    how.add_argument("--bump", nargs="?", const="patch", choices=("patch", "minor", "major"))
    a = p.parse_args()
    now, have = fingerprint(a.root), stored(a.root)
    if a.bump:
        if now == have["sources"]:
            sys.exit("rescue_version.py: the module has not changed, its version stays " + have["version"])
        have["version"] = bumped(have["version"], a.bump)
        write(a.root, have["version"], now)
    elif now != have["sources"]:
        sys.exit("rescue_version.py: the recovery sysmodule changed: run tools/rescue_version.py --bump")
    print(have["version"])


if __name__ == "__main__":
    main()

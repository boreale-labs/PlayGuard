#!/usr/bin/env python3
"""Checks that CI runs every smoke scenario (run in CI and by `make check`).

The desktop-smoke shards name their scenarios by hand
(.github/workflows/build.yml, the matrix of desktop-smoke-shard): one left out
would never run there, and nothing would say so. The scenarios are the ones
tools/smoke_all.py finds in tools/desktop_smoke.py.

Errors:
- a scenario in no shard;
- a name in a shard that is no scenario (desktop_smoke.py would run its
  default tour under that name), or a scenario in two shards;
- a shard of the matrix's list without scenarios.

Usage: tools/check_smoke_shards.py [repo-root]
"""
import os
import re
import sys

import smoke_all

ROOT = sys.argv[1] if len(sys.argv) > 1 else "."
WORKFLOW = ".github/workflows/build.yml"
OTHER_TOOLS = {"cuttext"}   # tools/cut_text_check.py, one shard per group of languages


def shards(text):
    """The matrix's shard names, and the scenarios of each one of `include`."""
    job = re.search(r"^  desktop-smoke-shard:\n(.*?)(?=^  \S)", text, re.M | re.S)
    names = re.search(r"^ +shard: \[([^\]]*)\]", job.group(1), re.M) if job else None
    if not names:
        sys.exit(f"{WORKFLOW}: no shard list in the job desktop-smoke-shard (tools/check_smoke_shards.py reads it)")
    listed = [n.strip() for n in names.group(1).split(",") if n.strip()]
    included = {m.group(1): m.group(2).split()
                for m in re.finditer(r"^ +- shard: (\S+)\n +scenarios: (.+)$", job.group(1), re.M)}
    return listed, included


def main():
    with open(os.path.join(ROOT, WORKFLOW), encoding="utf-8") as f:
        listed, included = shards(f.read())
    known = smoke_all.scenarios()
    errors = [f"the shard {name} has no scenarios" for name in listed if name not in included]
    where = {}
    for shard, names in included.items():
        for name in names:
            if name in OTHER_TOOLS:
                continue
            if name not in known:
                errors.append(f"the shard {shard} names {name}, which is no scenario of tools/desktop_smoke.py")
            where.setdefault(name, []).append(shard)
    errors += [f"the scenario {name} is in no shard: CI never runs it" for name in known if name not in where]
    errors += [f"the scenario {name} is in several shards: {', '.join(s)}" for name, s in where.items() if len(s) > 1]
    for e in errors:
        print(f"error: {WORKFLOW}: {e}", file=sys.stderr)
    if errors:
        print(f"{len(errors)} error(s) in the smoke shards")
        return 1
    print(f"smoke shards OK: {len(known)} scenarios, each in one shard")
    return 0


if __name__ == "__main__":
    sys.exit(main())

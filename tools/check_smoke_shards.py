#!/usr/bin/env python3
"""Checks that CI runs every smoke scenario (run in CI and by `make check`).

The desktop-smoke shards name their scenarios by hand
(.github/workflows/build.yml, SHARDS in the `changes` job, which makes the
matrix of desktop-smoke-shard from it): one left out would never run there,
and nothing would say so. The scenarios are the ones tools/smoke_all.py finds
in tools/desktop_smoke.py.

Errors:
- a scenario in no shard;
- a name in a shard that is no scenario (desktop_smoke.py would run its
  default tour under that name), or a scenario in two shards;
- a shard without scenarios, or named twice.

Usage: tools/check_smoke_shards.py [repo-root]
"""
import os
import re
import sys

import smoke_all

ROOT = sys.argv[1] if len(sys.argv) > 1 else "."
WORKFLOW = ".github/workflows/build.yml"


def shards(text):
    """SHARDS's lines, `name: scenarios`, as (name, scenarios) pairs: the
    words that start with `+` are packages, not scenarios."""
    block = re.search(r"^( +)SHARDS: \|\n((?:\1  .*\n)+)", text, re.M)
    if not block:
        sys.exit(f"{WORKFLOW}: no SHARDS list in the job changes (tools/check_smoke_shards.py reads it)")
    pairs = []
    for line in block.group(2).splitlines():
        name, _, words = line.partition(":")
        pairs.append((name.strip(), [w for w in words.split() if not w.startswith("+")]))
    return pairs


def main():
    with open(os.path.join(ROOT, WORKFLOW), encoding="utf-8") as f:
        pairs = shards(f.read())
    known = smoke_all.scenarios()
    names = [name for name, _ in pairs]
    errors = [f"the shard {name} has no scenarios" for name, scenarios in pairs if not scenarios]
    errors += [f"the shard {name} is named twice" for name in dict.fromkeys(names) if names.count(name) > 1]
    where = {}
    for shard, scenarios in pairs:
        for name in scenarios:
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

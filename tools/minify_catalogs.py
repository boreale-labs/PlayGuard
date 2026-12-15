#!/usr/bin/env python3
"""Minify the JSON catalogs of a resources folder, in place (Switch build only).

The .nro is not compressed (hbmenu loads it as it is), and the 15 languages'
catalogs, indented for people, are the biggest part of its RomFS. CMakeLists.txt
runs this on the assembled copy (build/resources), never on the sources: the
files in resources/ stay readable. The text is the same: the script reads each
file back and stops if the parsed document differs. Keys keep their order,
non-ASCII characters stay as they are (UTF-8), and the output depends on the
input only, so the reproducible-zips check holds.

Usage: tools/minify_catalogs.py <folder>   (every *.json under <folder>/i18n)
"""
import json
import os
import sys


def minify(path):
    with open(path, "rb") as f:
        raw = f.read()
    doc = json.loads(raw.decode("utf-8"))
    out = json.dumps(doc, ensure_ascii=False, separators=(",", ":")).encode("utf-8")
    if json.loads(out.decode("utf-8")) != doc:
        raise SystemExit(f"{path}: minified text differs from the source")
    if len(out) < len(raw):
        with open(path, "wb") as f:
            f.write(out)
    return len(raw), min(len(out), len(raw))


def main(argv):
    if len(argv) != 2:
        print(__doc__, file=sys.stderr)
        return 2
    before = after = count = 0
    for root, _dirs, files in os.walk(os.path.join(argv[1], "i18n")):
        for name in sorted(files):
            if name.endswith(".json"):
                b, a = minify(os.path.join(root, name))
                before, after, count = before + b, after + a, count + 1
    print(f"minify_catalogs: {count} catalogs, {before} -> {after} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))

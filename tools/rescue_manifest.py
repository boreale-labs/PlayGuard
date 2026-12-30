#!/usr/bin/env python3
"""Writes the recovery sysmodule's manifest, playguard-rescue.json: which build
its playguard-rescue.nsp is and which proof it writes, for the app to read
before it downloads or installs one. Same shape (schema 1) as the agent's
boreale-link.json (library/boreale-link/agent/README.md, "The manifests"):

- "version": the module's own (sysmodule/rescue/version.json), which goes up only
  when the module changes (tools/rescue_version.py);
- "protocol": the format of the proof it writes (RESCUE_PROOF_FORMAT, core/rescue.h).
  An app believes a module of its own number only;
- "kit", "commit": boreale-kit's and PlayGuard's commits it was built from;
- "files": one entry per console.

  rescue_manifest.py <playguard-rescue.nsp> <out.json> [--root <repository>] [--commit <sha>]

--commit: the full commit the build is named after (CI: a pull request's head,
not its merge commit); the checkout's when it is not given or empty.
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys

SCHEMA = 1
NAME = "playguard-rescue"
TID = "0x4200000000505247"
RESCUE_H = "library/boreale-link/modules/playguard/core/rescue.h"
VERSION_JSON = "sysmodule/rescue/version.json"


def fail(why):
    sys.exit(f"rescue_manifest.py: {why}")


def read(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def version(root):
    found = json.loads(read(os.path.join(root, VERSION_JSON))).get("version", "")
    if not re.fullmatch(r"\d+\.\d+\.\d+", found):
        fail(f"no version in {VERSION_JSON}")
    return found


def proof_format(root):
    found = re.findall(r"^#define RESCUE_PROOF_FORMAT\s+(\d+)\s*$", read(os.path.join(root, RESCUE_H)), re.M)
    if len(found) != 1 or int(found[0]) < 1:
        fail(f"RESCUE_PROOF_FORMAT is not a plain number in {RESCUE_H}")
    return int(found[0])


def rev_parse(root, what):
    done = subprocess.run(["git", "-C", root, "rev-parse", "--verify", "-q", what], capture_output=True, text=True)
    return done.stdout.strip() if done.returncode == 0 else ""


def manifest(root, nsp, commit):
    with open(nsp, "rb") as f:
        data = f.read()
    if data[:4] != b"PFS0":
        fail(f"{nsp} is not an exefs (PFS0)")
    commit = commit or rev_parse(root, "HEAD")
    kit = rev_parse(root, "HEAD:library/boreale-kit")
    for what, sha in (("commit", commit), ("boreale-kit commit", kit)):
        if not re.fullmatch(r"[0-9a-f]{40}", sha):
            fail(f"no full {what} ('{sha}')")
    digest = hashlib.sha256(data).hexdigest()
    return {
        "schema": SCHEMA,
        "name": NAME,
        "version": version(root),
        "protocol": proof_format(root),
        "tid": TID,
        "sha256": digest,
        "kit": kit,
        "commit": commit,
        "files": [{"platform": "switch", "name": NAME + ".nsp", "size": len(data), "sha256": digest}],
    }


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("nsp")
    p.add_argument("out")
    p.add_argument("--root", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
    p.add_argument("--commit", default="")
    a = p.parse_args()
    text = json.dumps(manifest(a.root, a.nsp, a.commit), indent=2) + "\n"
    with open(a.out, "w", encoding="utf-8") as f:
        f.write(text)
    print(text, end="")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Tests of tools/rescue_manifest.py: what it writes for this checkout, checked
as the app reads it (boreale-kit's component::parse_manifest), and what it
refuses."""
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
NSP = b"PFS0" + bytes(range(256))
COMMIT = "0123456789abcdef0123456789abcdef01234567"


def text(path):
    with open(os.path.join(ROOT, path), encoding="utf-8") as f:
        return f.read()


class Manifest(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)

    def run_tool(self, data, *args):
        nsp, self.out = (os.path.join(self.dir.name, n) for n in ("module.nsp", "playguard-rescue.json"))
        with open(nsp, "wb") as f:
            f.write(data)
        return subprocess.run([sys.executable, os.path.join(HERE, "rescue_manifest.py"), nsp, self.out, *args],
                              capture_output=True, text=True)

    def test_what_the_app_reads(self):
        done = self.run_tool(NSP, "--commit", COMMIT)
        self.assertEqual(done.returncode, 0, done.stderr)
        with open(self.out, encoding="utf-8") as f:
            m = json.load(f)
        digest = hashlib.sha256(NSP).hexdigest()
        self.assertEqual(m["schema"], 1)
        self.assertEqual(m["name"] + ".json", "playguard-rescue.json")
        self.assertEqual(m["version"], json.loads(text("sysmodule/rescue/version.json"))["version"])
        self.assertEqual(m["commit"], COMMIT)
        self.assertRegex(m["kit"], r"^[0-9a-f]{40}$")
        self.assertEqual(m["sha256"], digest)
        self.assertEqual(m["files"], [{"platform": "switch", "name": "playguard-rescue.nsp", "size": len(NSP), "sha256": digest}])

    def test_its_contract_is_the_proof_it_writes(self):
        self.run_tool(NSP, "--commit", COMMIT)
        with open(self.out, encoding="utf-8") as f:
            m = json.load(f)
        # The proof's label, as the host test of the module's own code pins it.
        self.assertIn(f'"playguard-rescue/{m["protocol"]}\\n', text("tests/rescue/test.c"))

    def test_its_program_id_is_the_modules(self):
        self.run_tool(NSP, "--commit", COMMIT)
        with open(self.out, encoding="utf-8") as f:
            m = json.load(f)
        self.assertEqual(m["tid"], json.loads(text("sysmodule/rescue/playguard-rescue.json"))["program_id"])
        self.assertEqual(m["tid"], "0x" + re.search(r"^RESCUE_TID := (\d+)$", text("Makefile"), re.M).group(1))

    def test_the_checkouts_commit_by_default(self):
        done = self.run_tool(NSP, "--commit", "")
        self.assertEqual(done.returncode, 0, done.stderr)
        head = subprocess.run(["git", "-C", ROOT, "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
        self.assertEqual(json.loads(done.stdout)["commit"], head)

    def test_refused(self):
        for data, args in ((b"NRO0" + NSP, ()), (b"", ()), (NSP, ("--commit", "0123456"))):
            done = self.run_tool(data, *args)
            self.assertNotEqual(done.returncode, 0)
            self.assertFalse(os.path.exists(self.out))


if __name__ == "__main__":
    unittest.main()

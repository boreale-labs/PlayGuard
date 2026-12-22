#!/usr/bin/env python3
"""Tests of the screens' image in tools/release_page.sh: attached, and said as
missing when it cannot be made. `gh` is a stand-in serving two made-up
releases from a folder: no network, nothing published."""
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
import zipfile
import struct
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
HAVE_IM = bool(shutil.which("magick") or shutil.which("convert"))
ZIP, SHEET = "playguard-screens.zip", "playguard-screens-changed.png"
NOTES = "## [2.0.0](https://github.com/o/r/compare/v1.0.0...v2.0.0) (2026-01-01)\n\n### Features\n\n* a thing\n"

# FAKE/<tag>/ holds a release's assets; what it does not know fails, as gh
# does for what a release does not have.
GH = r'''#!/bin/bash
echo "$*" >> "$FAKE/calls"
case "$1 $2" in
  "release view")
    case "$*" in
      *"--json body"*) cat "$FAKE/notes.md" ;;
      *"--json assets --jq"*) [ -z "${FAIL_LIST:-}" ] && ls "$FAKE/$3" ;;
      *) exit 1 ;;
    esac ;;
  "release download") mkdir -p "$7"; cp "$FAKE/$3/$5" "$7/" ;;
  "release upload") [ -z "${FAIL_UPLOAD:-}" ] && cp "$5" "$FAKE/$3/" ;;
  "release edit") exit 0 ;;
  *) exit 1 ;;
esac
'''


def png(grey):
    """A 64x36 image of one grey."""
    chunk = lambda kind, data: (struct.pack(">I", len(data)) + kind + data
                                + struct.pack(">I", zlib.crc32(kind + data)))
    rows = (b"\0" + bytes([grey]) * 64) * 36
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", 64, 36, 8, 0, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))


class ReleasePage(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, self.tmp)
        self.fake = os.path.join(self.tmp, "fake")
        self.bin = os.path.join(self.tmp, "bin")
        os.makedirs(self.fake)
        os.makedirs(self.bin)
        with open(os.path.join(self.fake, "notes.md"), "w", encoding="utf-8") as f:
            f.write(NOTES)
        with open(os.path.join(self.bin, "gh"), "w", encoding="utf-8") as f:
            f.write(GH)
        os.chmod(os.path.join(self.bin, "gh"), 0o755)

    def release(self, tag, grey=None):
        os.makedirs(os.path.join(self.fake, tag))
        if grey is not None:
            with zipfile.ZipFile(os.path.join(self.fake, tag, ZIP), "w") as z:
                z.writestr("smoke/01.png", png(grey))

    def path_without_imagemagick(self):
        """The tools the script needs, and no ImageMagick."""
        for tool in ("bash", "python3", "unzip", "sed", "head", "mktemp", "dirname", "cat", "cmp", "grep", "ls",
                     "cp", "mkdir"):
            os.symlink(shutil.which(tool), os.path.join(self.bin, tool))
        return self.bin

    def run_page(self, path=None, **env):
        """The script's `screens` output, its log and the image attached."""
        out = os.path.join(self.tmp, "output")
        env = {"PATH": path or self.bin + os.pathsep + os.environ["PATH"], "HOME": self.tmp, "FAKE": self.fake,
               "GH_REPO": "o/r", "GITHUB_OUTPUT": out, "GITHUB_STEP_SUMMARY": os.path.join(self.tmp, "summary"),
               "RELEASE_DISCUSSION_CATEGORY": "none", **env}
        p = subprocess.run(["bash", os.path.join(HERE, "release_page.sh"), "v2.0.0", "--apply"], cwd=self.tmp,
                           env=env, capture_output=True, text=True)
        log = p.stdout + p.stderr
        # Whatever happens to the image, the page is laid out.
        self.assertEqual(p.returncode, 0, log)
        with open(os.path.join(self.fake, "calls"), encoding="utf-8") as f:
            self.assertIn("release edit v2.0.0 --title PlayGuard 2.0.0", f.read())
        with open(out, encoding="utf-8") as f:
            screens = f.read().strip()
        return screens, log, os.path.exists(os.path.join(self.fake, "v2.0.0", SHEET))

    @unittest.skipUnless(HAVE_IM, "needs ImageMagick")
    def test_attached(self):
        self.release("v1.0.0", 20)
        self.release("v2.0.0", 220)
        screens, log, attached = self.run_page()
        self.assertEqual((screens, attached), ("screens=ok", True), log)

    @unittest.skipUnless(HAVE_IM, "needs ImageMagick")
    def test_no_screen_changed(self):
        self.release("v1.0.0", 20)
        self.release("v2.0.0", 20)
        screens, log, attached = self.run_page()
        self.assertEqual((screens, attached), ("screens=none", False), log)
        self.assertNotIn("::error", log)

    @unittest.skipUnless(HAVE_IM, "needs ImageMagick")
    def test_upload_refused(self):
        self.release("v1.0.0", 20)
        self.release("v2.0.0", 220)
        screens, log, _ = self.run_page(FAIL_UPLOAD="1")
        self.assertEqual(screens, "screens=missing", log)
        self.assertIn("::error", log)

    def test_without_imagemagick(self):
        # Even with the same names on both sides, where the comparison alone
        # used to say "0 changed".
        self.release("v1.0.0", 20)
        self.release("v2.0.0", 220)
        screens, log, attached = self.run_page(path=self.path_without_imagemagick())
        self.assertEqual((screens, attached), ("screens=missing", False), log)
        self.assertIn("::error", log)
        self.assertIn("ImageMagick is needed", log)

    def test_assets_not_listed(self):
        self.release("v1.0.0", 20)
        self.release("v2.0.0", 220)
        screens, log, _ = self.run_page(FAIL_LIST="1")
        self.assertEqual(screens, "screens=missing", log)

    def test_previous_release_without_screens(self):
        self.release("v1.0.0")
        self.release("v2.0.0", 220)
        screens, log, attached = self.run_page()
        self.assertEqual((screens, attached), ("screens=none", False), log)
        self.assertNotIn("::error", log)


if __name__ == "__main__":
    sys.exit(unittest.main())

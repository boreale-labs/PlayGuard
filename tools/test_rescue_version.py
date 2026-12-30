#!/usr/bin/env python3
"""Tests of tools/rescue_version.py, and the check it exists for: the recovery
sysmodule's version.json matches the module as it is."""
import os
import unittest

import rescue_version as rv

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


class Version(unittest.TestCase):
    def test_the_module_has_its_number(self):
        self.assertEqual(rv.fingerprint(ROOT), rv.stored(ROOT)["sources"],
                         "the recovery sysmodule changed: run tools/rescue_version.py --bump")

    def test_above_the_numbers_it_took_over_from(self):
        # PlayGuard's went up to 1.5.0: a lower one would read as a step back.
        self.assertGreaterEqual(int(rv.stored(ROOT)["version"].split(".")[0]), 2)

    def test_what_counts(self):
        files = rv.sources(ROOT)
        for path in ("sysmodule/rescue/source/main.c", "library/boreale-link/modules/playguard/core/rescue.h",
                     "source/core/atomic_file.h", "sysmodule/common.mk"):
            self.assertIn(path, files)

    def test_comments_and_spacing_do_not(self):
        self.assertEqual(rv.code_of('int a;  // one\n\n/* two\n */ int   b;\n'), "int a;\nint b;")
        self.assertEqual(rv.code_of('s = "http://x /* y */";'), 's = "http://x /* y */";')
        self.assertNotEqual(rv.code_of("int a = 1;"), rv.code_of("int a = 2;"))

    def test_bumped(self):
        self.assertEqual([rv.bumped("2.0.9", p) for p in ("patch", "minor", "major")], ["2.0.10", "2.1.0", "3.0.0"])


if __name__ == "__main__":
    unittest.main()

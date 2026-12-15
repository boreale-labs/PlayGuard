#!/usr/bin/env python3
"""Tests of tools/minify_catalogs.py: smaller, same document, same key order."""
import json
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(__file__))
import minify_catalogs as m  # noqa: E402

SOURCE = '{\n  "playguard": {\n    "b": "é — {} \\"quoted\\"",\n    "a": ["x", 1, null]\n  }\n}\n'


class Minify(unittest.TestCase):
    def test_same_document_in_fewer_bytes(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, "i18n", "fr"))
            path = os.path.join(d, "i18n", "fr", "playguard.json")
            with open(path, "w", encoding="utf-8") as f:
                f.write(SOURCE)
            before, after = m.minify(path)
            self.assertLess(after, before)
            with open(path, "rb") as f:
                raw = f.read()
            self.assertEqual(len(raw), after)
            self.assertNotIn(b"\n", raw)
            self.assertIn("é".encode(), raw)  # UTF-8, not é
            self.assertEqual(json.loads(raw), json.loads(SOURCE))
            self.assertEqual(list(json.loads(raw)["playguard"]), ["b", "a"])  # key order kept

    def test_main_walks_i18n_only(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, "i18n", "en-US"))
            os.makedirs(os.path.join(d, "other"))
            for p in ("i18n/en-US/x.json", "other/y.json"):
                with open(os.path.join(d, p), "w") as f:
                    f.write('{ "k": 1 }\n')
            self.assertEqual(m.main(["minify_catalogs.py", d]), 0)
            with open(os.path.join(d, "i18n", "en-US", "x.json")) as f:
                self.assertEqual(f.read(), '{"k":1}')
            with open(os.path.join(d, "other", "y.json")) as f:
                self.assertEqual(f.read(), '{ "k": 1 }\n')


if __name__ == "__main__":
    unittest.main()

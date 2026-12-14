#!/usr/bin/env python3
"""Tests of the tag choice in tools/pins_repin.py (no network)."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(__file__))
import pins_repin as r  # noqa: E402

TAGS = [("v1.10.0", "c"), ("v1.2.0", "a"), ("v1.3.0", "b"), ("nightly", "z"), ("v1.3.0-rc1", "y")]


class Repin(unittest.TestCase):
    def test_order_is_numeric_and_keeps_only_releases(self):
        self.assertEqual([n for n, _ in r.release_tags(TAGS)], ["v1.2.0", "v1.3.0", "v1.10.0"])

    def test_lowest_tag_containing_the_pin(self):
        ancestors = {("p", "b"), ("p", "c")}
        self.assertEqual(r.lowest_tag_containing("p", TAGS, lambda p, s: (p, s) in ancestors), ("v1.3.0", "b"))

    def test_pin_on_a_tag(self):
        self.assertEqual(r.lowest_tag_containing("a", TAGS, lambda p, s: False), ("v1.2.0", "a"))

    def test_no_tag_yet(self):
        self.assertIsNone(r.lowest_tag_containing("p", TAGS, lambda p, s: False))

    def test_comment_lists_every_waiting_library_with_its_release_pr(self):
        lines = [r.waiting_line("library/aurore", "boreale-labs/Aurore", "3bfef6597e57aaa", "https://x/Aurore/pull/200"),
                 r.waiting_line("library/boreale-kit", "boreale-labs/boreale-kit", "dd301958b1daaaa", None)]
        body = r.waiting_body(lines)
        self.assertIn("`library/aurore` points at `3bfef6597e57`", body)
        self.assertIn("https://x/Aurore/pull/200", body)
        self.assertIn("`library/boreale-kit`", body)
        self.assertIn("no open release pull request", body)


if __name__ == "__main__":
    unittest.main()

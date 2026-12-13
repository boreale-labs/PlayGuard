#!/usr/bin/env python3
"""Tests of the tag choice in tools/aurore_repin.py (no network)."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(__file__))
import aurore_repin as r  # noqa: E402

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


if __name__ == "__main__":
    unittest.main()

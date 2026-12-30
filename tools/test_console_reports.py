#!/usr/bin/env python3
"""Tests of the website's console reports (no network): the form and tools/console_reports.py, then what
site/assets/reports.js counts (run by node)."""
import json
import os
import subprocess
import sys
import unittest
from pathlib import Path

sys.path.insert(0, os.path.dirname(__file__))
import console_reports as c  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
FORM = (ROOT / ".github/DISCUSSION_TEMPLATE/console-reports.yml").read_text(encoding="utf-8")


def body(console="Switch", firmware="23.0.1", cfw="1.12.1", version="1.4.0", result="It works"):
    return "\n\n".join(f"### {label}\n\n{value}" for label, value in zip(c.FIELDS.values(), (console, firmware, cfw, version, result)))


def thread(author="ada", at="2027-01-01T10:00:00Z", category=c.CATEGORY, closed=False, **said):
    return {"author": {"login": author}, "createdAt": at, "url": "https://github.com/boreale-labs/PlayGuard/discussions/1",
            "closed": closed, "category": {"slug": category}, "body": body(**said)}


class Reports(unittest.TestCase):
    def test_the_form_has_the_labels_and_answers_read(self):
        for label in c.FIELDS.values():
            self.assertIn(f"label: {label}\n", FORM)
        for answer in list(c.CONSOLES) + list(c.RESULTS):
            self.assertIn(f'- "{answer}"', FORM)

    def test_a_report(self):
        self.assertEqual(c.report(body(firmware="22.1", cfw="_No response_", version="v1.4.0")),
                         {"console": "switch", "firmware": "22.1.0", "cfw": "", "version": "1.4.0", "result": "works"})

    def test_what_cannot_be_read_is_left_aside(self):
        for said in ({"version": "latest"}, {"firmware": "the last one"}, {"result": "Only data for the roadmap"}, {"console": "3DS"}):
            self.assertIsNone(c.report(body(**said)), said)

    def test_one_per_account_console_firmware_and_version(self):
        found = c.gather([thread(), thread(at="2027-01-02T10:00:00Z", result="It does not work"), thread(author="bob"),
                          thread(author="eve", closed=True), thread(author="eve", category="general")])
        self.assertEqual([(one["author"], one["result"]) for one in found], [("ada", "fails"), ("bob", "works")])

    def test_no_category(self):
        answer = {"data": {"repository": {"discussionCategory": None, "discussions": {}}}}
        self.assertEqual(c.kept(c.fetch(lambda payload: answer)), {"schema": 1, "open": False, "reports": []})

    def test_the_page_counts_by_console_and_firmware(self):
        kept = c.kept([thread(), thread(author="bob", firmware="22.1.0"), thread(author="cyd", console="Switch 2 (experimental build)")])
        kept["reports"][0]["unknown"] = kept["unknown"] = "passed over"
        files = [kept, {**kept, "schema": 2}, None, {"schema": 1, "open": False, "reports": []}]
        script = (f"require({json.dumps(str(ROOT / 'site/assets/reports.js'))});"
                  f"process.stdout.write(JSON.stringify({json.dumps(files)}.map(globalThis.consoleReports.count)))")
        read, newer, absent, shut = json.loads(subprocess.run(["node", "-e", script], check=True, capture_output=True, text=True).stdout)
        self.assertEqual([(g["console"], g["firmware"]) for g in read["groups"]],
                         [("switch", "23.0.1"), ("switch", "22.1.0"), ("switch2", "23.0.1")])
        self.assertEqual(read["total"], 3)
        self.assertEqual((newer, absent, shut), (None, None, None))


if __name__ == "__main__":
    unittest.main()

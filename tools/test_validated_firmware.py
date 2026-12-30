#!/usr/bin/env python3
"""Tests of tools/validated_firmware.py (no network): the file, what is compared, and what is proposed."""
import base64
import json
import os
import sys
import unittest
import urllib.error

sys.path.insert(0, os.path.dirname(__file__))
import validated_firmware as v  # noqa: E402


def report(author, result="works", tried="changed", version="1.5.0", firmware="24.0.0", at="2027-01-01T10:00:00Z"):
    one = {"author": author, "at": at, "url": "https://github.com/boreale-labs/PlayGuard/discussions/1",
           "console": "switch", "firmware": firmware, "cfw": "", "version": version, "result": result}
    return {**one, "tried": tried} if tried else one


def reports(*found, **more):
    return {"schema": 1, "open": True, "reports": list(found), **more}


FIVE = [report(name) for name in "abcde"]


def document(*listed, **more):
    return {"schema": 1, "validated": list(listed), **more}


ENTRY = {"console": "switch", "firmware": "24.0.0", "min_app": "1.5.0"}


class Fake:
    """GitHub, as far as propose() goes."""

    def __init__(self, main=None):
        self.files = {"base": json.dumps(main or document())}
        self.prs, self.calls, self.commits, self.refs, self.tree = [], [], {}, {}, ""

    def __call__(self, method, path, payload=None):
        self.calls.append((method, path, payload))
        if path == "git/ref/heads/main":
            return {"object": {"sha": "base"}}
        if path.startswith("contents/"):
            ref = path.split("ref=")[1].replace("%2F", "/")
            if ref not in self.files:
                raise urllib.error.HTTPError(path, 404, "", None, None)
            return {"content": base64.b64encode(self.files[ref].encode()).decode()}
        if path.startswith("pulls?"):
            head = path.split("head=boreale-labs:")[1].split("&")[0] if "head=" in path else None
            return [p for p in self.prs if (head is None and p["state"] == "open") or p["head"]["ref"] == head]
        if path.startswith("git/commits/"):
            return {"tree": {"sha": "tree"}}
        if path == "git/trees":
            self.tree = payload["tree"][0]["content"]
            return {"sha": "t"}
        if path == "git/commits":
            sha = f"c{len(self.commits)}"
            self.commits[sha] = self.tree
            return {"sha": sha}
        if path.startswith("git/refs"):
            branch = payload.get("ref", path).split("refs/heads/")[-1]
            self.files[branch] = self.commits[payload["sha"]]
            return {}
        if path == "pulls":
            self.prs.append({"number": len(self.prs) + 1, "state": "open", "head": {"ref": payload["head"]}, **{
                key: payload[key] for key in ("title", "body", "draft")}})
            return self.prs[-1]
        if method == "PATCH":
            self.prs[int(path.split("/")[1]) - 1]["body"] = payload["body"]
        return {}

    def listed(self, branch):
        return json.loads(self.files[branch])["validated"]


ADD = "validated-firmware/add-switch-24.0.0"


class File(unittest.TestCase):
    def test_the_repository_s_file_is_well_formed(self):
        self.assertEqual(v.problems(json.loads((v.ROOT / v.FILE).read_text(encoding="utf-8"))), [])

    def test_what_is_refused(self):
        for bad in ({"schema": 2, "validated": []}, {"validated": []}, document(ENTRY, ENTRY),
                    document({**ENTRY, "firmware": "24.0"}), document({**ENTRY, "firmware": ">=24.0.0"}),
                    document({**ENTRY, "console": "3ds"}), document({"console": "switch", "firmware": "24.0.0"})):
            self.assertTrue(v.problems(bad), bad)
        self.assertEqual(v.problems(document({**ENTRY, "added": "later"}, note="kept")), [])

    def test_only_entries_count_as_a_change(self):
        empty = json.dumps(document())
        self.assertEqual(v.entries(None), v.entries(empty))
        self.assertEqual(v.entries(empty), v.entries(json.dumps(document(note="x"))))
        for other in (json.dumps(document(ENTRY)), "{", json.dumps({"schema": 2, "validated": []})):
            self.assertNotEqual(v.entries(empty), v.entries(other), other)


class Propose(unittest.TestCase):
    def test_five_writes_open_a_draft(self):
        api = Fake()
        v.propose(api, reports(*FIVE[:4], report("e", version="1.6.0"), report("f", result="partly")), "23.6.0")
        self.assertEqual(api.listed(ADD), [ENTRY])
        self.assertTrue(api.prs[0]["draft"])
        self.assertIn("### Works with problems (1)", api.prs[0]["body"])
        self.assertNotIn("@", api.prs[0]["body"])
        self.assertIn(("POST", "issues/1/assignees", {"assignees": ["JigSawFr"]}), api.calls)
        # Run again: nothing moves.
        self.assertEqual(v.propose(api, reports(*FIVE[:4], report("e", version="1.6.0"), report("f", result="partly")), "23.6.0"), [])

    def test_below_the_threshold_nothing(self):
        for found in (FIVE[:4], FIVE[:4] + [report("e", tried=None)], FIVE[:4] + [report("e", version="latest")],
                      FIVE + [report("f", result="fails", tried=None)],
                      [report(name, firmware="23.6.0") for name in "abcde"]):
            api = Fake()
            v.propose(api, reports(*found), "23.6.0")
            self.assertEqual(api.prs, [], found)

    def test_nothing_of_reports_absent_or_newer(self):
        for said in ({}, reports(*FIVE, schema=2), reports(*FIVE, open=False)):
            api = Fake()
            self.assertEqual(v.propose(api, said, "23.6.0"), [])
            self.assertEqual(api.calls, [])

    def test_a_newer_file_is_never_written(self):
        api = Fake({"schema": 2, "validated": []})
        v.propose(api, reports(*FIVE), "23.6.0")
        self.assertEqual([c for c in api.calls if c[0] != "GET"], [])

    def test_unknown_keys_are_kept(self):
        other = {"console": "switch2", "firmware": "25.0.0", "min_app": "1.5.0", "added": "later"}
        api = Fake(document(other, note="kept"))
        v.propose(api, reports(*FIVE), "23.6.0")
        self.assertEqual(json.loads(api.files[ADD])["note"], "kept")
        self.assertEqual(api.listed(ADD), [ENTRY, other])

    def test_a_refusal_is_final(self):
        api = Fake()
        v.propose(api, reports(*FIVE), "23.6.0")
        api.prs[0]["state"] = "closed"
        self.assertEqual(v.propose(api, reports(*FIVE, report("f")), "23.6.0"), [])
        self.assertEqual(len(api.prs), 1)

    def test_a_failure_warns_an_open_request(self):
        api = Fake()
        v.propose(api, reports(*FIVE), "23.6.0")
        v.propose(api, reports(*FIVE, report("f", result="fails")), "23.6.0")
        self.assertIn("do not merge", api.prs[0]["body"])
        self.assertEqual(sum(path.endswith("/comments") for _, path, _ in api.calls), 1)

    def test_an_open_request_follows_main(self):
        api = Fake()
        v.propose(api, reports(*FIVE), "23.6.0")
        other = {"console": "switch", "firmware": "25.0.0", "min_app": "1.5.0"}
        api.files["base"] = json.dumps(document(other))
        v.propose(api, reports(*FIVE), "23.6.0")
        self.assertEqual(api.listed(ADD), [ENTRY, other])
        self.assertEqual(len(api.prs), 1)

    def test_a_failure_asks_for_the_removal(self):
        api = Fake(document(ENTRY))
        said = reports(report("f", result="fails", at="2027-02-01T10:00:00Z"))
        v.propose(api, said, "23.6.0")
        branch = api.prs[0]["head"]["ref"]
        self.assertEqual(api.listed(branch), [])
        api.prs[0]["state"] = "closed"   # kept: the same failure does not ask again
        v.propose(api, said, "23.6.0")
        self.assertEqual(len(api.prs), 1)
        said["reports"].append(report("g", result="fails", at="2027-03-01T10:00:00Z"))
        v.propose(api, said, "23.6.0")
        self.assertEqual(len(api.prs), 2)


if __name__ == "__main__":
    unittest.main()

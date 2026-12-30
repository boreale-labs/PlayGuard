#!/usr/bin/env python3
"""The validated firmwares: validated-firmware.json on main (docs/contributing/formats.md, "Validated
firmware").

  {"schema": 1, "validated": [{"console": "switch", "firmware": "24.0.0", "min_app": "1.5.0"}]}

One exact firmware an entry, never a range. An entry is never written by hand nor merged on its own: the
console reports only PROPOSE one, as a draft pull request that the maintainer approves (label APPROVAL,
checked by .github/workflows/release-gate.yml) and merges. A failure reported later proposes its removal
the same way.

Usage:
  tools/validated_firmware.py check                    the file of this tree is well formed
  tools/validated_firmware.py changed                  `changed=true|false`: the entries against HEAD^1's
  tools/validated_firmware.py propose <reports.json>   open or refresh the pull requests (GH_TOKEN)
"""
import base64
import json
import os
import re
import subprocess
import sys
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from console_reports import firmware_of  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
REPOSITORY = "boreale-labs/PlayGuard"
FILE = "validated-firmware.json"
SCHEMA = 1
CONSOLES = {"switch": "Switch", "switch2": "Switch 2"}
# Accounts that changed a setting and said "it works", with no failure, before a firmware is proposed.
THRESHOLD = 5
APPROVAL = "firmware-approved"
MAINTAINER = "JigSawFr"
TESTED_HEADER = ROOT / "library/boreale-link/modules/playguard/core/fw_policy.h"
FIRMWARE = re.compile(r"(0|[1-9]\d?)\.(0|[1-9]\d?)\.(0|[1-9]\d?)")
WARNING = "> [!WARNING]"


def number(version: str) -> tuple:
    return tuple(int(n) for n in version.split("."))


def problems(document: object) -> list:
    """What is wrong with the repository's file; empty when it is well formed."""
    if not isinstance(document, dict) or document.get("schema") != SCHEMA or not isinstance(document.get("validated"), list):
        return [f'not {{"schema": {SCHEMA}, "validated": [...]}}']
    found, seen = [], set()
    for entry in document["validated"]:
        ok = (isinstance(entry, dict) and entry.get("console") in CONSOLES
              and all(isinstance(entry.get(key), str) and FIRMWARE.fullmatch(entry[key]) for key in ("firmware", "min_app")))
        if not ok:
            found.append(f"a malformed entry: {entry!r}")
        elif (entry["console"], entry["firmware"]) in seen:
            found.append(f"twice: {entry['console']} {entry['firmware']}")
        else:
            seen.add((entry["console"], entry["firmware"]))
    return found


def entries(text: str | None) -> object:
    """What a version of the file validates, to compare two of them. No file validates nothing; a text that
    is not the file compares as itself, so that it never passes for unchanged."""
    if text is None:
        return []
    try:
        document = json.loads(text)
        if document["schema"] != SCHEMA:
            return text
        return sorted(json.dumps(entry, sort_keys=True) for entry in document["validated"])
    except (ValueError, KeyError, TypeError):
        return text


def evidence(reports: list, console: str, firmware: str) -> dict:
    """The reports of a firmware on a console model: {writes, partly, fails}. A write counts towards the
    threshold only with a version of PlayGuard that can be read: `min_app` comes from it."""
    found = {"writes": [], "partly": [], "fails": []}
    for one in reports:
        if not isinstance(one, dict) or one.get("console") != console or one.get("firmware") != firmware:
            continue
        if one.get("result") == "fails":
            found["fails"].append(one)
        elif one.get("result") == "partly":
            found["partly"].append(one)
        elif one.get("result") == "works" and one.get("tried") == "changed" and firmware_of(str(one.get("version") or "")):
            found["writes"].append(one)
    return found


def min_app(writes: list) -> str:
    """The oldest version of PlayGuard among the counted reports."""
    return min((firmware_of(one["version"]) for one in writes), key=number)


def line(one: dict) -> str:
    """One report, as a list line: nothing of it is free text, and nothing mentions an account."""
    author = str(one.get("author") or "")
    url = str(one.get("url") or "")
    author = author if re.fullmatch(r"[A-Za-z0-9-]{1,39}(\[bot\])?", author) else "?"
    link = f"[report]({url})" if re.fullmatch(r"https://github\.com/[A-Za-z0-9._/#-]+", url) else "no link"
    return f"- `{author}`, {str(one.get('at') or '')[:10]}, PlayGuard {firmware_of(str(one.get('version') or '')) or '?'}: {link}"


def body(kind: str, console: str, firmware: str, said: dict) -> str:
    name = f"{CONSOLES[console]} firmware {firmware}"
    if kind == "add":
        glance = (f"Lists {name} in `{FILE}`, from the console reports. Once merged, PlayGuard versions that read the list "
                  "treat it as tested: parental control settings can be changed there.")
    else:
        glance = f"Takes {name} off `{FILE}`: a failure has been reported. Once merged, it is read-only again by default."
    parts = ["## 🎯 At a glance", "", glance, ""]
    if kind == "add" and said["fails"]:
        parts += [WARNING, "> A failure has been reported since this was opened: do not merge it.", ""]
    elif kind == "add" and len(said["writes"]) < THRESHOLD:
        parts += [WARNING, f"> Fewer than {THRESHOLD} accounts now report a changed setting that worked.", ""]
    for title, key in (("Changed a setting, it works", "writes"), ("Works with problems", "partly"), ("Does not work", "fails")):
        parts += [f"### {title} ({len(said[key])})", ""] + ([line(one) for one in said[key]] or ["None"]) + [""]
    parts += ["## ✅ To approve", "",
              "These reports are answers anyone can give: read them first. Then mark the pull request ready, add the "
              f"`{APPROVAL}` label (again after any new commit) and merge. Close it to refuse.", "",
              "Screens: none", "", "Merge: squash"]
    return "\n".join(parts) + "\n"


class GitHub:
    """The few calls needed, as the release app."""

    def __init__(self, token: str, open_=urllib.request.urlopen):
        self.token, self.open = token, open_

    def __call__(self, method: str, path: str, payload: object = None) -> object:
        request = urllib.request.Request(f"https://api.github.com/repos/{REPOSITORY}/{path}",
                                         None if payload is None else json.dumps(payload).encode(),
                                         {"Authorization": f"Bearer {self.token}", "User-Agent": "validated-firmware",
                                          "Accept": "application/vnd.github+json"}, method=method)
        with self.open(request, timeout=30) as answer:
            text = answer.read()
        return json.loads(text) if text else None


def read_at(api, ref: str) -> str | None:
    try:
        found = api("GET", f"contents/{FILE}?ref={urllib.parse.quote(ref)}")
    except urllib.error.HTTPError as error:
        if error.code == 404:
            return None
        raise
    return base64.b64decode(found["content"]).decode("utf-8")


def pulls(api, query: str) -> list:
    found, page = [], 1
    while True:
        some = api("GET", f"pulls?{query}&per_page=100&page={page}")
        found += some
        if len(some) < 100:
            return found
        page += 1


def commit(api, branch: str, base: str, text: str, message: str, exists: bool) -> None:
    """The branch at one commit on `base` that writes the file, in one move: a branch of a pull request is
    never left without its change. The app's commits are signed by GitHub."""
    tree = api("POST", "git/trees", {"base_tree": api("GET", f"git/commits/{base}")["tree"]["sha"],
                                     "tree": [{"path": FILE, "mode": "100644", "type": "blob", "content": text}]})
    made = api("POST", "git/commits", {"message": message, "tree": tree["sha"], "parents": [base]})
    if not exists:
        try:
            api("POST", "git/refs", {"ref": f"refs/heads/{branch}", "sha": made["sha"]})
            return
        except urllib.error.HTTPError as error:
            if error.code != 422:   # left by a run that stopped before its pull request
                raise
    api("PATCH", f"git/refs/heads/{branch}", {"sha": made["sha"], "force": True})


def written(document: dict, console: str, firmware: str, app: str | None) -> str:
    """The file with this entry set (`app`) or taken off (None); unknown keys are kept."""
    listed = list(document["validated"])
    old = next((e for e in listed if e.get("console") == console and e.get("firmware") == firmware), None)
    listed = [e for e in listed if e is not old]
    if app is not None:
        listed.append({**(old or {}), "console": console, "firmware": firmware, "min_app": app})
    listed.sort(key=lambda e: (str(e.get("console")), number(e["firmware"])))
    return json.dumps({**document, "validated": listed}, ensure_ascii=False, indent=2) + "\n"


def propose(api, reports: dict, tested: str) -> list:
    """Opens or refreshes the pull requests; returns what it did, a line each."""
    if not reports.get("open") or reports.get("schema") != 1:
        return []
    base = api("GET", "git/ref/heads/main")["object"]["sha"]
    text = read_at(api, base)
    document = json.loads(text) if text is not None else {"schema": SCHEMA, "validated": []}
    if document.get("schema") != SCHEMA:
        return [f"{FILE} has a newer schema: left as it is"]
    if found := problems(document):
        raise ValueError(f"{FILE}: {found[0]}")
    listed = {(e["console"], e["firmware"]) for e in document["validated"]}
    said_of = sorted({(str(r.get("console")), str(r.get("firmware"))) for r in reports.get("reports") or []
                      if isinstance(r, dict) and r.get("console") in CONSOLES and FIRMWARE.fullmatch(str(r.get("firmware")))})
    opened = pulls(api, "state=open")
    done = []
    for console, firmware in said_of:
        said = evidence(reports["reports"], console, firmware)
        if (console, firmware) in listed:
            if not said["fails"]:
                continue
            kind, app = "remove", None
            # One request for a failure: a new one asks again after a refusal, not after the same one.
            prefix = f"validated-firmware/remove-{console}-{firmware}-"
            branch = prefix + re.sub(r"\D", "", max(str(r.get("at") or "") for r in said["fails"]))
            current = next((p for p in opened if p["head"]["ref"].startswith(prefix)), None)
            branch = current["head"]["ref"] if current else branch
        else:
            if number(firmware) <= number(tested):
                continue
            kind, branch = "add", f"validated-firmware/add-{console}-{firmware}"
            app = min_app(said["writes"]) if said["writes"] else None
            current = next((p for p in opened if p["head"]["ref"] == branch), None)
        ready = kind == "remove" or (len(said["writes"]) >= THRESHOLD and not said["fails"])
        if not current:
            owner = REPOSITORY.split("/")[0]
            if not ready or pulls(api, f"state=all&head={owner}:{branch}"):
                continue
        verb = "list" if kind == "add" else "unlist"
        title = f"chore(firmware): {verb} {CONSOLES[console]} {firmware} as validated"
        description = body(kind, console, firmware, said)
        wanted = written(document, console, firmware, app) if kind == "remove" or app else None
        if wanted and (not current or read_at(api, branch) != wanted):
            commit(api, branch, base, wanted, title, exists=bool(current))
            done.append(f"{branch}: committed")
        if not current:
            made = api("POST", "pulls", {"title": title, "head": branch, "base": "main", "body": description, "draft": True})
            api("POST", f"issues/{made['number']}/assignees", {"assignees": [MAINTAINER]})
            api("POST", f"issues/{made['number']}/labels", {"labels": ["firmware"]})
            done.append(f"{branch}: opened #{made['number']}")
        elif (before := (current.get("body") or "").replace("\r\n", "\n")) != description:
            api("PATCH", f"pulls/{current['number']}", {"body": description})
            # A new warning is worth a notification; an edited body sends none.
            if WARNING in description and WARNING not in before:
                api("POST", f"issues/{current['number']}/comments",
                    {"body": "The reports have changed: read the warning at the top before merging."})
            done.append(f"#{current['number']}: refreshed")
    return done


def main() -> None:
    command, rest = (sys.argv[1], sys.argv[2:]) if len(sys.argv) > 1 else ("", [])
    path = ROOT / FILE
    if command == "check" and not rest:
        if found := problems(json.loads(path.read_text(encoding="utf-8"))):
            sys.exit("\n".join(f"{FILE}: {one}" for one in found))
        print(f"{FILE}: well formed")
    elif command == "changed" and not rest:
        before = subprocess.run(["git", "-C", str(ROOT), "show", f"HEAD^1:{FILE}"], capture_output=True, text=True)
        if before.returncode != 0:   # no file before, unless there is no commit before either
            subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--verify", "-q", "HEAD^1"], check=True, capture_output=True)
        now = path.read_text(encoding="utf-8") if path.exists() else None
        changed = entries(before.stdout if before.returncode == 0 else None) != entries(now)
        print(f"changed={'true' if changed else 'false'}")
    elif command == "propose" and len(rest) == 1:
        tested = re.search(r"#define PCTL_FW_TESTED_MAX\s+MAKEHOSVERSION\((\d+),\s*(\d+),\s*(\d+)\)",
                           TESTED_HEADER.read_text(encoding="utf-8"))
        if not tested:
            sys.exit(f"PCTL_FW_TESTED_MAX not found in {TESTED_HEADER}")
        reports = json.loads(Path(rest[0]).read_text(encoding="utf-8"))
        for done in propose(GitHub(os.environ["GH_TOKEN"]), reports, ".".join(tested.groups())) or ["nothing to propose"]:
            print(done)
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Visitors' console reports, shown on the website's compatibility page (site/README.md, "Console reports").

A report is a discussion of the category CATEGORY made with the form
.github/DISCUSSION_TEMPLATE/console-reports.yml: GitHub writes each field as a "### label" heading with
the answer under it. Only the fields below are copied, never the free text. A report that cannot be read is
left aside. The "works for me" answers given on PlayGuard's Bivouac sheet are added to them, out of
Bivouac's works.json (WORKS_URL), and one account counts once for a console and a firmware: its latest
answer, from either place. `tried: "changed"` says that something was written to the console: a parental
control setting here, any change on Bivouac, whose question is the same for every homebrew. An answer that
does not say has no `tried`, and never counts as a write.
.github/workflows/console-reports.yml writes them in one file on the branch `console-reports`, which a
visitor's browser reads (site/assets/reports.js): the site is not published again for an answer.

Usage: tools/console_reports.py <out.json>     (GITHUB_TOKEN must read this repository's discussions)
"""
import json
import os
import re
import sys
import urllib.error
import urllib.request
from pathlib import Path

REPOSITORY = "boreale-labs/PlayGuard"
CATEGORY = "console-reports"
SCHEMA = 1
# Bivouac's answers (its tools/works.py), the sheet read there and the schema of the file understood here.
WORKS_URL = "https://raw.githubusercontent.com/boreale-labs/Bivouac/works/works.json"
WORKS_SHEET, WORKS_SCHEMA = "playguard", 1
QUERY = """query($owner:String!,$name:String!,$category:String!,$after:String){repository(owner:$owner,name:$name){
  discussionCategory(slug:$category){id}
  discussions(first:100,after:$after,orderBy:{field:CREATED_AT,direction:ASC}){pageInfo{hasNextPage endCursor}
    nodes{closed createdAt url body author{login} category{slug}}}}}"""
# The form's labels and answers: tools/test_console_reports.py holds the form to them.
FIELDS = {"console": "Console", "firmware": "System version", "cfw": "Atmosphère or kaiHEN version",
          "version": "PlayGuard version", "result": "Result"}
CONSOLES = {"Switch": "switch", "Switch 2 (experimental build)": "switch2"}
RESULTS = {"It works": "works", "It works, with problems": "partly", "It does not work": "fails"}
# Asked since 2026-12-30: an older answer has no such heading, and says nothing of it.
CHANGED_FIELD = "Did you change a parental control setting?"
CHANGED, UNCHANGED = "Yes, I changed one", "No, I changed none"
NUMBERS = re.compile(r"\d{1,2}\.\d{1,2}(?:\.\d{1,2})?")
# A version has a digit and no space, and nothing that reads as an address: a word such as "latest" says
# nothing of which one was tried.
VERSION = re.compile(r"(?=[^\d]{0,12}\d)[0-9A-Za-z][0-9A-Za-z._+-]{0,23}")


def answers(body: str) -> dict:
    """{a field's label: what was answered}; the first of a label counts."""
    found = {}
    for part in re.split(r"(?m)^### ", body.replace("\r\n", "\n"))[1:]:
        label, _, answer = part.partition("\n")
        found.setdefault(label.strip(), answer.strip())
    return found


def version_of(written: str) -> str:
    """'1.4.0' for 'v1.4.0'; '' when it is not a version."""
    written = re.sub(r"^[vV]\.? ?(?=\d)", "", written.strip())
    return written if VERSION.fullmatch(written) and not written.lower().startswith("www.") else ""


def firmware_of(written: str) -> str:
    """'22.1.0' for '22.1'; '' when it is not a firmware."""
    found = NUMBERS.match(written)
    if not found:
        return ""
    numbers = found[0].split(".")
    return ".".join(str(int(n)) for n in numbers + ["0"] * (3 - len(numbers)))


def report(body: str) -> dict | None:
    """What a discussion's first message reports; None without a console, a firmware, a version and a result."""
    given = answers(body)
    said = {key: given.get(label, "") for key, label in FIELDS.items()}
    console, result = CONSOLES.get(said["console"]), RESULTS.get(said["result"])
    firmware, version = firmware_of(said["firmware"]), version_of(said["version"])
    if not console or not result or not firmware or not version:
        return None
    found = {"console": console, "firmware": firmware, "cfw": version_of(said["cfw"]), "version": version, "result": result}
    if given.get(CHANGED_FIELD) == CHANGED:
        found["tried"] = "changed"
    return found


def from_bivouac(works: object) -> list:
    """The answers of PlayGuard's sheet in Bivouac's works.json, as reports here. Nothing of a file absent or of
    another schema; an answer on another console, or without a firmware that can be read, is left aside."""
    if not isinstance(works, dict) or works.get("schema") != WORKS_SCHEMA:
        return []
    found = []
    for one in (works.get("sheets") or {}).get(WORKS_SHEET) or []:
        said = {key: str(one.get(key) or "") for key in ("author", "at", "url", "console", "firmware", "version", "result", "tried")}
        firmware, version = firmware_of(said["firmware"]), version_of(said["version"])
        if not (said["author"] and said["at"] and said["console"] in CONSOLES.values()
                and said["result"] in RESULTS.values() and firmware and version):
            continue
        kept_ = {"author": said["author"], "at": said["at"], "url": said["url"], "console": said["console"],
                 "firmware": firmware, "cfw": "", "version": version, "result": said["result"]}
        if said["tried"] == "changed":
            kept_["tried"] = "changed"
        found.append(kept_)
    return found


def gather(discussions: list, works: object = None) -> list:
    """The reports, newest first. A closed discussion, or one of a deleted account, does not count."""
    given = from_bivouac(works)
    for thread in discussions:
        author = (thread.get("author") or {}).get("login")
        if (thread.get("category") or {}).get("slug") != CATEGORY or thread.get("closed") or not author:
            continue
        if one := report(thread.get("body") or ""):
            given.append({"author": author, "at": thread["createdAt"], "url": thread["url"], **one})
    found = {}
    for one in sorted(given, key=lambda one: one["at"]):
        found[(one["author"].lower(), one["console"], one["firmware"])] = one
    return sorted(found.values(), key=lambda one: one["at"], reverse=True)


def read_works(open_=urllib.request.urlopen) -> object:
    """Bivouac's file; None while it is not written. Any other failure stops the run: the file published
    before stays, rather than one without these answers."""
    request = urllib.request.Request(WORKS_URL, headers={"User-Agent": "console-reports"})
    try:
        with open_(request, timeout=30) as answer:
            return json.load(answer)
    except urllib.error.HTTPError as error:
        if error.code == 404:
            return None
        raise


def ask(payload: dict) -> dict:
    request = urllib.request.Request("https://api.github.com/graphql", json.dumps(payload).encode(),
                                     {"Authorization": f"Bearer {os.environ['GITHUB_TOKEN']}", "User-Agent": "console-reports"})
    with urllib.request.urlopen(request, timeout=30) as answer:
        return json.load(answer)


def fetch(ask=ask) -> list | None:
    """Every discussion; None while there is nowhere to answer: the category is missing."""
    owner, name = REPOSITORY.split("/")
    found, after = [], None
    while True:
        answer = ask({"query": QUERY, "variables": {"owner": owner, "name": name, "category": CATEGORY, "after": after}})
        if answer.get("errors"):
            raise ValueError(answer["errors"][0].get("message"))
        repository = answer["data"]["repository"]
        if not repository["discussionCategory"]:
            return None
        found += repository["discussions"]["nodes"]
        if not repository["discussions"]["pageInfo"]["hasNextPage"]:
            return found
        after = repository["discussions"]["pageInfo"]["endCursor"]


def kept(discussions: list | None, works: object = None) -> dict:
    """The file the browser reads."""
    return {"schema": SCHEMA, "open": discussions is not None, "reports": gather(discussions or [], works)}


def main() -> None:
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    found = kept(fetch(), read_works())
    Path(sys.argv[1]).write_text(json.dumps(found, ensure_ascii=False, separators=(",", ":"), sort_keys=True) + "\n", encoding="utf-8")
    print(f"console reports: {len(found['reports'])}" if found["open"] else "console reports: no category yet")


if __name__ == "__main__":
    main()

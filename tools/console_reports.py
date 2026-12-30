#!/usr/bin/env python3
"""Visitors' console reports, shown on the website's compatibility page (site/README.md, "Console reports").

A report is a discussion of the category CATEGORY made with the form
.github/DISCUSSION_TEMPLATE/console-reports.yml: GitHub writes each field as a "### label" heading with
the answer under it. Only the fields below are copied, never the free text. A report that cannot be read is
left aside, and one account counts once for a console, a firmware and a PlayGuard version: its latest.
.github/workflows/console-reports.yml writes them in one file on the branch `console-reports`, which a
visitor's browser reads (site/assets/reports.js): the site is not published again for an answer.

Usage: tools/console_reports.py <out.json>     (GITHUB_TOKEN must read this repository's discussions)
"""
import json
import os
import re
import sys
import urllib.request
from pathlib import Path

REPOSITORY = "boreale-labs/PlayGuard"
CATEGORY = "console-reports"
SCHEMA = 1
QUERY = """query($owner:String!,$name:String!,$category:String!,$after:String){repository(owner:$owner,name:$name){
  discussionCategory(slug:$category){id}
  discussions(first:100,after:$after,orderBy:{field:CREATED_AT,direction:ASC}){pageInfo{hasNextPage endCursor}
    nodes{closed createdAt url body author{login} category{slug}}}}}"""
# The form's labels and answers: tools/test_console_reports.py holds the form to them.
FIELDS = {"console": "Console", "firmware": "System version", "cfw": "Atmosphère or kaiHEN version",
          "version": "PlayGuard version", "result": "Result"}
CONSOLES = {"Switch": "switch", "Switch 2 (experimental build)": "switch2"}
RESULTS = {"It works": "works", "It works, with problems": "partly", "It does not work": "fails"}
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


def report(body: str) -> dict | None:
    """What a discussion's first message reports; None without a console, a firmware, a version and a result."""
    said = {key: answers(body).get(label, "") for key, label in FIELDS.items()}
    console, result = CONSOLES.get(said["console"]), RESULTS.get(said["result"])
    firmware, version = NUMBERS.match(said["firmware"]), version_of(said["version"])
    if not console or not result or not firmware or not version:
        return None
    numbers = firmware[0].split(".")
    return {"console": console, "firmware": ".".join(str(int(n)) for n in numbers + ["0"] * (3 - len(numbers))),
            "cfw": version_of(said["cfw"]), "version": version, "result": result}


def gather(discussions: list) -> list:
    """The reports, newest first. A closed discussion, or one of a deleted account, does not count."""
    found = {}
    for thread in sorted(discussions, key=lambda one: one.get("createdAt") or ""):
        author = (thread.get("author") or {}).get("login")
        if (thread.get("category") or {}).get("slug") != CATEGORY or thread.get("closed") or not author:
            continue
        if one := report(thread.get("body") or ""):
            key = (author.lower(), one["console"], one["firmware"], one["version"].lower())
            found[key] = {"author": author, "at": thread["createdAt"], "url": thread["url"], **one}
    return sorted(found.values(), key=lambda one: one["at"], reverse=True)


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


def kept(discussions: list | None) -> dict:
    """The file the browser reads."""
    return {"schema": SCHEMA, "open": discussions is not None, "reports": gather(discussions or [])}


def main() -> None:
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    found = kept(fetch())
    Path(sys.argv[1]).write_text(json.dumps(found, ensure_ascii=False, separators=(",", ":"), sort_keys=True) + "\n", encoding="utf-8")
    print(f"console reports: {len(found['reports'])}" if found["open"] else "console reports: no category yet")


if __name__ == "__main__":
    main()

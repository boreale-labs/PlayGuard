#!/usr/bin/env python3
"""Points a release pull request's libraries at their releases.

A release pull request (release-please's branch) must follow releases of its
libraries (every submodule .gitmodules lists: Aurore, boreale-kit,
boreale-link, boreale-site): the `release-pins` job fails (once the pull
request is labelled `release-ready`) until each of library/* is a vX.Y.Z tag.
main may follow a commit of a library, so the release pull request starts on
one. This script, run by .github/workflows/pins-repin.yml, looks at each open
release pull request and, for each library:

- pin already a vX.Y.Z tag of the library: nothing to do;
- a tag of the library contains the pinned commit: one commit pushed to the
  pull request's branch points every such library at its lowest such tag (a
  commit made through the API, so the release app signs it);
- no tag yet: the library is listed, with its open release pull request to
  merge first, in one comment on the pull request (updated, never repeated).

It never merges anything: releasing a library stays a decision of the maintainer.

Usage: tools/pins_repin.py [--dry-run]   (GH_TOKEN and GITHUB_REPOSITORY set;
run from the repository's root, where .gitmodules is)
"""
import json
import os
import re
import subprocess
import sys

MARKER = "<!-- pins-repin -->"
TAG = re.compile(r"^v(\d+)\.(\d+)\.(\d+)$")
MAX_TAGS = 15  # newest tags looked at: the pin is always close to the tip


def gh(*args, payload=None):
    cmd = ["gh", "api", *args]
    if payload is not None:
        cmd += ["--input", "-"]
    run = subprocess.run(cmd, input=json.dumps(payload) if payload is not None else None,
                         capture_output=True, text=True, timeout=120)
    if run.returncode != 0:
        raise RuntimeError(f"gh api {' '.join(args)}: {run.stderr.strip()}")
    return json.loads(run.stdout) if run.stdout.strip() else None


def release_tags(tags):
    """[(name, sha)] of the vX.Y.Z entries of a library's tags, lowest version first."""
    found = [(name, sha) for name, sha in tags if TAG.match(name)]
    return sorted(found, key=lambda t: tuple(int(n) for n in TAG.match(t[0]).groups()))


def lowest_tag_containing(pin, tags, contains):
    """The first of tags (lowest version first) whose commit contains pin, or None.
    contains(pin, sha) says whether the commit sha has pin among its ancestors."""
    for name, sha in release_tags(tags):
        if sha == pin or contains(pin, sha):
            return name, sha
    return None


def libraries():
    """[(path, "owner/name")] of the submodules .gitmodules lists."""
    listed = subprocess.run(["git", "config", "-f", ".gitmodules", "--get-regexp", r"^submodule\..*\.path$"],
                            capture_output=True, text=True, timeout=60).stdout
    found = []
    for line in listed.splitlines():
        name, path = line.split(None, 1)
        url = subprocess.run(["git", "config", "-f", ".gitmodules", "--get", name[:-len("path")] + "url"],
                             capture_output=True, text=True, timeout=60).stdout.strip()
        match = re.search(r"github\.com[/:]([^/]+/[^/]+?)(?:\.git)?$", url)
        if match:
            found.append((path, match.group(1)))
    return found


def contains(lib, pin, sha):
    status = gh(f"repos/{lib}/compare/{pin}...{sha}")["status"]
    return status in ("ahead", "identical")


def library_tags(lib):
    tags = gh(f"repos/{lib}/tags?per_page=100")
    return release_tags([(t["name"], t["commit"]["sha"]) for t in tags])[-MAX_TAGS:]


def release_pr(lib):
    for pr in gh(f"repos/{lib}/pulls?state=open&per_page=50"):
        if pr["head"]["ref"].startswith("release-please--"):
            return pr
    return None


def waiting_line(path, lib, pin, pr_url):
    """One line of the comment for a library no release contains yet."""
    hint = (f"release pull request to merge first: {pr_url}" if pr_url
            else "no open release pull request: it needs a `feat`/`fix` commit since its last release")
    return f"- `{path}` points at `{pin[:12]}`, which no `vX.Y.Z` tag of {lib} contains yet; {hint}."


def waiting_body(lines):
    return ("These libraries have no release yet, so the `release-ready` check would fail once the pull request "
            "is labelled `release-ready`:\n\n" + "\n".join(lines) +
            "\n\nOnce a library is released, the next run of `pins-repin` points its submodule at the tag; "
            "the check can pass when none is left.")


def comment(repo, number, body, dry):
    body = f"{MARKER}\n{body}"
    existing = [c for c in gh(f"repos/{repo}/issues/{number}/comments?per_page=100") if MARKER in c["body"]]
    if dry:
        print(f"#{number}: would comment: {body}")
    elif existing:
        if existing[-1]["body"] != body:
            gh("-X", "PATCH", f"repos/{repo}/issues/comments/{existing[-1]['id']}", payload={"body": body})
    else:
        gh("-X", "POST", f"repos/{repo}/issues/{number}/comments", payload={"body": body})


def repin(repo, pr, moves, dry):
    """moves: [(path, lib, tag, sha)] pushed as one commit."""
    branch = pr["head"]["ref"]
    names = ", ".join(f"{lib.rsplit('/', 1)[-1]} at {tag}" for _, lib, tag, _ in moves)
    if dry:
        print(f"#{pr['number']}: would point {names} on {branch}")
        return
    head = gh(f"repos/{repo}/git/ref/heads/{branch}")["object"]["sha"]
    base_tree = gh(f"repos/{repo}/git/commits/{head}")["tree"]["sha"]
    tree = gh("-X", "POST", f"repos/{repo}/git/trees", payload={
        "base_tree": base_tree,
        "tree": [{"path": path, "mode": "160000", "type": "commit", "sha": sha} for path, _, _, sha in moves]})["sha"]
    commit = gh("-X", "POST", f"repos/{repo}/git/commits", payload={
        "message": f"chore(deps): point the libraries at their releases ({names})\n\n"
                   "A release of the app follows the releases of its libraries.",
        "tree": tree, "parents": [head]})["sha"]
    gh("-X", "PATCH", f"repos/{repo}/git/refs/heads/{branch}", payload={"sha": commit, "force": False})
    print(f"#{pr['number']}: {names}")


def main():
    dry = "--dry-run" in sys.argv[1:]
    repo = os.environ["GITHUB_REPOSITORY"]
    prs = [p for p in gh(f"repos/{repo}/pulls?state=open&per_page=50") if p["head"]["ref"].startswith("release-please--")]
    if not prs:
        print("no open release pull request")
        return 0
    libs = libraries()
    tags = {lib: library_tags(lib) for _, lib in libs}
    for pr in prs:
        branch = pr["head"]["ref"]
        moves, waiting = [], []
        for path, lib in libs:
            pin = gh(f"repos/{repo}/contents/{path}?ref={branch}")["sha"]
            if any(sha == pin for _, sha in tags[lib]):
                print(f"#{pr['number']}: {path} is already a release of {lib}")
                continue
            found = lowest_tag_containing(pin, tags[lib], lambda p, s, lib=lib: contains(lib, p, s))
            if found:
                moves.append((path, lib, *found))
            else:
                waiting.append((path, lib, pin))
        if moves:
            repin(repo, pr, moves, dry)
        if waiting:
            lines = []
            for path, lib, pin in waiting:
                rp = release_pr(lib)
                lines.append(waiting_line(path, lib, pin, rp["html_url"] if rp else None))
            comment(repo, pr["number"], waiting_body(lines), dry)
    return 0


if __name__ == "__main__":
    sys.exit(main())

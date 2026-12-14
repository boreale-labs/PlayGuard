#!/usr/bin/env python3
"""Points a release pull request's library/aurore at a release of Aurore.

A release pull request (release-please's branch) must follow a release of
Aurore: the `aurore-pin` job fails (once the pull request is labelled `release-ready`) until library/aurore is a vX.Y.Z tag.
main may follow a commit of Aurore, so the release pull request starts on one.
This script, run by .github/workflows/aurore-repin.yml, looks at each open
release pull request and:

- pin already a vX.Y.Z tag of Aurore: nothing to do;
- a tag of Aurore contains the pinned commit: pushes one commit to the pull
  request's branch that points library/aurore at the lowest such tag (a
  commit made through the API, so the release app signs it);
- no tag yet: says so in one comment on the pull request (updated, never
  repeated), with Aurore's open release pull request to merge first.

It never merges anything: releasing Aurore stays a decision of the maintainer.

Usage: tools/aurore_repin.py [--dry-run]   (GH_TOKEN and GITHUB_REPOSITORY set)
"""
import json
import os
import re
import subprocess
import sys

AURORE = "boreale-labs/Aurore"
SUBMODULE = "library/aurore"
MARKER = "<!-- aurore-repin -->"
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
    """[(name, sha)] of the vX.Y.Z entries of Aurore's tags, lowest version first."""
    found = [(name, sha) for name, sha in tags if TAG.match(name)]
    return sorted(found, key=lambda t: tuple(int(n) for n in TAG.match(t[0]).groups()))


def lowest_tag_containing(pin, tags, contains):
    """The first of tags (lowest version first) whose commit contains pin, or None.
    contains(pin, sha) says whether the commit sha has pin among its ancestors."""
    for name, sha in release_tags(tags):
        if sha == pin or contains(pin, sha):
            return name, sha
    return None


def contains(pin, sha):
    status = gh(f"repos/{AURORE}/compare/{pin}...{sha}")["status"]
    return status in ("ahead", "identical")


def aurore_tags():
    tags = gh(f"repos/{AURORE}/tags?per_page=100")
    newest = release_tags([(t["name"], t["commit"]["sha"]) for t in tags])[-MAX_TAGS:]
    return newest


def aurore_release_pr():
    for pr in gh(f"repos/{AURORE}/pulls?state=open&per_page=50"):
        if pr["head"]["ref"].startswith("release-please--"):
            return pr
    return None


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


def repin(repo, pr, tag, sha, dry):
    branch = pr["head"]["ref"]
    head = gh(f"repos/{repo}/git/ref/heads/{branch}")["object"]["sha"]
    base_tree = gh(f"repos/{repo}/git/commits/{head}")["tree"]["sha"]
    if dry:
        print(f"#{pr['number']}: would point {SUBMODULE} at {tag} ({sha[:12]}) on {branch}")
        return
    tree = gh("-X", "POST", f"repos/{repo}/git/trees", payload={
        "base_tree": base_tree,
        "tree": [{"path": SUBMODULE, "mode": "160000", "type": "commit", "sha": sha}]})["sha"]
    commit = gh("-X", "POST", f"repos/{repo}/git/commits", payload={
        "message": f"chore(deps): point Aurore at {tag}\n\nA release of the app follows a release of Aurore.",
        "tree": tree, "parents": [head]})["sha"]
    gh("-X", "PATCH", f"repos/{repo}/git/refs/heads/{branch}", payload={"sha": commit, "force": False})
    print(f"#{pr['number']}: {SUBMODULE} now points at {tag}")


def main():
    dry = "--dry-run" in sys.argv[1:]
    repo = os.environ["GITHUB_REPOSITORY"]
    prs = [p for p in gh(f"repos/{repo}/pulls?state=open&per_page=50") if p["head"]["ref"].startswith("release-please--")]
    if not prs:
        print("no open release pull request")
        return 0
    tags = aurore_tags()
    for pr in prs:
        branch = pr["head"]["ref"]
        pin = gh(f"repos/{repo}/contents/{SUBMODULE}?ref={branch}")["sha"]
        if any(sha == pin for _, sha in tags):
            print(f"#{pr['number']}: {SUBMODULE} is already a release of Aurore")
            continue
        found = lowest_tag_containing(pin, tags, contains)
        if found:
            repin(repo, pr, *found, dry)
            continue
        waiting = aurore_release_pr()
        hint = (f"Aurore's release pull request to merge first: {waiting['html_url']}." if waiting
                else "Aurore has no open release pull request: it needs a `feat`/`fix` commit since its last release.")
        comment(repo, pr["number"],
                f"`{SUBMODULE}` points at `{pin[:12]}`, which no `vX.Y.Z` tag of Aurore contains yet, so the "
                f"`aurore-pin` check would fail once the pull request is labelled `release-ready`. {hint} Once Aurore is released, the next run of "
                "`aurore-repin` points the submodule at its tag and the check can pass.", dry)
    return 0


if __name__ == "__main__":
    sys.exit(main())

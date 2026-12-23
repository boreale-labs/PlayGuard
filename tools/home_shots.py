#!/usr/bin/env python3
"""Takes the home page's screenshots of PlayGuard (site/README.md), from a web
simulator, in the console's 15 languages and in both themes:

    site/assets/shots/<the language's folder>/<screen>-<light|dark>.webp         the whole screen
    site/assets/shots/<the language's folder>/<screen>-phone-<light|dark>.webp   the part a phone shows
    ....mp4 of the same names, for CLIP's screen: a few silent seconds of it in use

English's folder is site/assets/shots/ itself, as its pages are at the site's
root. The screens and their phone's cut are SHOTS below; build_site.py reads
their sizes there. The simulator is the published release's: the home page
shows what a console gets today. After a release (docs/contributing/releases.md):

    gh release download v1.4.0 -p playguard-simulator.zip && unzip -d /tmp/simulator playguard-simulator.zip
    python3 web/serve.py /tmp/simulator 8000 &
    python3 tools/home_shots.py http://127.0.0.1:8000/ 1.4.0 [--clips] [language...]

--clips: the clips alone. The screens' addresses in the simulator (live()) are
to be opened once too: a release can move what their steps go through.

Built on boreale-site's tools/capture_shots.py, which holds still all that
moves, and tools/clips.py. Needs Playwright for Python with Chromium, Pillow and ffmpeg
(PLAYWRIGHT_CHROMIUM=<path> for a browser of its own).
"""
import io
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
from pathlib import Path
from urllib.parse import urlencode

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "site" / "assets" / "shots"
# name: (the tab it opens on, the keys to it once the focus is in the page,
#        the picture's width, the phone's cut: x, y, width, height of the
#        app's 1280x720 screen).
# The phone's cuts stop between two cards, in every language.
SHOTS = {
    "today": ("", [], 1600, (98, 85, 606, 270)),
    "week": ("play_timer", ["ArrowUp"] * 8, 1280, (596, 190, 632, 268)),
    "activity": ("activity", [], 1280, (98, 304, 576, 232)),
}
# A console in order: its clock set, its games sound, Nintendo's app unlinked.
STATE = {"accurate": "1", "games_ok": "1", "unpaired": "1", "look": "boreale"}   # the look with a sidebar, whose screens these are
PHONE_WIDTH = 760
THEMES = ("light", "dark")
JOBS = 4
# The steps from the simulator's start to each screen, for whoever tries it (web/README.md, `rec=`).
STEPS = {"today": "right", "week": "right.up*8", "activity": "right"}
# Fifteen more minutes, on Today: the seconds it lasts, the buttons pressed and when, and what a phone sees of it, in the
# proportions of its picture: the ring, the question, the ring again.
RING, QUESTION = (98, 85, 606, 271), (270, 170, 740, 331)
CLIP = {"screen": "today", "seconds": 7.5, "steps": [(1, "a"), (3.2, "right"), (3.9, "a")],
        "phone": [(0, RING), (1.1, QUESTION), (4.1, RING)]}
# Drawn by the processor in real time: more at once would lose frames.
CLIP_JOBS = 2


def size(name):
    """The whole screen's (width, height)."""
    width = SHOTS[name][2]
    return width, width * 9 // 16


def phone_size(name):
    """The phone's cut's (width, height)."""
    _, _, width, height = SHOTS[name][3]
    return PHONE_WIDTH, round(height * PHONE_WIDTH / width)


def live(name, language):
    """The simulator's query that opens it on the screen, the console in order as in the picture."""
    tab = SHOTS[name][0]
    return urlencode({"lang": language, **({"tab": tab} if tab else {}), **STATE, "rec": STEPS[name]}, safe="*")


def take_clip(capture_shots, clips, base, version, folder, language, theme):
    from playwright.sync_api import sync_playwright

    name = CLIP["screen"]
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch(
            executable_path=os.environ.get("PLAYWRIGHT_CHROMIUM") or None,
            args=["--no-proxy-server", "--use-gl=angle", "--use-angle=swiftshader", "--enable-unsafe-swiftshader"])
        page = browser.new_context(viewport={"width": 1400, "height": 900}, locale="en-US", timezone_id="UTC").new_page()
        url = capture_shots.simulator_url("playguard", version, base, SHOTS[name][0], language, theme) + "&look=boreale"
        capture_shots.capture(page, "playguard", url)
        page.evaluate("(steps) => runSteps(steps)", STEPS[name])
        capture_shots.still(page, name)
        frames = clips.record(page, CLIP["seconds"], CLIP["steps"])
        browser.close()
    width, height = phone_size(name)
    clips.write(frames, folder / f"{name}-{theme}.mp4", clips.SCREEN, [(0, (0, 0, *clips.SCREEN))])
    clips.write(frames, folder / f"{name}-phone-{theme}.mp4", (width, height + height % 2), CLIP["phone"])


def take(capture_shots, base, version, folder, language, theme, name):
    from PIL import Image
    from playwright.sync_api import sync_playwright

    tab, keys, _, (x, y, w, h) = SHOTS[name]
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch(
            executable_path=os.environ.get("PLAYWRIGHT_CHROMIUM") or None,
            args=["--no-proxy-server", "--use-gl=angle", "--use-angle=swiftshader", "--enable-unsafe-swiftshader"])
        context = browser.new_context(viewport={"width": 1600, "height": 1000}, device_scale_factor=2, locale="en-US",
                                      timezone_id="UTC", reduced_motion="reduce")
        context.clock.set_fixed_time(datetime.fromtimestamp(capture_shots.NOW, timezone.utc))
        page = context.new_page()
        first = capture_shots.capture(page, "playguard", capture_shots.simulator_url(
            "playguard", version, base, tab, language, theme) + "&look=boreale")
        # The page rounds the console's screen: its corners would show the page behind.
        page.evaluate("for (let e = document.getElementById('canvas'); e; e = e.parentElement) e.style.borderRadius = '0'")
        png = capture_shots.in_page(page, name, first)
        for key in keys:
            page.keyboard.press(key)
            page.wait_for_timeout(250)
        png = capture_shots.still(page, name)
        browser.close()
    folder.mkdir(parents=True, exist_ok=True)
    with Image.open(io.BytesIO(png)) as image:
        image = image.convert("RGB")
        scale = image.width / 1280
        image.resize(size(name), Image.Resampling.LANCZOS).save(folder / f"{name}-{theme}.webp", "WEBP", quality=80, method=6)
        image.resize(phone_size(name), Image.Resampling.LANCZOS, box=(x * scale, y * scale, (x + w) * scale, (y + h) * scale)
                     ).save(folder / f"{name}-phone-{theme}.webp", "WEBP", quality=80, method=6)


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    clips_only = "--clips" in sys.argv
    base, version, *only = [a for a in sys.argv[1:] if a != "--clips"]
    sys.path[:0] = [str(ROOT / "library" / "boreale-site"), str(ROOT / "library" / "boreale-site" / "tools")]
    import boreale_site as boreale
    import capture_shots
    import clips

    capture_shots.SHOTS["playguard"]["params"].update(STATE)
    # Playwright's sync API is one browser to a thread.
    for jobs, names in ((JOBS, [] if clips_only else SHOTS), (CLIP_JOBS, ["clip"])):
        with ThreadPoolExecutor(jobs) as pool:
            work = {}
            for language in only or boreale.CODES:
                here = (OUT / boreale.folder(language), language)
                for theme in THEMES:
                    for name in names:
                        job = (pool.submit(take_clip, capture_shots, clips, base, version, *here, theme) if name == "clip"
                               else pool.submit(take, capture_shots, base, version, *here, theme, name))
                        work[job] = f"{language} {theme} {name}"
            for job, what in work.items():
                job.result()
                print(what, flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())

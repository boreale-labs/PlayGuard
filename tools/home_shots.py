#!/usr/bin/env python3
"""Takes the home page's screenshots of PlayGuard (site/README.md), from a web
simulator, in the console's 15 languages and in both themes:

    site/assets/shots/<the language's folder>/<screen>-<light|dark>.webp         the whole screen
    site/assets/shots/<the language's folder>/<screen>-phone-<light|dark>.webp   the part a phone shows

English's folder is site/assets/shots/ itself, as its pages are at the site's
root. The screens and their phone's cut are SHOTS below; build_site.py reads
their sizes there. The simulator is the published release's: the home page
shows what a console gets today. After a release (docs/contributing/releases.md):

    gh release download v1.4.0 -p playguard-simulator.zip && unzip -d /tmp/simulator playguard-simulator.zip
    python3 web/serve.py /tmp/simulator 8000 &
    python3 tools/home_shots.py http://127.0.0.1:8000/ 1.4.0 [language...]

Built on boreale-site's tools/capture_shots.py, which holds still all that
moves. Needs Playwright for Python with Chromium and Pillow
(PLAYWRIGHT_CHROMIUM=<path> for a browser of its own).
"""
import io
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
from pathlib import Path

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
    "level": ("restrictions", ["ArrowRight"], 1280, (98, 118, 574, 246)),
}
# A console in order: its clock set, its games sound, Nintendo's app unlinked.
STATE = {"accurate": "1", "games_ok": "1", "unpaired": "1"}
PHONE_WIDTH = 760
THEMES = ("light", "dark")
JOBS = 4


def size(name):
    """The whole screen's (width, height)."""
    width = SHOTS[name][2]
    return width, width * 9 // 16


def phone_size(name):
    """The phone's cut's (width, height)."""
    _, _, width, height = SHOTS[name][3]
    return PHONE_WIDTH, round(height * PHONE_WIDTH / width)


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
            "playguard", version, base, tab, language, theme))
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
    base, version, *only = sys.argv[1:]
    sys.path[:0] = [str(ROOT / "library" / "boreale-site"), str(ROOT / "library" / "boreale-site" / "tools")]
    import boreale_site as boreale
    import capture_shots

    capture_shots.SHOTS["playguard"]["params"].update(STATE)
    # Playwright's sync API is one browser to a thread.
    with ThreadPoolExecutor(JOBS) as pool:
        work = {pool.submit(take, capture_shots, base, version, OUT / boreale.folder(language), language, theme, name):
                f"{language} {theme} {name}" for language in only or boreale.CODES for theme in THEMES for name in SHOTS}
        for job, what in work.items():
            job.result()
            print(what, flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Draws the landscape of the main screen under the Mosaic appearance
(source/activity/home_tiles.cpp), the website's own at night and at dawn:

    resources/img/home/sky_<dark|light>.jpg     the sky, the mountains, the lake and its shore, down to the
                                                theme's background, which it ends in
    resources/img/home/house_<dark|light>.png   the house, its pines, their light and their reflection, cut out

    CHROMIUM=<path> tools/home_landscape.py [<out-dir>]

The sky is boreale-site's picture and the house is the website's
(tools/site_home.py), in the colours of its landscape.css: change them there,
then run this again. The app draws the day's arc itself, between the two.

Needs Chromium, which paints the drawings, and Pillow.
"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SITE = ROOT / "library" / "boreale-site"
sys.path[:0] = [str(SITE), str(ROOT / "tools")]
import site_home  # noqa: E402
from boreale_site import landscape  # noqa: E402

# On the app's screen of 1280 by 720: a unit of the scene is SCALE px, its middle in the middle, its
# horizon at GROUND (mosaic_home::Setup::GROUND).
SCALE, GROUND = 0.86, 404
# x, y, width, height there, as in home_tiles.cpp, and the pixels drawn for one of them. The sky is as
# fine as boreale-site's picture, no finer; the house as a docked console shows it.
SKY = (0, 0, 1280, 620, 0.875)
HOUSE = (440, 300, 400, 190, 1.5)
FADE = 0.31   # the part of the sky's picture, from its foot, that melts into the background
PINES = ((-206, 78), (-182, 52), (146, 60), (170, 92), (194, 48))
FINER = 3   # drawn that much larger, then reduced
# The profile's `background` (Aurore's mosaique.theme) is the site's --bg.
THEMES = {"dark": "night", "light": "dawn"}


def tokens(theme):
    """The scene's colours in landscape.css: the night's first, the dawn's over them."""
    css = (SITE / "assets" / "landscape.css").read_text(encoding="utf-8")
    night, dawn = css.split("@media (prefers-color-scheme: light)", 1)
    names = "bg|land|build|build-2|window|glow|glow-light|mirror"
    found = dict(re.findall(rf"--({names}): ([^;]+);", night))
    if theme == "light":
        found.update(re.findall(rf"--({names}): ([^;]+);", dawn.split("/* The header's two menus", 1)[0]))
    return found


def page(theme, area, sky):
    x, y, width, height, _ = area
    colour = tokens(theme)
    middle = landscape.WIDTH / 2
    box = f"{middle + (x - 640) / SCALE} {landscape.HORIZON + (y - GROUND) / SCALE} {width / SCALE} {height / SCALE}"
    if sky:
        picture = (SITE / "assets" / "landscape" / f"{THEMES[theme]}.webp").as_uri()
        drawn = f'<image href="{picture}" x="-560" y="-420" width="2560" height="1080" preserveAspectRatio="none"/>{landscape.shore(250, 1190)}'
    else:
        pines = "".join(landscape.pine(middle + at, tall) for at, tall in PINES)
        place = f"{pines}{landscape.glow(684, landscape.HORIZON - 30, 96)}{site_home.house()}"
        # The house's own light is left of the middle of the scene, as its gable is
        drawn = (f'<g mask="url(#s-water)" opacity="{colour["mirror"]}"><use href="#place" transform="matrix(1 0 0 -1 0 {2 * landscape.SHORE + 2})"/></g>'
                 f'<g id="place">{place}</g><path class="s-land" d="M{middle - 230} {landscape.HORIZON}h460v{landscape.SHORE - landscape.HORIZON + 4}h-460z"/>')
    foot = f'<div style="position:absolute;inset:{100 - FADE * 100}% 0 0;background:linear-gradient(transparent,{colour["bg"]} 92%)"></div>' if sky else ""
    return f"""<!doctype html><meta charset="utf-8"><style>
body {{ margin: 0; width: {width}px; height: {height}px; overflow: hidden; }}
svg {{ display: block; width: 100%; height: 100%; }}
.s-land {{ fill: {colour["land"]}; }} .s-build {{ fill: {colour["build"]}; }} .s-build-2 {{ fill: {colour["build-2"]}; }}
.s-window {{ fill: {colour["window"]}; }}
.s-glow-in {{ stop-color: {colour["glow"]}; stop-opacity: {colour["glow-light"]}; }} .s-glow-out {{ stop-color: {colour["glow"]}; stop-opacity: 0; }}
</style><body><svg viewBox="{box}">{landscape._DEFS}{drawn}</svg>{foot}"""


def paint(html, area, folder):
    """The page as pixels, reduced from a larger one so that every edge is smooth."""
    _, _, width, height, density = area
    source, target = folder / "page.html", folder / "page.png"
    source.write_text(html, encoding="utf-8")
    target.unlink(missing_ok=True)
    subprocess.run([os.environ.get("CHROMIUM", "chromium"), "--headless", "--no-sandbox", "--hide-scrollbars", "--allow-file-access-from-files",
                    "--default-background-color=00000000", f"--force-device-scale-factor={density * FINER}", f"--window-size={width},{height}",
                    f"--screenshot={target}", source.as_uri()], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=120)
    size = round(width * density), round(height * density)
    # With its colours multiplied by the alpha, so that the edge does not darken
    return Image.open(target).convert("RGBa").resize(size, Image.Resampling.LANCZOS).convert("RGBA")


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "resources" / "img" / "home"
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as folder:
        for theme in THEMES:
            sky = paint(page(theme, SKY, True), SKY, Path(folder)).convert("RGB")
            sky.save(out / f"sky_{theme}.jpg", quality=92, subsampling=0, optimize=True)
            paint(page(theme, HOUSE, False), HOUSE, Path(folder)).save(out / f"house_{theme}.png", optimize=True)
    for path in sorted(out.iterdir()):
        with Image.open(path) as picture:
            print(f"{path.name}: {picture.width} x {picture.height}, {path.stat().st_size} bytes, {picture.width * picture.height * 4} decoded")


if __name__ == "__main__":
    main()

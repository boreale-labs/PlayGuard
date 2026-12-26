#!/usr/bin/env python3
"""The library of forwarder icons (Console › Forwarders › Icon), drawn again.

branding/forwarder-icons/<id>.svg is each icon's medallion (the navy disc,
the play-time ring, its sign), and this sets it on a small flat landscape, as
the icons of Boréale's apps are (the Horizon series: a sky at an hour of the
night, the aurora, three grounds): every medallion at the same size and the
same height (MARK_AT, MARK_SCALE, as the kit's marks), which leaves the room
under it for a name the console may write (forwarder_icon::with_name).
badge.svg and badge-frame.svg are the two badges drawn over the icon of a
forwarder protected with the PIN, as they are. All drawn as the 256 x 256
PNGs the app reads (resources/img/forwarder/): the icons opaque, the badges
transparent but for themselves. The PNGs are in the repository; run this
after changing an SVG, and add an icon's id to
source/util/forwarder_library.cpp's IDS (and its name to every catalog).

Usage: tools/forwarder_icons.py [repo-dir] [--svg <folder>]   (needs
Playwright for Python with Chromium; --svg also keeps the drawings as SVG)
"""
import glob
import os
import random
import re
import sys

ARGS = [a for a in sys.argv[1:] if a != "--svg"]
SVG_OUT = sys.argv[sys.argv.index("--svg") + 1] if "--svg" in sys.argv[1:-1] else ""
if SVG_OUT:
    ARGS.remove(SVG_OUT)
ROOT = ARGS[0] if ARGS else "."
SRC = f"{ROOT}/branding/forwarder-icons"
OUT = f"{ROOT}/resources/img/forwarder"
PX = 256
BADGES = ("badge", "badge-frame")

SNOW = "#E8EEF7"
AURORA, ICE, VIOLET = "#00FFCC", "#33BBFF", "#8A5CFF"
# Where a medallion sits, and how large: the height and (about) the size of
# the marks on the apps' icons (the kit's MARK_AT, MARK_SCALE).
MARK_AT, MARK_SCALE = 104, 0.58

# The hours of the sky: its stops (top, middle, horizon), then the far, middle
# and near grounds, the lake, and how strong the aurora is.
HOURS = {
    "night":   dict(sky=("#070E26", "#0F2550", "#1C4A6E"), far="#27477A", mid="#172C52", near="#0A1328", lake="#143258", aur=0.95),
    "blue":    dict(sky=("#0A1440", "#1B3878", "#3B6BA8"), far="#3D639C", mid="#1F3869", near="#0B1630", lake="#24497F", aur=0.7),
    "dusk":    dict(sky=("#110E33", "#2C2468", "#62459A"), far="#51408F", mid="#2B255C", near="#100E2C", lake="#352C73", aur=0.75),
    "predawn": dict(sky=("#0A1230", "#1D3462", "#566392"), far="#40548A", mid="#1E2E58", near="#0B142C", lake="#2A3F70", aur=0.6, warm=True),
}

# Grounds: the far ridge, the middle one, the near ground, each closed at the bottom.
PEAKS = (
    "M0 176 L 22 150 L 40 164 L 70 122 L 92 150 L 112 136 L 140 166 L 168 118 L 196 152 L 214 140 L 256 172 L 256 256 L 0 256 Z",
    "M0 196 L 30 172 L 54 186 L 86 160 L 118 190 L 150 168 L 182 192 L 214 166 L 256 192 L 256 256 L 0 256 Z",
    "M0 212 C 50 196, 96 206, 138 202 S 220 190, 256 204 L 256 256 L 0 256 Z",
)
PEAKS_LIT = "M70 122 L 92 150 L 80 152 L 74 140 Z M168 118 L 196 152 L 184 150 L 176 136 Z M22 150 L 40 164 L 30 164 Z"
HILLS = (
    "M0 170 C 40 140, 78 150, 112 166 S 186 128, 256 156 L 256 256 L 0 256 Z",
    "M0 192 C 46 178, 84 186, 128 180 S 208 160, 256 186 L 256 256 L 0 256 Z",
    "M0 210 C 60 196, 120 214, 176 204 S 236 196, 256 200 L 256 256 L 0 256 Z",
)
SHORE = (
    "M0 172 L 28 152 L 52 164 L 84 134 L 110 158 L 136 148 L 166 164 L 198 136 L 226 158 L 256 148 L 256 256 L 0 256 Z",
    "M0 180 C 40 172, 70 178, 110 176 S 200 170, 256 178 L 256 256 L 0 256 Z",
    "",
)
GROUNDS = {"peaks": PEAKS, "hills": HILLS, "shore": SHORE}
WAVE = "M0 116 C 50 78, 104 128, 162 90 S 232 60, 256 72"
WAVE_HIGH = "M0 74 C 60 52, 120 86, 176 58 S 236 40, 256 46"
# The places the library goes through, one after the other in the icons' order.
SCENES = [("night", "hills"), ("blue", "peaks"), ("dusk", "shore"), ("predawn", "hills"), ("night", "peaks"), ("blue", "shore"),
          ("dusk", "hills"), ("predawn", "peaks")]


def pine(x, y, h, fill):
    w = h * 0.42
    return (f'<path d="M{x} {y - h} L {x + w * 0.55:.1f} {y - h * 0.52:.1f} L {x + w * 0.3:.1f} {y - h * 0.52:.1f} '
            f'L {x + w * 0.8:.1f} {y - h * 0.14:.1f} L {x - w * 0.8:.1f} {y - h * 0.14:.1f} L {x - w * 0.3:.1f} {y - h * 0.52:.1f} '
            f'L {x - w * 0.55:.1f} {y - h * 0.52:.1f} Z M{x - w * 0.12:.1f} {y - h * 0.14:.1f} h{w * 0.24:.1f} v{h * 0.14:.1f} '
            f'h-{w * 0.24:.1f} Z" fill="{fill}"/>')


def scene(hour, ground, seed):
    """The landscape, to the edges: the sky, its stars, the aurora in two curtains and its line, the grounds."""
    h = HOURS[hour]
    rnd = random.Random(seed)
    far, mid, near = GROUNDS[ground]
    stars = "".join(
        f'<circle cx="{rnd.randint(10, 246)}" cy="{rnd.randint(8, 104)}" r="{rnd.choice((0.9, 1.1, 1.4, 1.7))}" fill="{SNOW}" '
        f'opacity="{rnd.choice((0.45, 0.65, 0.9))}"/>' for _ in range(9))
    warm = '<rect y="120" width="256" height="76" fill="url(#s-warm)"/>' if h.get("warm") else ""
    lake = ""
    if ground == "shore":
        lake = (f'<rect y="178" width="256" height="78" fill="{h["lake"]}"/>'
                '<rect y="178" width="256" height="78" fill="url(#s-colour)" opacity="0.16"/>'
                f'<path d="M24 196 h70 M120 190 h96 M60 210 h120 M150 224 h80 M16 232 h64" stroke="{SNOW}" stroke-opacity="0.22" '
                'stroke-width="2.5" stroke-linecap="round"/>'
                f'<path d="M0 236 C 70 226, 170 244, 256 232 L 256 256 L 0 256 Z" fill="{h["near"]}"/>')
    trees = pine(26, 214, 30, h["near"]) + pine(40, 216, 20, h["near"]) if ground != "shore" else ""
    return f"""<defs>
    <linearGradient id="s-sky" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="{h["sky"][0]}"/><stop offset="0.5" stop-color="{h["sky"][1]}"/><stop offset="0.8" stop-color="{h["sky"][2]}"/></linearGradient>
    <linearGradient id="s-colour" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="{AURORA}"/><stop offset="0.6" stop-color="{ICE}"/><stop offset="1" stop-color="{VIOLET}"/></linearGradient>
    <linearGradient id="s-rise" gradientUnits="userSpaceOnUse" x1="0" y1="124" x2="0" y2="0"><stop offset="0" stop-color="#fff" stop-opacity="0.85"/><stop offset="0.35" stop-color="#fff" stop-opacity="0.4"/><stop offset="1" stop-color="#fff" stop-opacity="0"/></linearGradient>
    <linearGradient id="s-warm" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#FF9E7A" stop-opacity="0"/><stop offset="1" stop-color="#FFB98A" stop-opacity="0.55"/></linearGradient>
    <pattern id="s-rays" width="11" height="256" patternUnits="userSpaceOnUse"><rect width="11" height="256" fill="#fff" opacity="0.5"/><rect x="2" width="3" height="256" fill="#fff"/><rect x="7" width="2" height="256" fill="#fff" opacity="0.8"/></pattern>
    <filter id="s-rayblur" x="-10%" y="-10%" width="120%" height="120%"><feGaussianBlur stdDeviation="1.6 0"/></filter>
    <mask id="s-curtain" maskUnits="userSpaceOnUse" x="0" y="0" width="256" height="256"><g filter="url(#s-rayblur)"><rect x="-8" width="272" height="256" fill="url(#s-rays)"/></g></mask>
    <mask id="s-a1" maskUnits="userSpaceOnUse" x="0" y="0" width="256" height="256"><path d="{WAVE} L 256 0 L 0 0 Z" fill="url(#s-rise)"/></mask>
    <mask id="s-a2" maskUnits="userSpaceOnUse" x="0" y="0" width="256" height="256"><path d="{WAVE_HIGH} L 256 0 L 0 0 Z" fill="url(#s-rise)"/></mask>
    <filter id="s-shadow" x="-50%" y="-50%" width="200%" height="200%"><feDropShadow dx="0" dy="4" stdDeviation="5" flood-color="#030816" flood-opacity="0.5"/></filter>
  </defs>
  <rect width="256" height="256" fill="url(#s-sky)"/>
  {warm}{stars}
  <g opacity="{h["aur"] * 0.45:.3f}" mask="url(#s-a2)"><rect width="256" height="256" fill="url(#s-colour)"/></g>
  <g opacity="{h["aur"]}" mask="url(#s-a1)"><rect width="256" height="256" fill="url(#s-colour)" mask="url(#s-curtain)"/></g>
  <path d="{WAVE}" fill="none" stroke="url(#s-colour)" stroke-width="3" stroke-linecap="round" opacity="{min(1, h["aur"] + 0.1):.2f}"/>
  <path d="{far}" fill="{h["far"]}"/>{f'<path d="{PEAKS_LIT}" fill="{SNOW}" opacity="0.16"/>' if ground == "peaks" else ""}
  <path d="{mid}" fill="{h["mid"]}"/>{lake}
  {f'<path d="{near}" fill="{h["near"]}"/>' if near else ""}
  {trees}"""


def medallion(svg):
    """A source's drawing, without its <svg> and its note."""
    body = re.search(r"<svg[^>]*>(.*)</svg>", svg, re.S).group(1)
    return re.sub(r"<!--.*?-->", "", body, flags=re.S).strip()


def icon(svg, place):
    """The icon of the library's `place`-th medallion (its source `svg`), on its landscape."""
    hour, ground = SCENES[place % len(SCENES)]
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{PX}" height="{PX}" viewBox="0 0 256 256">\n  '
            f'{scene(hour, ground, place * 7 + 3)}\n  <g filter="url(#s-shadow)" transform="translate(128 {MARK_AT}) '
            f'scale({MARK_SCALE}) translate(-128 -128)">{medallion(svg)}</g>\n</svg>\n')


def drawings(src):
    """{name: its SVG as drawn}: the icons by id, each on the next place, and the badges as they are."""
    out = {}
    place = 0
    for path in sorted(glob.glob(f"{src}/*.svg")):
        name = os.path.basename(path)[:-4]
        with open(path) as f:
            svg = f.read()
        if name in BADGES:
            out[name] = svg
        else:
            out[name] = icon(svg, place)
            place += 1
    return out


def main():
    from playwright.sync_api import sync_playwright

    os.makedirs(OUT, exist_ok=True)
    drawn = drawings(SRC)
    for old in glob.glob(f"{OUT}/*.png"):
        if os.path.basename(old)[:-4] not in drawn:
            os.remove(old)
    if SVG_OUT:
        os.makedirs(SVG_OUT, exist_ok=True)
    with sync_playwright() as p:
        browser = p.chromium.launch()
        page = browser.new_page(viewport={"width": PX, "height": PX})
        for name, svg in drawn.items():
            if SVG_OUT:
                with open(f"{SVG_OUT}/{name}.svg", "w") as f:
                    f.write(svg)
            page.set_content(f'<body style="margin:0;background:transparent">{svg}</body>')
            out = f"{OUT}/{name}.png"
            page.locator("svg").screenshot(path=out, omit_background=True)
            print(out)
        browser.close()


if __name__ == "__main__":
    main()

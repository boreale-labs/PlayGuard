"""The website's home page (site/README.md): its opening, the place it stands
on, and its sections, for tools/build_site.py.

The place is a house on the shore of boreale-site's lake with the day's play
time over it: PlayGuard's own ring, its upper half an arc in the sky and its
lower one the arc's reflection. The numbers are those of the screenshot under
it (home_shots.py): 1 h 20 min played of 2 h, 40 min left.

"Plan an evening" is that same arc, from 16:00 to midnight, which the
visitor's limit and bedtime move (site/assets/site.js). Without a script it
shows the evening it starts with.
"""
import html
import math

import home_shots
from boreale_site import landscape

# The questions, in the page's order; the documentation's search has them too.
FAQ = ["bypass", "ban", "children", "pin"]
# What the page shows without a picture: each name and what it does.
MORE = ["age", "forwarders", "undo", "games"]
# Home Assistant's dashboard of PlayGuard, whole and for a phone (site/README.md says how it is taken).
HA_SIZE, HA_PHONE = (1080, 1018), (760, 549)
# Other people's projects that go with PlayGuard: key, name, author, address.
# What each one needs is its text (site/i18n/); the README lists them too.
WORKS_WITH = [("ask", "Ask for Time", "sobraghe", "https://github.com/sobraghe/ask-for-time"),
              ("panel", "Parental Control panel", "sobraghe", "https://github.com/sobraghe/parental-control-panel"),
              ("switchu", "SwitchU", "PoloNX", "https://github.com/PoloNX/SwitchU")]

# ---- The place -----------------------------------------------------------

CENTRE, RADIUS = 720, 226
PLAYED = 80 / 120   # of the day's limit


def on_arc(part, radius=RADIUS):
    """The point of the arc `part` of the way from its left foot to its right one."""
    angle = math.pi * (1 - part)
    return CENTRE + radius * math.cos(angle), landscape.HORIZON - radius * math.sin(angle)


def arc(a, b):
    (x1, y1), (x2, y2) = on_arc(a), on_arc(b)
    return f"M{x1:.1f} {y1:.1f}A{RADIUS} {RADIUS} 0 0 1 {x2:.1f} {y2:.1f}"


def house():
    """A cabin: a long low side with its door, and a gable of glass towards the lake."""
    return (landscape.smoke(782, 396)
            + '<path class="s-build" d="M776 398h13v22h-13zM632 452L654 414H804L826 452Z"/>'
            '<path class="s-build-2" d="M642 452H816V486H642Z"/>'
            '<path class="s-build" d="M632 452L684 396L736 452H723L684 410L645 452ZM742 458h15v28h-15z"/>'
            '<path class="s-build-2" d="M650 451L684 410L718 451V486H650Z"/>'
            '<path class="s-window" d="M662 480V450L684 424L706 450V480Z"/><path class="s-window bedroom" d="M773 460h27v14h-27z"/>'
            '<path class="s-build-2" d="M682.5 424h3v56h-3zM662 453h44v3h-44zM785 460h3v14h-3z"/>')


def scene(t):
    x, y = on_arc(PLAYED)
    pines = "".join(landscape.pine(x_, h) for x_, h in ((566, 78), (590, 52), (862, 60), (886, 92), (909, 48), (334, 58), (356, 84), (1098, 72)))
    place = (f'<path class="s-line day-track" d="{arc(0, 1)}"/>'
             f'<path class="s-line day-played" pathLength="100" d="{arc(0, PLAYED)}"/>'
             f'<g class="s-flame">{landscape.glow(round(x, 1), round(y, 1), 46)}</g><circle class="s-steel" cx="{x:.1f}" cy="{y:.1f}" r="13"/>'
             f'{pines}{landscape.glow(684, landscape.HORIZON - 30, 96)}{house()}')
    words = (f'<text class="s-text day-left" x="{CENTRE}" y="350">{t("scene_time")}</text>'
             f'<text class="s-text day-of" x="{CENTRE}" y="380">{t("scene_left")}</text>')
    return landscape.scene(place, html.unescape(t("scene_label")), words=words, css="day")


# ---- Plan an evening -----------------------------------------------------

# The evening on its arc, in minutes: from 16:00 to midnight, the game started at 17:00.
EVENING = {"from": 16 * 60, "to": 24 * 60, "start": 17 * 60, "limit": 120, "bed": 20 * 60 + 30}
PLAN_CENTRE, PLAN_RADIUS = 320, 262


def hours(minutes):
    return f"{minutes // 60 % 24}:{minutes % 60:02d}"


def planner(t):
    """The evening to plan, still without site.js, which wakes its controls."""
    e = EVENING
    span = e["to"] - e["from"]
    end = min(e["start"] + e["limit"], e["bed"])
    c, r = PLAN_CENTRE, PLAN_RADIUS

    def mark(minutes, radius):
        angle = math.pi * (1 - (minutes - e["from"]) / span)
        return c + radius * math.cos(angle), 300 - radius * math.sin(angle)

    path = f"M{c - r} 300A{r} {r} 0 0 1 {c + r} 300"
    ticks = ""
    for hour in range(16, 25):
        (x1, y1), (x2, y2) = mark(hour * 60, r - 20), mark(hour * 60, r - (30 if hour % 2 else 34))
        ticks += f'<path d="M{x1:.1f} {y1:.1f}L{x2:.1f} {y2:.1f}"/>'
    labels = "".join(f'<text data-minutes="{h * 60}" x="{mark(h * 60, r - 54)[0]:.1f}" y="{mark(h * 60, r - 54)[1] + 5:.1f}">{h}:00</text>'
                     for h in (18, 20, 22))
    turn = lambda minutes: f"rotate({(minutes - e['from']) / span * 180:.2f} {c} 300)"
    chips = "".join(
        f'<label><input type="radio" name="extra" value="{value}" disabled{" checked" if not value else ""}><span>{text}</span></label>'
        for value, text in ((0, t("plan_none")), *((n, "+" + t("scene_time").replace("40", str(n))) for n in (15, 30, 60))))
    return f"""      <form class="plan" data-from="{e['from']}" data-to="{e['to']}" data-start="{e['start']}"
            data-by-limit="{t('plan_by_limit')}" data-by-bed="{t('plan_by_bed')}">
        <div class="plan-sky" aria-hidden="true">
          <svg viewBox="0 0 640 332">
            <path class="plan-track" d="{path}"/>
            <path class="plan-play" pathLength="{span}" stroke-dasharray="{end - e['start']} {span * 2}" stroke-dashoffset="-{e['start'] - e['from']}" d="{path}"/>
            <g class="plan-ticks">{ticks}</g><g class="plan-hours">{labels}</g>
            <g class="plan-bed" transform="{turn(e['bed'])}"><circle cx="{c - r}" cy="300" r="15"/><path d="M{c - r - 5} 293a8 8 0 1 0 12 9a7 7 0 0 1-12-9z"/></g>
            <circle class="plan-now" transform="{turn(end)}" cx="{c - r}" cy="300" r="11"/>
          </svg>
          <p class="plan-end"><span>{t('plan_end')}</span><strong class="plan-time">{hours(end)}</strong></p>
        </div>
        <div class="plan-controls">
          <p class="plan-field"><label for="plan-limit">{t('plan_limit')}</label><output for="plan-limit">2 h</output>
            <input id="plan-limit" type="range" disabled min="15" max="300" step="15" value="{e['limit']}"></p>
          <p class="plan-field"><label for="plan-bed">{t('plan_bed')}</label><output for="plan-bed">{hours(e['bed'])}</output>
            <input id="plan-bed" type="range" disabled min="{17 * 60 + 30}" max="{23 * 60 + 45}" step="15" value="{e['bed']}"></p>
          <fieldset><legend>{t('plan_extra')}</legend><div class="plan-chips">{chips}</div></fieldset>
          <p class="plan-result" aria-live="polite"><span class="sr">{t('plan_end')} <span class="plan-time">{hours(end)}</span>.</span>
            <span class="plan-why">{t('plan_by_limit')}</span></p>
        </div>
      </form>"""


# ---- The page ------------------------------------------------------------

def shot(t, links, name, key, frame="", lazy=True):
    """A screen of the console in the visitor's theme, cut for a phone, with the way to it in the simulator and, for one of
    them, a clip of it in use (home_shots.py)."""
    base = links["shots"]
    clip = [f"{base}/{name}-{cut}.mp4" for cut in ("light", "dark", "phone-light", "phone-dark")] if name == home_shots.CLIP["screen"] else None
    live = f"{links['simulator'].partition('?')[0]}?{home_shots.live(name, t.lang)}"
    return landscape.shot(f"{base}/{name}-light.webp", html.unescape(t(key)), *home_shots.size(name), dark=f"{base}/{name}-dark.webp",
                          phone=(f"{base}/{name}-phone-light.webp", f"{base}/{name}-phone-dark.webp", *home_shots.phone_size(name)),
                          frame=frame, lazy=lazy, live=live, clip=clip, catalog={key: t(key) for key in ("shot_try", "shot_watch", "shot_stop")})


def opening(t, links):
    """The hero and its scene, on the sky the page opens."""
    # A sentence after another: no space between them in Japanese and Chinese.
    space = "" if t.lang.startswith(("ja", "zh")) else " "
    return f"""    <section class="hero">
      <h1>{t('hero_title')}</h1>
      <p class="lede">{t('hero_lede')}{space}{t('hero_sub')}</p>
      <div class="actions">
        <a class="button primary" href="#install">{t('install_cta')}</a>
        <a class="button" href="{links['simulator']}">{t('try')}</a>
        <small>{t('hero_note')}</small>
      </div>
    </section>
    {scene(t)}
"""


def body(t, links):
    """The page under its scene. `links`: the addresses of the simulator, the
    shots (a folder), the video, the zip, and the documentation's pages, and
    the firmware the release supports ("firmware": its oldest, its newest)."""
    base = links["shots"]

    def benefit(name, title, text, picture, more="", flip=False, anchor=""):
        return (f'    <section class="section split middle{" flip" if flip else ""}"{f" id=\"{anchor}\"" if anchor else ""}>\n'
                f'      <div class="section-head"><h2>{t(title)}</h2><p>{t(text)}</p>{more}</div>\n      {picture}\n    </section>\n')

    ha = landscape.shot(f"{base}/ha-light.webp", html.unescape(t("ha_alt")), *HA_SIZE, dark=f"{base}/ha-dark.webp",
                        phone=(f"{base}/ha-phone-light.webp", f"{base}/ha-phone-dark.webp", *HA_PHONE))
    # On a phone, the first two are one row to swipe through.
    benefits = "\n".join([
        '    <div class="swipe">',
        benefit("week", "week_title", "week_text", shot(t, links, "week", "week_alt")),
        benefit("activity", "activity_title", "activity_text", shot(t, links, "activity", "activity_alt"), flip=True),
        "    </div>",
        benefit("ha", "ha_title", "ha_text", ha, anchor="home-assistant",
                more=f'<p class="aside">{t("ha_needs")}</p><p><a href="{links["ha"]}">{t("ha_link")}</a></p>'),
    ])
    about = {"console": f' <a href="{links["nintendo_app"]}">{t("nintendo_app_link")}</a>'}
    more = {"forwarders": f' <a href="{links["forwarders"]}">{t("fwd_link")}</a>'}
    # A sentence after another: no space between them in Japanese and Chinese.
    space = "" if t.lang.startswith(("ja", "zh")) else " "
    rows = landscape.rows([(t(f"more_{key}"), t(f"more_{key}_text") + more.get(key, "")) for key in MORE], phone="fold")
    works = landscape.rows(
        (t("works_by").replace("{{name}}", name).replace("{{author}}", author),
         f'{t(f"works_{key}_text")}{space}<a href="{url}" rel="noreferrer">{t("works_link")}</a>')
        for key, name, author, url in WORKS_WITH)
    # Open, not folded: what a parent doubts is answered in plain sight.
    further = {"children": f'{space}<a href="{links["replacement"]}">{t("faq_children_link")}</a>',
               "pin": f'{space}<a href="{links["locked_out"]}">{t("locked_out_link")}</a>'}
    questions = "\n".join(
        f'        <div id="faq-{q}"><dt>{t(f"faq_{q}_q")}</dt><dd>{t(f"faq_{q}_a")}{further.get(q, "")}</dd></div>' for q in FAQ)
    # The shots are in Horizon, which the releases before 1.5.0 do not have.
    look = f'      <p class="aside">{t("new_look")}</p>\n' if t.version.startswith("v1.4.") else ""
    oldest, newest = links["firmware"]
    need = t("install_need").replace("{{min}}", oldest).replace("{{max}}", newest)
    steps = landscape.steps([
        (t("step_get"), f'{t("step_get_text")} <a href="{links["zip"]}">{t("download")}</a>'),
        (t("step_open"), t("step_open_text")),
        (t("step_first"), t("step_first_text"))])
    return f"""    <section class="section" id="features">
{landscape.facts([(t(f"fact_{key}"), t(f"fact_{key}_text") + about.get(key, "")) for key in ("console", "quiet", "nintendo")])}
    </section>

    <section class="section" id="evening">
      <div class="section-head"><h2>{t('plan_title')}</h2><p>{t('plan_text')}</p></div>
{planner(t)}
    </section>

    <section class="section day-screen">
      <div class="section-head"><h2>{t('day_title')}</h2><p>{t('day_text')}</p></div>
      {shot(t, links, "today", "day_alt", frame="console")}
{look}      <p class="actions"><a class="button tour-open" href="{links['video']}">{t('tour_watch')}</a></p>
      <dialog class="tour" aria-label="{t('tour_watch')}">
        <video controls playsinline preload="none" width="1280" height="720"></video>
        <button type="button" class="tour-close" aria-label="{t('close')}"></button>
      </dialog>
    </section>

{benefits}
    <section class="section" id="works-with">
      <div class="section-head"><h2>{t('works_title')}</h2><p>{t('works_intro')}</p></div>
      {works}
    </section>

    <section class="section" id="faq">
      <div class="section-head"><h2>{t('faq_title')}</h2><p>{t('faq_intro')}</p></div>
      <dl class="answers">
{questions}
      </dl>
    </section>

    <section class="section">
      <h2>{t('more_title')}</h2>
      {rows}
    </section>

    <section class="section split" id="install">
      <div class="section-head"><h2>{t('install_title')}</h2><p>{t('install_text')}</p>
        <p class="aside">{need}</p><p class="aside"><a href="{links['compatibility']}">{t('compat_link')}</a></p></div>
      {steps}
    </section>

    <section class="ground">
      <div class="section">
        <div class="section-head"><h2>{t('close_title')}</h2><p>{t('close_text')}</p></div>
        <div class="actions">
          <a class="button primary" href="#install">{t('install_cta')}</a>
          <a class="button" href="{links['simulator']}">{t('try')}</a>
        </div>
      </div>
    </section>
"""

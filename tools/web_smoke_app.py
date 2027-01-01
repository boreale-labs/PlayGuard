"""PlayGuard's own part of the web simulator's smoke test
(library/boreale-kit/tools/web_smoke.py): its scenarios and values.

- every tab in turn; a page in each kind of start: today's limit reached, the
  protected homebrew, the start-up error (no Atmosphère), the alarm;
- "errors": an unlock that fails ends in its dialog;
- the time moved on from the buttons under the screen, without a restart;
- the console's line under the screen, and Restart the console;
- the look the page opens in, and a demo started late in the evening.
"""
import time

from web_smoke import fail, log_text, open_page, saved_settings, scenario, shot, steps, wait_logged, START_S

# The same moment for every screen (Thursday 8 October 2026, 15:00 in Paris),
# the focus still, the header's badge on one build, the page in English, in
# Boréale's look, whose tabs the steps go through; the look the page opens in
# has its own scenario (horizon).
FIXED = "lang=en-US&theme=light&look=boreale&now=1791471600&still_focus=1&no_daily=1&version=1.0.0:1a2b3c4"
REPO = "boreale-labs/PlayGuard"
STEPS_TAB = "activity"
REPORT_HAS = ("template=1-bug.yml", "steps=")
TRIES = ("more_time", "child", "limit", "tour")
TRY_PREFIX = "horizon"
TRY_ARGS = "&still_focus=1&no_daily=1"
TRY_UNFINISHED = ("limit",)
JAPANESE_ARGS = "&no_daily=1"
KEPT = (("", "sim_console.bin"),)
UNDER_PAD = ".time"
FIRST = ("horizon_tour", "tour", "tabs")


# desktop_smoke's tour of the tabs, each one in turn from the sidebar: the
# preview comment's Today, Activity, Play timer and Console on the way.
@scenario
def tabs(new_page):
    page = new_page()
    if open_page(page, FIXED, "tabs"):
        shot(page, "overview")
        for name in ["activity", "play_timer", "protection", "console", "connections", "backups", "preferences", "about"]:
            steps(page, "down")
            shot(page, name if name in ("play_timer", "activity", "console") else f"tabs_{name}")
        if page.evaluate("document.body.dataset.playguard") != "ready":
            fail("tabs: PlayGuard stopped on the way")
        else:
            print("ok   every tab")


# The other kinds of start of the preview comment: today's limit reached,
# the start-up error (no Atmosphère).
@scenario
def limit_reached(new_page):
    page = new_page()
    if open_page(page, FIXED + "&restricted=1", "limit_reached"):
        shot(page, "limit_reached")
        print("ok   limit_reached")


# Protection › Protected homebrew in use (PLAYGUARD_SIM_FORWARDERS): the card, the
# groups and badges, then the steps to the lock.
@scenario
def forwarders(new_page):
    page = new_page()
    if open_page(page, FIXED + "&forwarders=1&tab=protection", "forwarders"):
        steps(page, "right.up*2.down*3.a")   # Age restrictions, PIN, Block all games, Protected homebrew
        shot(page, "forwarders")
        print("ok   forwarders")


@scenario
def init_error(new_page):
    page = new_page()
    if open_page(page, FIXED + "&no_cfw=1", "init_error"):
        shot(page, "init_error")
        print("ok   init_error")


# desktop_smoke's "alarm": a warning only, the limit passed.
@scenario
def alarm(new_page):
    page = new_page()
    if open_page(page, FIXED + "&alarm_only=1&restricted=1", "alarm"):
        shot(page, "alarm_overview_over")
        steps(page, "down*2")
        shot(page, "alarm_play_timer_over")
        print("ok   alarm")


# desktop_smoke's "errors", its first half: a limit change while the
# unlock fails ends in the "could not unlock" dialog, not a toast.
@scenario
def unlock_error(new_page):
    page = new_page()
    if open_page(page, FIXED + "&fail=unlock&restricted=1&autosync_off=1&ntp=offline&network_offset=1411", "errors"):
        steps(page, "down*2.right.up*12.down.a")   # Play timer (opens on the clock, to do) › up to the week › Per-day limits
        steps(page, "down.a")              # Same limit every day
        shot(page, "errors_picker")
        steps(page, "up.a.down.down.a")    # another limit, Profiles, Save: the change needs the unlock
        shot(page, "errors_gate")
        steps(page, "right.a")             # Unlock and apply
        if not wait_logged(page, "Could not unlock parental controls", 10):
            fail("errors: no 'could not unlock' dialog")
        else:
            shot(page, "errors_unlock_failed")
            steps(page, "a")
            print("ok   errors")


# The time moved on, live: no reload, the URL and the log follow.
@scenario
def live(new_page):
    page = new_page()
    if open_page(page, FIXED, "time"):
        page.evaluate("window.notReloaded = true")
        page.click("#time-buttons button:last-child")   # +1 h
        if not wait_logged(page, "live: skip=3600", 5):
            fail("time: +1 h did not reach PlayGuard")
        elif not page.evaluate("window.notReloaded === true"):
            fail("time: the page reloaded")
        elif "skip=3600" not in page.url:
            fail(f"time: the URL does not say skip=3600 ({page.url})")
        else:
            print("ok   time moved on without a restart")
        # A live setting from the panel (closed, its group folded until then).
        page.click("#panel-toggle")
        page.evaluate("document.querySelector('[data-group=games]').open = true")
        page.check("[data-name=idle]")
        page.click("#apply")
        if not wait_logged(page, "live: idle=1", 5) or not page.evaluate("window.notReloaded === true"):
            fail("live: idle from the panel did not reach PlayGuard without a restart")
        else:
            print("ok   live setting from the panel")
        # The CJK font, after the start in English.
        if not wait_logged(page, "Using zh-Hans font", 30):
            fail("cjk: the font was not added after the start")
        else:
            print("ok   CJK font added after the start")


# The console's line under the screen (playguard_web_console()): the game
# running and its time left, then, an hour later, the limit reached and the
# game suspended, with its notice. With keep=1, Restart the console ends a
# temporary unlock and starts PlayGuard again.
@scenario
def console(new_page):
    page = new_page()
    line = "document.getElementById('console-line')"
    if open_page(page, FIXED, "console"):
        try:
            page.wait_for_function(f"!{line}.hidden", timeout=5000)
        except Exception:
            fail("console: no line under the screen")
            return
        shown = page.inner_text("#console-text")
        if "Star Kart Racers running" not in shown or "left" not in shown:
            fail(f"console: not the game and its time left ({shown})")
        page.click("#time-buttons button:last-child")   # +1 h: the limit passed
        if not wait_logged(page, "console: time's up, Star Kart Racers suspended", 5):
            fail(f"console: the limit passed, no suspension ({page.inner_text('#console-text')})")
        elif page.evaluate(f"{line}.dataset.tone") != "stop" or page.is_hidden("#toast"):
            fail("console: the suspension not shown as one")
        elif not page.is_hidden("#console-restart"):
            fail("console: Restart the console offered without keep=1")
        else:
            print("ok   console line")
    page = new_page()
    if open_page(page, FIXED + "&keep=1&unlocked=1", "console (kept)"):
        try:
            page.wait_for_function(f"{line}.dataset.tone === 'free'", timeout=5000)
        except Exception:
            fail(f"console: not unlocked ({page.inner_text('#console-line')})")
            return
        # The button ready to be clicked (visible, still, not covered), on
        # its own: a wait here says why, apart from the reload's.
        page.locator("#console-restart").click(trial=True, timeout=10000)
        # The page reloads itself once the folder is written to IndexedDB:
        # on a slow runner as long as a start reads it back (keep (again),
        # some 17 s), hence a start's allowance rather than 15 s.
        with page.expect_navigation(timeout=START_S * 1000):
            page.click("#console-restart")
        try:
            page.wait_for_function("document.body && document.body.dataset.playguard === 'ready'", timeout=START_S * 1000)
            page.wait_for_function(f"!{line}.hidden && {line}.dataset.tone !== 'free'", timeout=5000)
            print("ok   console restarted, locked again")
        except Exception:
            fail(f"console: still unlocked after a restart ({page.inner_text('#console-line')})")


@scenario
def tour(new_page):
    page = new_page()
    if open_page(page, FIXED + "&tour=1", "tour"):
        if not wait_logged(page, "steps: done", 90) or "live: skip=3600" not in log_text(page):
            fail("tour: it did not play to its end")
        else:
            print("ok   tour")


# The page as a visitor opens it, in the look it starts with (Horizon,
# web/params.json's `look`): the row of what to try first, and the settings'
# panel, closed until asked.
@scenario
def horizon(new_page):
    page = new_page()
    fixed = FIXED.replace("&look=boreale", "")
    if not open_page(page, fixed, "horizon"):
        return
    shot(page, "horizon")
    look = saved_settings(page).get("look_extra", {}).get("values", {}).get("kit/appearance")
    if look != "horizon":
        fail(f"horizon: PlayGuard started in {look}")
    if page.is_visible("#panel"):
        fail("horizon: the settings open before being asked for")
    page.click("#panel-toggle")
    if not page.is_visible("#panel"):
        fail("horizon: the settings' button opens nothing")
    tries = page.evaluate("[...document.querySelectorAll('#try a')].map((a) => a.href)")
    if len(tries) != len(TRIES):
        fail(f"horizon: {len(tries)} scenes to try")
    print("ok   horizon")


# Opened late in the evening: the demo still starts in the afternoon, with
# time left to play. The browser's time zone is the one where it is 22 h now.
@scenario
def evening(new_page):
    west = (time.gmtime().tm_hour - 22) % 24
    zone = f"Etc/GMT+{west}" if west <= 12 else f"Etc/GMT-{24 - west}"
    page = new_page(timezone_id=zone)
    if not open_page(page, "still_focus=1&no_daily=1", "evening"):
        return
    shot(page, "evening")
    hour = page.evaluate("new Date().getHours()")
    ask = "JSON.parse(Module.ccall('playguard_web_console', 'string', [], []))"
    told = page.evaluate(ask)
    start = page.evaluate("(s) => new Date(s * 1000).getHours()", told["now"])
    time.sleep(2)
    if hour not in (22, 23) or start != 16:
        fail(f"evening: {hour} h in the browser, {start} h on the console")
    elif page.evaluate(ask)["now"] <= told["now"]:
        fail("evening: the console's clock stands still")
    elif abs(told["footer"] - told["now"]) > 60:
        fail(f"evening: the footer's clock is not the console's ({told})")
    elif told["left"] <= 0 or told["restricted"]:
        fail(f"evening: no time left to play ({told})")
    else:
        print("ok   evening")



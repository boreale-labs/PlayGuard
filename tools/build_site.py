#!/usr/bin/env python3
"""Builds PlayGuard's website (site/README.md) into <out-dir>: a home page and
the documentation (docs/*.md, docs/<language>/*.md) in each of the console's 15
languages, English at the root and the others in /<language>/.

- The home page's texts are site/i18n/<language>.json (en-US.json the
  reference; a text missing elsewhere is shown in English). `{{app:<key>}}`
  in them is the app's own text for that key, in that language
  (resources/i18n/<language>/playguard.json), so a menu named on the site is
  named as on the console; `{{version}}` the latest release
  (.release-please-manifest.json), `{{number}}` the same without its "v".
- The documentation is the Markdown of docs/: a language reads
  docs/<language>/ where it has the page (Canadian French reads docs/fr/),
  else the English one, with a note saying so. A translation starts with
  `<!-- translated from docs/<page>.md, sha256 <12 hex> -->`
  (library/boreale-site/tools/doc_stamp.py writes it): when the English page no longer has that
  hash, the page says that the English one has changed since. Links between the docs and to the README become the
  site's pages; other files of the repository link to GitHub.
- The screenshots are the console's in each language when SITE_SCREENSHOTS
  names the folder tools/site_screenshots.mjs wrote them to (CI), else the
  English ones of images/screenshots/.
- For search engines and AI assistants: absolute links (SITE_URL, the site's
  address), a sitemap (and robots.txt at a domain's root), structured data (JSON-LD), and each page of the
  documentation in Markdown next to it, listed in llms.txt (llms-full.txt has
  them all in one file). SITE_NOINDEX=1 keeps a pull request's preview out of
  search engines.
- The simulator (web/README.md) is not built here: the deployment
  (.github/workflows/pages.yml) puts it in /simulator/.

What the apps' sites share (the languages, the documentation in two versions,
the changelog, search, llms.txt) is boreale_site/product.py; here, what
PlayGuard's alone has.

Usage: tools/build_site.py <out-dir> [repo-root]          (needs Python-Markdown)
"""
import os
import re
import sys
from pathlib import Path

# What Boréale's sites share (library/boreale-site, a submodule).
sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "library" / "boreale-site"))
from boreale_site import folder as lang_dir, product  # noqa: E402

import site_home  # noqa: E402  (the home page, beside this file)

REPO_URL = "https://github.com/boreale-labs/PlayGuard"
# Visitors' console reports on the compatibility page: the file
# .github/workflows/console-reports.yml writes, on the branch of that name, read
# by the visitor's browser (site/assets/reports.js). That page alone may reach it.
REPORTS_HOST = "https://raw.githubusercontent.com"
REPORTS_URL = f"{REPORTS_HOST}/boreale-labs/PlayGuard/console-reports/console-reports.json"
REPORTS_FORM = f"{REPO_URL}/discussions/new?category=console-reports"
REPORTS_WORDS = ("count", "empty", "one", "works", "partly", "fails", "firmware", "more", "typed", "author",
                 "changed", "tried")
FW_POLICY = "modules/playguard/core/fw_policy.h"   # in library/boreale-link
TOUR = "images/video/playguard-tour-60.mp4"   # the tour's minute-long cut, in English


class PlayGuard(product.Product):
    key, name, repo_url = "playguard", "PlayGuard", REPO_URL
    # The documentation, in the sidebar's order.
    docs = [("getting-started", "guide"), ("nintendo-app", "guide"), ("features", "guide"), ("install", "guide"), ("compatibility", "guide"),
            ("troubleshooting", "guide"),
            ("companion-app", "reference"), ("config", "reference"), ("themes", "reference"),
            ("parental-controls", "reference")]
    faq = site_home.FAQ
    simulator_url = "https://guard.boreale.dev/simulator/"
    atom_subtitle = "Parental controls for a Nintendo Switch with Atmosphère"
    # README.fr.md: the releases up to 1.2.0 had one, their French pages link to it.
    readmes = ("README.md", "README.fr.md")
    # The console's screens tools/site_screenshots.mjs takes in each language.
    localized_shots = ("dashboard", "play_timer", "per_day", "activity", "activity_game", "restrictions", "protection",
                       "console", "clock", "preferences")
    application_subcategory = "Parental controls"

    def doc_versions(self, t, lang, to_root, page_name):
        """No version switch on that page either (compare_release()): it would call it the development version's."""
        switch, release, main = super().doc_versions(t, lang, to_root, page_name)
        return "" if self.for_release(page_name) else switch, release, main

    def for_release(self, page_name):
        return page_name == "nintendo-app" and (self.latest_tag_name or "").startswith("v1.4.")

    def compare_release(self):
        super().compare_release()
        # Written after 1.4.0, about 1.4.0: no "describes the development version" above it while that is the latest
        # release (a page new since a release has that note otherwise).
        self.changed -= {page for page, _ in self.docs if self.for_release(page)}

    def doc_body(self, t, lang, to_root, page_name, assets):
        """A translated section answers to its English anchor without a script too: the other pages' links name it
        (the release's among them, which were written before the translation and do not change)."""
        *head, out = super().doc_body(t, lang, to_root, page_name, assets)
        out = re.sub(r'<(h[23]) id="[^"]+" data-en="([^"]+)">', lambda m: f'<span id="{m.group(2)}"></span>{m.group(0)}', out)
        return (*head, out)

    # ---- The home page.

    def home_page(self, t, lang, to_root, assets):
        links = self.home_links(lang, to_root)
        return site_home.body(t, links), site_home.opening(t, links)

    def nav(self, t, lang, home, path):
        links = [("nav_features", f"{home}#features"), ("nav_ha", f"{home}#home-assistant"),
                 ("nav_install", f"{home}#install"), ("nav_docs", f"{home}docs/getting-started/")]
        return links, "nav_docs" if path.startswith("docs/") else None

    def language_assets(self, lang):
        return [TOUR, self.tour_video(lang)]

    def screenshot(self, lang, name):
        """The screenshot `name` under assets/: the console's in `lang` when
        SITE_SCREENSHOTS has it, in its dark theme as the site is (its light one
        when there is no dark one), else the English one of images/screenshots/."""
        for file in (f"{name}-dark.webp", f"{name}.webp"):
            if self.screenshot_dir and os.path.exists(os.path.join(self.screenshot_dir, lang, file)):
                return f"images/screenshots/{lang}/{file}"
        return f"images/screenshots/{name}.png"

    def tour_video(self, lang):
        """The home page's tour under assets/: `lang`'s own (tools/render_tour.mjs)
        when SITE_SCREENSHOTS has it, else the English one, its minute-long cut."""
        if self.screenshot_dir and os.path.exists(os.path.join(self.screenshot_dir, lang, "tour.mp4")):
            return f"images/screenshots/{lang}/tour.mp4"
        return TOUR

    def home_links(self, lang, to_root):
        """Where the home page leads (site_home.py)."""
        top = f"{to_root}{lang_dir(lang)}"
        return {
            "simulator": f"{to_root}simulator/?lang={lang}",
            "shots": f"{to_root}assets/shots/{lang_dir(lang)}".rstrip("/"),
            "video": f"{to_root}assets/{self.tour_video(lang)}",
            "zip": f"{REPO_URL}/releases/latest",
            "ha": f"https://ha.boreale.dev/{lang_dir(lang)}",
            "forwarders": f"{top}docs/features/{self.section_anchor('features', lang, 'forwarders')}",
            "compatibility": f"{top}docs/compatibility/",
            "nintendo_app": f"{top}docs/nintendo-app/",
            "replacement": f"{top}docs/compatibility/{self.section_anchor('compatibility', lang, 'playguard-or-a-replacement-sysmodule')}",
            "locked_out": f"{top}docs/troubleshooting/#{self.locked_out_anchor(lang)}",
            "firmware": (self.firmware("PCTL_FW_MIN_PLAYTIMER", self.latest_tag_name),
                         self.firmware("PCTL_FW_TESTED_MAX", self.latest_tag_name)),
        }

    # ---- The documentation.

    def fw_policy(self, tag=None):
        """boreale-link's fw_policy.h: the one here, or the one the release `tag`
        was built with (its submodule's commit, fetched when it is not here)."""
        link = "library/boreale-link"
        if not tag:
            with open(os.path.join(self.root, link, FW_POLICY), encoding="utf-8") as f:
                return f.read()
        commit = (self.git("rev-parse", f"{tag}:{link}") or "").strip()
        text = commit and self.git("-C", link, "show", f"{commit}:{FW_POLICY}")
        if commit and not text:
            self.git("-C", link, "fetch", "--quiet", "--depth=1", "origin", commit)
            text = self.git("-C", link, "show", f"{commit}:{FW_POLICY}")
        if not text:   # never main's instead: it would promise what the release does not do
            raise SystemExit(f"site: {tag}'s library/boreale-link/{FW_POLICY} not found")
        return text

    def firmware(self, macro, tag=None):
        """A firmware version of fw_policy.h ('21.0.0'), as tools/gen_compat.py reads it: main's, or the release `tag`'s."""
        m = re.search(rf"#define {macro}\s+MAKEHOSVERSION\((\d+),\s*(\d+),\s*(\d+)\)", self.fw_policy(tag))
        if not m:
            raise SystemExit(f"site: {macro} not found in {tag or 'main'}'s library/boreale-link/{FW_POLICY}")
        return ".".join(m.groups())

    def compat_check(self, t):
        """The compatibility page's check: a firmware typed, what PlayGuard does
        on it (site.js), from the app's own limits so that it never disagrees:
        the latest release's, which is what a console runs (main's in docs/dev/).
        A firmware only main supports is said to come with the next version."""
        tag = None if self.docset.prefix == "docs/dev/" else self.latest_tag_name
        low, high = self.firmware("PCTL_FW_MIN_PLAYTIMER", tag), self.firmware("PCTL_FW_TESTED_MAX", tag)
        coming = self.firmware("PCTL_FW_TESTED_MAX")
        def text(key):
            return self.release_text(t, key).replace("{{min}}", low).replace("{{max}}", high)
        soon = f' data-next="{coming}" data-coming="{text("compat_next")}"' if coming != high else ""
        return (f'<div class="compat-check" hidden data-min="{low}" data-max="{high}" data-full="{text("compat_full")}"'
                f' data-no-timer="{text("compat_no_timer")}" data-newer="{text("compat_newer")}"{soon}'
                f' data-invalid="{text("compat_invalid")}">'
                f'<p><strong>{t("compat_check")}</strong></p>'
                f'<label for="compat-fw">{t("compat_field")}</label>'
                f'<input id="compat-fw" type="text" inputmode="decimal" autocomplete="off" autocorrect="off" spellcheck="false" enterkeyhint="done" placeholder="{high}">'
                f'<p class="compat-result" aria-live="polite"></p></div>\n')

    def console_reports(self, t, to_root):
        """The compatibility page's console reports, hidden until reports.js has
        read them: what visitors say of their own try, never what is supported."""
        words = "".join(f'<span data-w="{key}">{t(f"reports_{key}")}</span>' for key in REPORTS_WORDS)
        return (f'<div class="rp" id="console-reports" hidden data-answers="{REPORTS_URL}">'
                f'<p class="rp-title"><strong>{t("reports_title")}</strong></p><p class="rp-lede">{t("reports_text")}</p>'
                f'<template class="rp-words">{words}</template><div class="rp-found" aria-live="polite"></div>'
                f'<p><a class="button" href="{REPORTS_FORM}">{t("reports_write")}</a></p>'
                f'<p class="rp-how">{t("reports_how")} {t("reports_from")}</p></div>\n'
                f'<script src="{to_root}assets/reports.js" defer></script>\n')

    def locked_out_anchor(self, lang):
        # The anchor of "Locked out?", the first section of the troubleshooting
        # page the language reads.
        source, _ = self.doc_source("troubleshooting", lang)
        with open(os.path.join(self.root, source), encoding="utf-8") as f:
            for line in f:
                if line.startswith("## "):
                    return product.github_slug(line[3:].strip())
        return ""

    def doc_extras_before_contents(self, t, page_name):
        return self.compat_check(t) if page_name == "compatibility" else ""

    def doc_extras(self, t, page_name, to_root, body):
        if page_name != "compatibility":
            return body
        # Before the page's second section, after what PlayGuard supports.
        sections = [m.start() for m in re.finditer(r"<h2 ", body)]
        at = sections[1] if len(sections) > 1 else len(body)
        return body[:at] + self.console_reports(t, to_root) + body[at:]

    def csp(self, body):
        """The site's policy, and for the page that shows the console reports, where they are read."""
        if 'id="console-reports"' not in body:
            return self.csp_policy
        return self.csp_policy.replace("connect-src 'self'", f"connect-src 'self' {REPORTS_HOST}")

    # ---- For search engines and AI assistants.

    def software_screenshots(self, lang):
        return [f"{self.url}assets/shots/{lang_dir(lang)}{name}-dark.webp" for name in site_home.home_shots.SHOTS]

    def software_features(self, t):
        return [t(key, escape=False) for key in ("week_title", "activity_title", "ha_title",
                                                 *(f"more_{key}" for key in site_home.MORE))]

    def llms_intro(self, t, version):
        p = lambda key: t(key, escape=False)
        return [
            f"{p('hero_lede')} {p('hero_sub')} {p('fact_quiet_text')}", "",
            f"- {p('cfw_title')} {p('cfw_text')}",
            f"- {p('compat_text')}",
            f"- Latest release: {version} — {REPO_URL}/releases/latest (`playguard.zip`, to extract at the root of the SD card;"
            " also in the Homebrew App Store and sphaira).",
            f"- Free software under the GNU GPL v3: {REPO_URL}",
            f"- Try it in a browser, against a simulated console: {self.url}simulator/",
            f"- The website in the console's 15 languages: {self.url}; the documentation in other languages: "
            + self.llms_languages(t) if t.lang == "en-US" else f"- English: {self.url}llms.txt",
        ]

    def llms_links(self):
        return [f"- [Roadmap]({REPO_URL}/blob/main/ROADMAP.md)",
                f"- [Home Assistant]({REPO_URL}/blob/main/docs/home-assistant.md): the optional link to an MQTT"
                " broker and Home Assistant",
                f"- [Optional sysmodules]({REPO_URL}/blob/main/sysmodule/README.md): the recovery sysmodule and the"
                " remote link's agent"]


if __name__ == "__main__":
    sys.exit(PlayGuard(__doc__).main())

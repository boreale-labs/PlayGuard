#!/usr/bin/env python3
"""Static checks on the app resources (run in CI and by `make check`).

The checks every app shares are the kit's (library/boreale-kit/tools/
app_resources.py, which lists them); here are PlayGuard's own:

- a text of the app's or the website's catalogs still in English is warned
  about;
- the menu paths the texts cite lead somewhere;
- every history kind the code records (record_event("...")) is one
  history_logic names, and a warning for a source it does not name;
- every forwarder icon of the library has its source SVG and its PNG, and the
  SVGs use only the colours of Boréale's kit;
- an emoji of the release notes without its image is an error.

Usage: tools/check_resources.py [repo-root]
"""
import glob
import json
import os
import re
import sys
import unicodedata

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "library", "boreale-kit", "tools"))
import app_resources  # noqa: E402

# Names that read the same in every language.
SAME_IN_EVERY_LANGUAGE = {"about/made_in_france", "tools/update_via_values/appstore", "update/appstore",
                          "tools/storage_emummc", "tools/storage_sysmmc"}
# The same, in the website's catalogs (site/i18n/).
SITE_SAME_IN_EVERY_LANGUAGE = {"tour_console_b1"}

# The menu paths the catalogs' texts cite ("Connections › Home Assistant") lead somewhere: they start at one of the sidebar's tabs
# (playguard/tabs/, in that language) and every step after it is a label the
# catalog has (a title, a section, a line). A screen that goes away takes its
# strings with it (an unused key is an error), so a text that still sends the
# user there fails here. Paths into the console's own menus ("System Settings ›
# System", "HOME menu ›") do not start at a tab: they are not checked.
PATH_END = r"›)(.,;:*`\"«»|—\n。、）（！？"
LABEL_MAX = 60


def menu_labels(cat):
    return {str(v).strip() for v in cat.values()
            if isinstance(v, str) and 0 < len(v.strip()) <= LABEL_MAX
            and "›" not in v and "{}" not in v and "\n" not in v}


def menu_path_errors(text, lang, labels, tab_re, where):
    out = []
    for m in tab_re.finditer(text):
        tab = m.group(1)
        steps = [t.strip() for t in re.split(r"\s*›\s*", m.group(2)) if t.strip()]
        for i, step in enumerate(steps):
            last = i == len(steps) - 1
            if step in labels:
                continue
            # The last step may run into the sentence: "Connections › Home Assistant links it".
            if last and any(step.startswith(l) and (len(step) == len(l) or not step[len(l)].isalnum()
                                                    or unicodedata.east_asian_width(step[len(l)]) in "WF")
                            for l in labels):
                continue
            out.append(f"{where}: \"{tab} › {' › '.join(steps)}\" cites \"{step}\", which is no label of the {lang} "
                       f"catalog: a screen that moved or went away?")
            break
    return out


def issue_suffixes(check):
    """games/issues/<issue>/<part>: each issue its short text and its cause;
    its fix too, except "key_too_new" (fix_key gives it firmware's)."""
    out = []
    for issue in check.returned_by("source/action/game_check_text.cpp", "issue_key"):
        out += [f"{issue}/short", f"{issue}/cause"] + ([] if issue == "key_too_new" else [f"{issue}/fix"])
    return out


class Rules(app_resources.AppRules):
    missing_emoji_fails = True
    doc_url_to_website = True
    words_kit_texts = True
    # What follows is the archive format: its `title_id` is not a config key.
    config_doc_end = "## `activity-daily`"

    def translation(self, check, lang, cat):
        # Still in English: a value identical to en-US with three or more words is
        # most likely a placeholder nobody translated (names and brands aside).
        for k in sorted(set(check.base) & set(cat)):
            v = str(cat[k])
            if v == str(check.base[k]) and k not in SAME_IN_EVERY_LANGUAGE and not k.startswith("tools/languages/") \
                    and len(re.findall(r"[A-Za-z]{2,}", v)) >= 3:
                check.warnings.append(f"{lang}: {k} is still in English")

    def translations(self, check):
        """The website's texts left in English, by the same rule."""
        def site_catalog(path):
            try:
                with open(path, encoding="utf-8") as f:
                    return app_resources.flatten(json.load(f))
            except Exception as e:  # noqa: BLE001
                check.errors.append(f"{path}: {e}")
                return {}

        site_english = f"{check.root}/site/i18n/en-US.json"
        if not os.path.exists(site_english):
            return
        site_base = site_catalog(site_english)
        for path in sorted(glob.glob(f"{check.root}/site/i18n/*.json")):
            lang = os.path.basename(path)[:-len(".json")]
            if lang == "en-US":
                continue
            cat = site_catalog(path)
            for k in sorted(set(site_base) & set(cat)):
                v = str(cat[k])
                if v == str(site_base[k]) and k not in SITE_SAME_IN_EVERY_LANGUAGE \
                        and len(re.findall(r"[A-Za-z]{2,}", v)) >= 3:
                    check.warnings.append(f"site {lang}: {k} is still in English")

    def texts(self, check):
        for lang, cat in sorted(check.catalogs.items()):
            tabs = sorted({v for k, v in cat.items() if k.startswith("tabs/")}, key=len, reverse=True)
            if not tabs:
                continue
            # The labels of PlayGuard's catalog and of its libraries' (Aurore's Cadran screens
            # and the kit's: Preferences › Palette is Aurore's).
            labels = menu_labels(cat)
            for lib in glob.glob(f"{check.root}/library/*/resources/i18n/{lang}/*.json"):
                labels |= menu_labels(app_resources.flatten(json.load(open(lib, encoding="utf-8"))))
            tab_re = re.compile(r"(?<![›\w] )(?<!\w)(" + "|".join(re.escape(t) for t in tabs) + r")((?:\s*›\s*[^" + PATH_END + r"]+)+)")
            for k, v in sorted(cat.items()):
                if isinstance(v, str) and not k.startswith("tabs/"):
                    check.errors += menu_path_errors(v, lang, labels, tab_re, f"{lang}: {k}")

    def theme_keys(self, check):
        # source/ui/palette.hpp's KEYS: colours, not strings.
        return set(re.findall(r'\{\s*"(playguard/[^"]+)",', app_resources.read(f"{check.root}/source/ui/palette.hpp")))

    def code_key(self, check, key, path):
        # The start of the remote link's topics, not of a key.
        return key == "playguard/" and path.endswith("boreale-kit/source/util/privacy.cpp")

    def dynamic_keys(self, check):
        # Every prefix a key is built under at runtime, with the values the code
        # can put after it: from the code's own list where there is one, else
        # written out here, next to where the code counts them.
        return {
            # Loops over 0..N-1 (the screens' pickers and the week).
            "activity/import_skip/": app_resources.numbers(6),   # activity_import.cpp: one per activity_log::Skip
            "activity/none/": app_resources.numbers(6),        # activity_tab.cpp: one per period (activity_summary::PERIODS)
            "activity/periods/": app_resources.numbers(6),     # activity_tab.cpp: activity_summary::PERIODS
            "library/views/": app_resources.numbers(2),        # games_activity.cpp: list, covers
            "library/orders/": ["played", "recent", "name"],   # games_logic::ORDER_WORDS
            "days_short/": app_resources.numbers(7),
            "restrictions/levels/": app_resources.numbers(5),  # format_text.cpp, level_name: up to 4
            "history/filters/": app_resources.numbers(check.enum_count("source/action/history_logic.hpp", "Filter")),
            # The code's lists (the days, months, languages, themes, text sizes and
            # sidebars are Aurore's Cadran's, in its own cadran.json).
            "games/group_note/": check.returned_by("source/action/game_check_text.cpp", "category_key"),
            "games/group_note_switch2/": ["fix", "reinstall"],
            "games/groups/": check.returned_by("source/action/game_check_text.cpp", "category_key"),
            "games/issues/": issue_suffixes(check),
            "history/kinds/": check.array_of("source/action/history_logic.cpp", "KINDS"),
            "history/sources/": check.array_of("source/action/history_logic.cpp", "SOURCES"),
            "system_titles/": check.array_of("source/util/system_titles.cpp", "TITLES"),
            "pin_lock/modes/": check.array_of("source/action/pin_lock_logic.cpp", "MODES"),
            "sections/": [t for t in check.array_of("source/util/config.hpp", "START_TABS") if t not in ("dashboard", "activity")],   # home_shore.cpp
            "tabs/": check.array_of("source/util/config.hpp", "START_TABS") +
            re.findall(r'open_label\("(\w+)"\)', app_resources.read(f"{check.root}/source/action/notice_sources.cpp")) +
            re.findall(r'"tab/(\w+)"', app_resources.read(f"{check.root}/source/activity/screen_hooks.cpp")),   # a tab's screen name, for the way back
            "restrictions/org_where/": check.array_of("source/tab/restrictions_tab.cpp", "ORG_WHERE"),
            "forwarders/icon_lib/": check.array_of("source/util/forwarder_library.cpp", "IDS"),   # icon_sheet.cpp: the library's icons
            # notice_sources::reason_of: what a row's badge is for, the ids its tab marks
            # (TabBase::mark(row, { "id", ... })).
            "notices/short/": [i for f in glob.glob(f"{check.root}/source/tab/*.cpp")
                               for ids in re.findall(r'\bmark\([^,;]+,\s*\{([^}]*)\}\)', app_resources.read(f))
                               for i in re.findall(r'"(\w+)"', ids)],
            # The remote link (sync_activity.cpp, sync_orders.cpp) and the
            # components (components_setup.cpp).
            "sync/policies/": check.returned_by("library/boreale-link/modules/playguard/sync/sync_conf.c", "sync_policy_name"),
            # "unknown": an enumerator out of range, never in an outcome.
            "sync/reasons/": [r for r in check.returned_by("library/boreale-link/modules/playguard/sync/sync_apply.c", "sync_reason_name") if r != "unknown"],
            "modules/done/": [v for path in ("library/boreale-kit/source/action/component_flow.cpp",
                                              "library/boreale-kit/source/action/sysmodule_flow.cpp",
                                              "library/boreale-kit/source/action/agent_manage_flow.cpp")
                              for call in re.findall(r"\brecord\(([^;{]*?)\);", app_resources.read(f"{check.root}/{path}"))
                              for v in app_resources.strings_of(call)],
        }

    def code(self, check):
        # The kinds and sources of the history the code writes, against those the
        # History screen names.
        kinds = check.dynamic["history/kinds/"]
        sources = check.dynamic["history/sources/"] | {"", "profile"}   # "profile": named apart
        for path, text in sorted(check.code_text.items()):
            for k in re.findall(r'record_event\(\s*"(\w+)"', text) + \
                    re.findall(r'record_event\(\s*\w+\s*\?\s*"(\w+)"\s*:\s*"(?:\w+)"', text) + \
                    re.findall(r'record_event\(\s*\w+\s*\?\s*"\w+"\s*:\s*"(\w+)"', text):
                if k not in kinds:
                    check.errors.append(f"{path}: records the history kind \"{k}\", which history_logic does not know (KINDS)")
            for src in sorted(set(re.findall(r'(?:record_event\(\s*"\w+"\s*,|write_days\([^,()]+,|write_alarm_\w+\([^,()]+,|'
                                  r'turn_alarm_on\()\s*"(\w*)"', text))):
                if src not in sources:
                    check.warnings.append(f"{path}: writes the history source \"{src}\", which history_logic does not name "
                                    f"(SOURCES, and a key under playguard/history/sources/)")

    def image_is_named(self, check, rel):
        # The forwarder icons: named by their id (forwarder_library's IDS).
        return rel.startswith("img/forwarder/") and \
            rel[len("img/forwarder/"):-len(".png")] in check.dynamic.get("forwarders/icon_lib/", set())

    def files(self, check):
        # Forwarder icons: a source and a PNG each, in the kit's colours only.
        KIT_COLOURS = {"#0B1424", "#0E1A33", "#E8EEF7", "#A9B6CC", "#00FFCC", "#33BBFF", "#8A5CFF",
                       "#0A1020"}   # the last is the deep night of the kit's icons, not a token
        for icon in check.array_of("source/util/forwarder_library.cpp", "IDS") + ["badge"]:
            for folder, ext in (("branding/forwarder-icons", "svg"), ("resources/img/forwarder", "png")):
                if not os.path.exists(f"{check.root}/{folder}/{icon}.{ext}"):
                    check.errors.append(f"forwarder icon {icon}: {folder}/{icon}.{ext} is missing (tools/forwarder_icons.py)")
        for svg in sorted(glob.glob(f"{check.root}/branding/forwarder-icons/*.svg")):
            for colour in sorted(set(c.upper() for c in re.findall(r"#[0-9a-fA-F]{6}\b", app_resources.read(svg)))):
                if colour not in KIT_COLOURS:
                    check.errors.append(f"{os.path.relpath(svg, check.root)}: {colour} is not a colour of the kit")


app_resources.main(Rules())

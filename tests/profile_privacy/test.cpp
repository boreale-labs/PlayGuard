// Host tests for source/util/profile_privacy.cpp: the names of the play-timer
// profiles out of a report, the same mark for the same profile in every file,
// and the rest of the lines as they were. Every name here is made up.
#include "check.h"
#include "temp_dir.hpp"
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include "util/app_paths.hpp"
#include "util/klog.hpp"
#include "util/log_upload.hpp"
#include "util/outgoing.hpp"
#include "util/paths.hpp"
#include "util/profile_privacy.hpp"
#include "util/profiles.hpp"

using profile_privacy::hide;

static std::string s_journal;

static void to_journal(char level, const char* module, const std::string& text, std::time_t, int)
{
    s_journal += std::string("12:00:00.000 ") + level + " " + module + " " + text + "\n";
}

static profiles::Profile make(const std::string& name, uint16_t minutes, const std::string& file = "")
{
    profiles::Profile p;
    p.name = name;
    p.file = file;
    for (auto& d : p.days) d = minutes;
    return p;
}

static void becomes(const std::string& line, const std::string& clean)
{
    const std::string got = hide(line);
    if (got != clean) std::fprintf(stderr, "  got:  %s\n  want: %s\n", got.c_str(), clean.c_str());
    CHECK(got == clean);
    CHECK(hide(clean) == clean);   // cleaned once more: the same
}

static void same(const std::string& text) { becomes(text, text); }

// The saved profiles are numbered in the order of the list: Emma's week, then School.
static void test_lines()
{
    becomes("12:00:00.000 D profile apply \"School\": console limits read", "12:00:00.000 D profile apply \"<profile-2>\": console limits read");
    becomes("12:00:00.000 I profile \"Emma's week\" put in force", "12:00:00.000 I profile \"<profile-1>\" put in force");
    becomes("12:00:00.000 E profile \"School\" not written: rc 0x1088E", "12:00:00.000 E profile \"<profile-2>\" not written: rc 0x1088E");
    becomes("12:00:00.000 D profile picker: 2 profile(s), in force: \"School\"", "12:00:00.000 D profile picker: 2 profile(s), in force: \"<profile-2>\"");
    same("12:00:00.000 D profile picker: 2 profile(s), in force: none of them");
    becomes("12:00:00.000 I schedule saved: \"School\" from 2026-12-19 to 2027-01-04",
            "12:00:00.000 I schedule saved: \"<profile-2>\" from 2026-12-19 to 2027-01-04");
    becomes("12:00:00.000 W schedule profile \"School\" no longer exists: schedule dropped",
            "12:00:00.000 W schedule profile \"<profile-2>\" no longer exists: schedule dropped");
    becomes("12:00:00.000 I profiles profile 'Emma's week' applied to the play timer",
            "12:00:00.000 I profiles profile '<profile-1>' applied to the play timer");
    becomes("12:00:00.000 E profiles profile 'School' not saved: rename failed", "12:00:00.000 E profiles profile '<profile-2>' not saved: rename failed");
    becomes("12:00:00.000 D profiles delete asked for 'School'", "12:00:00.000 D profiles delete asked for '<profile-2>'");
    becomes("12:00:00.000 D tab today: profile button now 'School'", "12:00:00.000 D tab today: profile button now '<profile-2>'");
    becomes("12:00:00.000 V tab play timer: rerender, 0 unsaved day(s), profile 'Emma's week'",
            "12:00:00.000 V tab play timer: rerender, 0 unsaved day(s), profile '<profile-1>'");
    same("12:00:00.000 V tab play timer: rerender, 2 unsaved day(s), profile ''");

    // An order from Home Assistant.
    becomes("12:00:00.000 D sync order profile=School received, policy ask", "12:00:00.000 D sync order profile=<profile-2> received, policy ask");
    becomes("12:00:00.000 D sync running order profile=Emma's week (kind 9, timer writes true)",
            "12:00:00.000 D sync running order profile=<profile-1> (kind 9, timer writes true)");
    becomes("12:00:00.000 I sync profile=School -> applied (nothing changed)", "12:00:00.000 I sync profile=<profile-2> -> applied (nothing changed)");
    becomes("12:00:00.000 W sync profile=A -> B -> refused: no_such_profile (rc 0x00000000)",
            "12:00:00.000 W sync profile=<profile-3> -> refused: no_such_profile (rc 0x00000000)");
    same("12:00:00.000 I sync limit_mon=90 -> applied");

    // The settings, on one line or several, and a path.
    becomes("  \"schedule_file\": \"School\",\r\n  \"schedule_name\": \"School\",\r\n  \"theme\": \"dark\"",
            "  \"schedule_file\": \"<profile-2>\",\r\n  \"schedule_name\": \"<profile-2>\",\r\n  \"theme\": \"dark\"");
    becomes("{\"schedule_name\":\"The \\\"big\\\" one\",\"schedule_to\":\"2027-01-04\"}", "{\"schedule_name\":\"<profile-4>\",\"schedule_to\":\"2027-01-04\"}");
    same("\"schedule_file\": \"\",\n\"schedule_name\": \"\",\n");
    becomes("12:00:00.000 D data /old/profiles/School.json stays: /new/profiles/School.json already exists",
            "12:00:00.000 D data /old/profiles/<profile-2>.json stays: /new/profiles/<profile-2>.json already exists");

    // A line cut before its closing quote, an indented one, one with a date.
    becomes("12:00:00.000 I profile \"Emma's we", "12:00:00.000 I profile \"<profile-5>");
    becomes("    12:00:00.000 I profile \"School\" put in force", "    12:00:00.000 I profile \"<profile-2>\" put in force");
    becomes("2026-12-22 12:00:00.000 I profile \"School\" put in force", "2026-12-22 12:00:00.000 I profile \"<profile-2>\" put in force");

    // The word elsewhere, and lines of the same modules that name nobody.
    same("School is back: \"School\"\n\n12:00:00.000 I net GET School\n");
    same("12:00:00.000 I schedule limits from before put back\n12:00:00.000 D profiles 2 profiles listed\n"
         "12:00:00.000 W profiles profile not saved: empty name\n12:00:00.000 D profiles tap: save_cell\n");
    same("");
}

// Every line util/profiles.cpp can write, as it writes it.
static void test_own_lines()
{
    klog::install(to_journal, session_log::VERBOSE);
    std::string err;
    CHECK(profiles::save(make("Zoé Holidays", 60), &err));
    CHECK(profiles::save(make("Zoé Summer", 60, "Zoe Holidays"), &err));   // renamed
    CHECK(paths::atomic_write(paths::profiles_dir() + "/Zoe Broken.json", "{"));
    CHECK(paths::atomic_write(paths::profiles_dir() + "/Zoe Later.json", "{\"schema\": 99}"));
    profiles::list();
    CHECK(!profiles::save(make("Zoé Later", 60), &err));
    CHECK(profiles::remove("Zoe Summer"));
    CHECK(!profiles::remove("Zoe Summer"));
    CHECK(profiles::remove("Zoe Broken") && profiles::remove("Zoe Later"));
    // A file that cannot be written: a folder has its name.
    CHECK(paths::ensure_dir(paths::profiles_dir() + "/Zoe Folder.json/x"));
    CHECK(!profiles::save(make("Zoé Folder", 60), &err));
    klog::install(nullptr, 0);

    for (const char* said : { "profile saved: Zoe Holidays", "profile renamed: Zoe Holidays -> Zoe Summer", "profile Zoe Summer.json read",
                              "profile file Zoe Broken.json is damaged", "Zoe Later.json is from a newer", "Zoe Later is from a newer",
                              "profile removed: Zoe Summer", "profile Zoe Summer not removed", "profile Zoe Folder not written" })
        CHECK(s_journal.find(said) != std::string::npos);
    const std::string clean = hide(s_journal);
    CHECK(clean.find("Zo") == std::string::npos);
    CHECK(clean.find("School") == std::string::npos && clean.find("Emma") == std::string::npos);
    CHECK(clean.find("profile <profile-2>.json read") != std::string::npos);
    CHECK(std::count(clean.begin(), clean.end(), '\n') == std::count(s_journal.begin(), s_journal.end(), '\n'));
}

// A report and its files, through the way out the kit's flows take.
static void test_report()
{
    profile_privacy::install();
    std::vector<log_upload::Part> parts = {
        { "diagnostic report", "12:00:00.000 I profile \"École du soir\" put in force\n" },
        { "logs/sessions/session_20261222_101500.txt", "12:00:00.000 I profiles profile saved: Ecole du soir\n12:00:00.000 I sync profile=school -> applied\n" },
        { "config.json", "{\n  \"schedule_name\": \"École du soir\"\n}\n" },
    };
    outgoing::clean(parts);
    const std::string mark = parts[0].content.substr(parts[0].content.find('<'), parts[0].content.find('>') - parts[0].content.find('<') + 1);
    CHECK(mark.starts_with("<profile-") && mark != "<profile-1>" && mark != "<profile-2>");
    CHECK(parts[0].content == "12:00:00.000 I profile \"" + mark + "\" put in force\n");
    CHECK(parts[1].content == "12:00:00.000 I profiles profile saved: " + mark + "\n12:00:00.000 I sync profile=<profile-2> -> applied\n");
    CHECK(parts[2].content == "{\n  \"schedule_name\": \"" + mark + "\"\n}\n");
}

int main()
{
    TempDir tmp("profile_privacy", TempDir::Enter);
    std::string err;
    CHECK(profiles::save(make("School", 60), &err));
    CHECK(profiles::save(make("Emma's week", 90), &err));

    test_lines();
    test_own_lines();
    test_report();
    return CHECK_DONE("profile_privacy tests passed");
}

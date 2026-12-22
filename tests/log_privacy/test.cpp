// Host tests for source/util/log_privacy.cpp: what a log line must not say,
// and the files earlier versions wrote. Every identifier here is made up.
#include "check.h"
#include "temp_dir.hpp"
#include <string>

#include "util/log_privacy.hpp"
#include "util/paths.hpp"
#include "util/privacy.hpp"

using privacy::hide;

static std::string text_of(const std::string& path)
{
    std::string text;
    CHECK(paths::read_file(path, text));
    return text;
}

static void same(const std::string& text)
{
    CHECK(hide(text) == text);
}

int main()
{
    // The serial number, in a backup's name and alone.
    CHECK(hide("W prodinfo atmosphere/automatic_backups/XAW10012345678_PRODINFO.bin could not be read (open failed, errno 5)\n") ==
          "W prodinfo atmosphere/automatic_backups/<serial>_PRODINFO.bin could not be read (open failed, errno 5)\n");
    CHECK(hide("XKW10012345678_PRODINFO_A1B2C3D4.bin") == "<serial>_PRODINFO_A1B2C3D4.bin");
    CHECK(hide("XAW10012345678_BISKEYS.bin and XAW70000000007") == "<serial>_BISKEYS.bin and <serial>");
    CHECK(hide("AB12_PRODINFO.bin") == "<serial>_PRODINFO.bin");   // another form of serial
    CHECK(hide("one\nXAW10012345678\r\nlast") == "one\n<serial>\r\nlast");

    // Nobody's: the blanked serial, the blanked and invalid backups.
    same("XAW00000000000 XAW00000000000_PRODINFO.bin");
    same("BLANK_PRODINFO_01020304.bin INVALID_PRODINFO.bin PRODINFO.bin");

    // The console id, an account's uid, a report's link, on the lines that say them.
    CHECK(hide("V sync console id 0a1b2c3d (nand), former 'deadbeef'") == "V sync console id <id> (nand), former '<id>'");
    CHECK(hide("I id link.conf says '0a1b2c3d', the NAND says 1a2b3c4d") == "I id link.conf says '<id>', the NAND says <id>");
    CHECK(hide("publish for boreale/0a1b2c3d/state") == "publish for boreale/<id>/state");
    CHECK(hide("I tab activity: start account '00112233445566778899aabbccddeeff' -> choice 1") ==
          "I tab activity: start account '<id>' -> choice 1");
    CHECK(hide("gist created: gist.github.com/someone/00112233445566778899aabbccddeeff") ==
          "gist created: gist.github.com/<id>");

    // What a report is for stays: codes, title ids, commits, dates.
    same("sync: the author id cannot be read (rc 0x0001088E)");
    same("now playing 0100000000010000, build 57e91190 of 20261222");
    same("");

    // The files on the card; the one being written is left alone.
    TempDir tmp("log_privacy");
    const std::string reports = tmp.path() + "/reports", crashes = tmp.path() + "/crashes", sessions = tmp.path() + "/sessions";
    const std::string dirty = "=== log ===\nXAW10012345678_PRODINFO.bin\n", clean = "=== log ===\n<serial>_PRODINFO.bin\n";
    const std::string current = "session_20261222_101500.txt";
    for (const std::string& file : { reports + "/report_20261220_101500.txt", crashes + "/crash_20261220_101500.txt",
                                     sessions + "/session_20261220_101500.txt", sessions + "/session_20261220_101500.txt.2",
                                     sessions + "/" + current, sessions + "/notes.txt" })
        CHECK(paths::atomic_write(file, dirty));
    CHECK(paths::atomic_write(sessions + "/session_20261221_101500.txt", "nothing\n"));
    CHECK(log_privacy::clean_logs(reports, crashes, sessions, current) == 4);
    CHECK(text_of(reports + "/report_20261220_101500.txt") == clean);
    CHECK(text_of(crashes + "/crash_20261220_101500.txt") == clean);
    CHECK(text_of(sessions + "/session_20261220_101500.txt") == clean);
    CHECK(text_of(sessions + "/session_20261220_101500.txt.2") == clean);
    CHECK(text_of(sessions + "/session_20261221_101500.txt") == "nothing\n");
    CHECK(text_of(sessions + "/" + current) == dirty);
    CHECK(text_of(sessions + "/notes.txt") == dirty);   // not one of ours
    CHECK(log_privacy::clean_logs(reports, crashes, sessions, current) == 0);
    CHECK(log_privacy::clean_logs(tmp.path() + "/none", tmp.path() + "/none", tmp.path() + "/none", "") == 0);

    return CHECK_DONE("log_privacy tests passed");
}

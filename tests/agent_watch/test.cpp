// Host tests for source/action/agent_watch.cpp: the Boréale agent seen on the
// SD card, then gone from it without PlayGuard removing it (Atmosphère's files
// extracted again, for one), and what the session log says of it.
#include "check.h"
#include "temp_dir.hpp"

#include <aurore.hpp>
#include <cstdio>
#include <string>

#include "action/agent_watch.hpp"
#include "util/modules.hpp"
#include "util/paths.hpp"

using agent_watch::Reading;

static std::string nsp()
{
    return modules::dir(paths::sd_root(), modules::get(modules::Id::Agent)) + "/exefs.nsp";
}

static void put_agent()
{
    const std::string path = nsp();
    for (size_t at = path.find('/', 2); at != std::string::npos; at = path.find('/', at + 1)) paths::ensure_dir(path.substr(0, at));
    REQUIRE(paths::atomic_write(path, "agent", nullptr));
}

static int logged(char level, const std::string& text)
{
    int n = 0;
    for (const std::string& line : aurore::Logger::lines()) n += line[0] == level && line.find(text) != std::string::npos;
    return n;
}

int main()
{
    TempDir tmp("agent_watch", TempDir::Enter);

    // Never installed: nothing to tell, whatever the number of looks.
    for (int i = 0; i < 3; i++) {
        const Reading r = agent_watch::read("", "2026-12-14");
        CHECK(!r.gone && r.seen.empty());
    }
    CHECK(logged('W', "") == 0);
    CHECK(logged('I', "not on the SD card") == 1);

    // Installed: the day it was seen is remembered, and moves on.
    put_agent();
    Reading r = agent_watch::read("", "2026-12-14");
    CHECK(!r.gone && r.seen == "2026-12-14");
    r = agent_watch::read(r.seen, "2026-12-15");
    CHECK(!r.gone && r.seen == "2026-12-15");
    CHECK(logged('I', "is on the SD card") == 1);

    // Gone: told as long as it lasts, with the last day it was there; one
    // warning in the log, not one a minute.
    REQUIRE(std::remove(nsp().c_str()) == 0);
    for (const char* day : { "2026-12-16", "2026-12-16", "2026-12-17", "2026-12-19" }) {
        r = agent_watch::read(r.seen, day);
        CHECK(r.gone && r.seen == "2026-12-15");
    }
    CHECK(logged('W', "") == 1);
    CHECK(logged('W', "last seen there on 2026-12-15") == 1);

    // Back: nothing to tell any more, said once in the log.
    put_agent();
    for (int i = 0; i < 3; i++) {
        r = agent_watch::read(r.seen, "2026-12-20");
        CHECK(!r.gone && r.seen == "2026-12-20");
    }
    CHECK(logged('I', "is back on the SD card") == 1);

    // Removed from PlayGuard (the day forgotten): not gone.
    REQUIRE(std::remove(nsp().c_str()) == 0);
    r = agent_watch::read("", "2026-12-21");
    CHECK(!r.gone && r.seen.empty());
    CHECK(logged('W', "") == 1);

    // Gone again later: another warning.
    put_agent();
    r = agent_watch::read(r.seen, "2026-12-21");
    REQUIRE(std::remove(nsp().c_str()) == 0);
    CHECK(agent_watch::read(r.seen, "2026-12-22").gone);
    CHECK(logged('W', "") == 2);

    return CHECK_DONE("agent_watch");
}

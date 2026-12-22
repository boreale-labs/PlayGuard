// Host tests for source/util/time_server_privacy.cpp: the time servers typed by
// hand out of a report, the built-in pools left as they are. Every name here is
// made up.
#include "check.h"
#include "temp_dir.hpp"
#include <string>
#include <vector>

#include "core/platform.h"
#include "util/log_upload.hpp"
#include "util/outgoing.hpp"
#include "util/paths.hpp"
#include "util/time_server_privacy.hpp"

// util/ntp_servers asks the console's region for its default pool: not used here.
bool platform_region(int*) { return false; }

// A report and its files, through the way out the kit's flows take.
static void test_report()
{
    CHECK(paths::atomic_write(paths::config_file(),
                              "{\"custom_servers\": [\"clock.example.org\", \"fr.pool.ntp.org\", \"nas\"], \"ntp_server\": \"time.example.net\"}"));
    time_server_privacy::install();
    std::vector<log_upload::Part> parts = {
        { "diagnostic report", "12:00:00.000 I tab clock: server fr.pool.ntp.org (europe) -> Clock.Example.Org (custom)\n" },
        { "logs/agent.log", "conf agent.conf read: versions check on, clock check on, ntp time.example.net\nntp clock.example.org: sample in 12 ms\n" },
        { "config.json", "{\n  \"custom_servers\": [\"clock.example.org\"],\n  \"ntp_server\": \"time.example.net\"\n}\n" },
    };
    outgoing::clean(parts);
    CHECK(parts[0].content == "12:00:00.000 I tab clock: server fr.pool.ntp.org (europe) -> <time-1> (custom)\n");
    CHECK(parts[1].content == "conf agent.conf read: versions check on, clock check on, ntp <time-4>\nntp <time-1>: sample in 12 ms\n");
    CHECK(parts[2].content == "{\n  \"custom_servers\": [\"<time-1>\"],\n  \"ntp_server\": \"<time-4>\"\n}\n");
    // Words of one label stay, as the built-in pools do.
    CHECK(outgoing::clean("the nas, pool.ntp.org") == "the nas, pool.ntp.org");
}

// One mark for a server, however often it is written; nothing from a file that says none.
static void test_words()
{
    CHECK(time_server_privacy::words("").empty());
    CHECK(time_server_privacy::words("{\"ntp_server\": \"pool.ntp.org\", \"custom_servers\": 3}").empty());
    const auto w = time_server_privacy::words("{\"custom_servers\": [\"clock.example.org\"], \"ntp_server\": \"clock.example.org\"}");
    CHECK(w.size() == 1 && w[0].mark == "<time-1>");
}

int main()
{
    TempDir tmp("time_server_privacy", TempDir::Enter);
    test_words();
    test_report();
    return CHECK_DONE("time_server_privacy tests passed");
}

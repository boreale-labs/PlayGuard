// Host tests for util/console_reports.hpp: the reports counted for a firmware
// and a console model, the files read as none or unreadable, and the simulated
// answers.
#include "check.h"
#include <cstdlib>
#include <string>

#include "fs.hpp"
#include "temp_dir.hpp"
#include "util/console_reports.hpp"

using console_reports::Answer;
using console_reports::Status;

static std::string file(const std::string& reports, const std::string& head = R"("schema": 1, "open": true)")
{
    return "{" + head + R"(, "reports": [)" + reports + "]}";
}

static std::string one(const char* console, const char* fw, const char* result, const char* tried = "")
{
    return std::string(R"({"author": "someone", "console": ")") + console + R"(", "firmware": ")" + fw + R"(", "result": ")" +
           result + R"(", "tried": ")" + tried + R"(", "later": [1]})";
}

static void test_counts()
{
    const Answer a = console_reports::tally(
        file(one("switch", "24.0.0", "works", "changed") + "," + one("switch", "24.0.0", "works") + "," +
             one("switch", "24.0.0", "works", "something new") + "," + one("switch", "24.0.0", "partly", "changed") + "," +
             one("switch", "24.0.0", "fails") + "," + one("switch2", "24.0.0", "fails") + "," +
             one("switch", "23.0.1", "fails") + "," + one("switch", "24.0.0", "unheard of") + R"(, 7, "text", {})"),
        "switch", "24.0.0");
    CHECK(a.status == Status::Found && a.tally.changed == 1 && a.tally.works == 2 && a.tally.partly == 1 && a.tally.fails == 1);
    CHECK(a.tally.total() == 5);
}

static void test_none()
{
    // The file as published before any answer, none for this firmware, reports
    // not open, and a later version's file: no report.
    for (const std::string& body : { file(""), file(one("switch", "23.0.1", "works")),
                                     file(one("switch", "24.0.0", "works"), R"("schema": 1, "open": false)"),
                                     file(one("switch", "24.0.0", "works"), R"("schema": 2, "open": true)") }) {
        const Answer a = console_reports::tally(body, "switch", "24.0.0");
        CHECK(a.status == Status::None && a.tally.total() == 0);
    }
}

static void test_unreadable()
{
    for (const std::string& bad : { std::string(), std::string("<html>"), std::string("[]"), std::string(R"({"schema": 1})"),
                                    file("").substr(0, 20), std::string(console_reports::MAX_BYTES + 1, ' ') })
        CHECK(console_reports::tally(bad, "switch", "24.0.0").status == Status::Unreadable);
}

static void test_fetch()
{
    TempDir tmp("console_reports", TempDir::Enter);
    fs::write("sim/console-reports.json", file(one("switch", "24.0.0", "works", "changed")));
    setenv("PLAYGUARD_SIM_REPORTS", "sim", 1);
    CHECK(console_reports::fetch("switch", "24.0.0").tally.changed == 1);
    setenv("PLAYGUARD_SIM_REPORTS", "offline", 1);
    CHECK(console_reports::fetch("switch", "24.0.0").status == Status::Offline);
    unsetenv("PLAYGUARD_SIM_REPORTS");
    CHECK(console_reports::fetch("switch", "24.0.0").status == Status::Offline);
}

int main()
{
    test_counts();
    test_none();
    test_unreadable();
    test_fetch();
    return CHECK_DONE("console_reports");
}

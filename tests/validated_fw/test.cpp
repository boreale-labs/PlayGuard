// Host tests for util/validated_fw.hpp: which entry applies, the files read as
// validating nothing, and the simulated answers.
#include "check.h"
#include <cstdlib>
#include <string>

#include "fs.hpp"
#include "temp_dir.hpp"
#include "util/validated_fw.hpp"

using validated_fw::Status;

static std::string file(const std::string& entries, const std::string& head = R"("schema": 1)")
{
    return "{" + head + R"(, "validated": [)" + entries + "]}";
}

static std::string one(const char* console, const char* fw, const char* min_app)
{
    return std::string(R"({"console": ")") + console + R"(", "firmware": ")" + fw + R"(", "min_app": ")" + min_app +
           R"(", "later": [1]})";
}

static Status ask(const std::string& body, const std::string& app = "1.5.0")
{
    return validated_fw::listed(body, "switch", "24.0.0", app);
}

static void test_listed()
{
    const std::string entry = one("switch", "24.0.0", "1.5.0");
    CHECK(ask(file(entry)) == Status::Validated);
    CHECK(ask(file(entry), "1.6.0") == Status::Validated);
    CHECK(ask(file(entry), "1.4.9") == Status::AppTooOld);
    CHECK(ask(file(entry), "1.5.0-dev") == Status::AppTooOld);
    // Another console or firmware, never a range.
    CHECK(ask(file(one("switch2", "24.0.0", "1.5.0"))) == Status::NotListed);
    CHECK(ask(file(one("switch", "24.0.1", "1.5.0"))) == Status::NotListed);
    CHECK(ask(file("")) == Status::NotListed);
    // Entries and keys not understood are skipped.
    CHECK(ask(file(R"(7, {"console": "switch"}, )" + one("switch", "24.0.0", "soon") + ", " + entry,
                   R"("schema": 1, "later": {})")) == Status::Validated);
    CHECK(ask(file(one("switch", "24.0.0", "soon"))) == Status::NotListed);
}

static void test_in_doubt()
{
    const std::string entry = one("switch", "24.0.0", "1.5.0");
    CHECK(ask(file(entry, R"("schema": 2)")) == Status::NotListed);
    for (const std::string& bad : { std::string(), std::string("<html>"), std::string("[]"), file(entry).substr(0, 30),
                                    file(entry, R"("other": 1)"), file(entry, R"("schema": "1")"), file(entry, R"("schema": 0)"),
                                    std::string(R"({"schema": 1})"), std::string(validated_fw::MAX_BYTES + 1, ' ') })
        CHECK(ask(bad) == Status::Unreadable);
}

static void test_fetch()
{
    TempDir tmp("validated_fw", TempDir::Enter);
    fs::write("sim/validated-firmware.json", file(one("switch", "24.0.0", "1.5.0")));
    setenv("PLAYGUARD_SIM_REPORTS", "sim", 1);
    CHECK(validated_fw::fetch("switch", "24.0.0", "1.5.0") == Status::Validated);
    // Withdrawn: nothing is kept of the answer before.
    fs::write("sim/validated-firmware.json", file(""));
    CHECK(validated_fw::fetch("switch", "24.0.0", "1.5.0") == Status::NotListed);
    setenv("PLAYGUARD_SIM_REPORTS", "offline", 1);
    CHECK(validated_fw::fetch("switch", "24.0.0", "1.5.0") == Status::Offline);
    unsetenv("PLAYGUARD_SIM_REPORTS");
    CHECK(validated_fw::fetch("switch", "24.0.0", "1.5.0") == Status::Offline);
}

int main()
{
    test_listed();
    test_in_doubt();
    test_fetch();
    return CHECK_DONE("validated_fw");
}

// Host tests for source/util/hen_plugin.cpp: the agent's kaiHEN plugin put on
// the SD card, updated and removed.
#include "check.h"
#include "temp_dir.hpp"

#include <string>

#include "util/hen_plugin.hpp"
#include "util/paths.hpp"

static std::string read(const std::string& path)
{
    std::string out;
    return paths::read_file(path, out) ? out : std::string("(none)");
}

static void carry(const std::string& nso, const std::string& toolbox = "{}")
{
    REQUIRE(paths::ensure_dir("carried"));
    REQUIRE(paths::atomic_write("carried/boreale-link.nso", nso, nullptr));
    REQUIRE(paths::atomic_write("carried/toolbox.json", toolbox, nullptr));
}

int main()
{
    TempDir     tmp("hen_plugin", TempDir::Enter);
    std::string error;
    const std::string name = hen_plugin::AGENT;
    const std::string folder = hen_plugin::dir("sd", name);
    CHECK(folder == "sd/kaihen/plugins/boreale-link");

    // Nothing carried, nothing on the card.
    CHECK(!hen_plugin::bundled("carried", name).present);
    CHECK(!hen_plugin::state("sd", name).installed);
    CHECK(!hen_plugin::install("sd", name, hen_plugin::bundled("carried", name), &error));

    carry("first", "{\"auto_start\": false}");
    const hen_plugin::Bundle first = hen_plugin::bundled("carried", name);
    CHECK(first.present);
    CHECK(hen_plugin::install("sd", name, first, &error));
    CHECK(read(folder + "/boreale-link.nso") == "first");
    CHECK(read(folder + "/toolbox.json") == "{\"auto_start\": false}");
    CHECK(paths::file_exists(folder + "/flags/manual.flag"));   // never started by kaiHEN
    hen_plugin::State s = hen_plugin::state("sd", name);
    CHECK(s.installed && !hen_plugin::differs(s, first));

    carry("second");
    const hen_plugin::Bundle second = hen_plugin::bundled("carried", name);
    CHECK(hen_plugin::differs(s, second));
    // A carried copy that changed since it was read is not installed.
    CHECK(!hen_plugin::install("sd", name, first, &error));
    CHECK(read(folder + "/boreale-link.nso") == "first");
    CHECK(hen_plugin::install("sd", name, second, &error));
    CHECK(read(folder + "/boreale-link.nso") == "second");
    CHECK(!paths::file_exists(folder + "/" + hen_plugin::LICENSES));
    // The notices of its cards go with a copy that carries them.
    CHECK(paths::atomic_write(std::string("carried/") + hen_plugin::LICENSES, "MIT, made up"));
    CHECK(hen_plugin::install("sd", name, second, &error));
    CHECK(read(folder + "/" + hen_plugin::LICENSES) == "MIT, made up");

    CHECK(hen_plugin::remove("sd", name, &error));
    CHECK(!hen_plugin::state("sd", name).installed);
    CHECK(paths::file_exists("carried/boreale-link.nso"));
    return CHECK_DONE("hen_plugin");
}

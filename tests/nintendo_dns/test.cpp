// Host tests for source/action/nintendo_dns.cpp: which of Nintendo's servers
// the SD card's DNS.mitm setup sends elsewhere. The answer is read once a
// run (Atmosphère reads it once), so each scenario runs in a child process
// with its own SD card folder: no hosts file, a hosts file blocking the
// parental-control server, one blocking the time server only, DNS.mitm turned
// off in system_settings.ini, the emuMMC's own file by its id, and the report.
#include "check.h"
#include "temp_dir.hpp"

#include <aurore.hpp>
#include <cstdlib>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

#include "action/nintendo_dns.hpp"
#include "util/dns_hosts.hpp"
#include "util/paths.hpp"

static void put(const std::string& relative, const std::string& text)
{
    const std::string path = paths::sd_root() + "/" + relative;
    const size_t slash = path.rfind('/');
    // ensure_dir makes one level: walk the parts.
    for (size_t at = path.find('/', 2); at != std::string::npos && at <= slash; at = path.find('/', at + 1))
        paths::ensure_dir(path.substr(0, at));
    REQUIRE(paths::atomic_write(path, text, nullptr));
}

static void scenario_none()
{
    paths::set_nand("sysmmc");
    CHECK(!nintendo_dns::pctl_blocked());
    CHECK(!nintendo_dns::time_blocked());
    CHECK(!nintendo_dns::redirected("example.org"));
    const std::string r = nintendo_dns::report();
    CHECK(!r.empty());
    nintendo_dns::at_start();
}

static void scenario_pctl()
{
    paths::set_nand("sysmmc");
    put("atmosphere/hosts/sysmmc.txt", "# block\n127.0.0.1 api-%.pctl.srv.nintendo.net\n");
    CHECK(nintendo_dns::pctl_blocked());
    CHECK(!nintendo_dns::time_blocked());
    CHECK(!nintendo_dns::redirected("example.org"));
    CHECK(nintendo_dns::redirected(dns_hosts::PCTL_HOST));
}

static void scenario_time_only()
{
    paths::set_nand("sysmmc");
    put("atmosphere/hosts/sysmmc.txt", "127.0.0.1 ctest.cdn.nintendo.net\n127.0.0.1 aauth-%.ndas.srv.nintendo.net\n");
    CHECK(nintendo_dns::time_blocked());
    CHECK(!nintendo_dns::pctl_blocked());
}

static void scenario_mitm_off()
{
    paths::set_nand("sysmmc");
    put("atmosphere/hosts/sysmmc.txt", "127.0.0.1 *nintendo*\n");
    put("atmosphere/config/system_settings.ini", "[atmosphere]\nenable_dns_mitm = u8!0x0\n");
    CHECK(!nintendo_dns::pctl_blocked());
    CHECK(!nintendo_dns::time_blocked());
}

static void scenario_emummc_id()
{
    paths::set_nand("emummc");
    put("emuMMC/emummc.ini", "[emummc]\nenabled = 1\nid = 0x0002\n");
    put("atmosphere/hosts/emummc_0002.txt", "127.0.0.1 *nintendo*\n");
    // The sysMMC's file is not the one read here.
    put("atmosphere/hosts/emummc.txt", "# nothing\n");
    CHECK(nintendo_dns::pctl_blocked());
    CHECK(nintendo_dns::time_blocked());
}

static void scenario_emummc_raw_id()
{
    // A raw partition emuMMC: id 0x31574152 ("RAW1"), read in full.
    paths::set_nand("emummc");
    put("emuMMC/emummc.ini", "[emummc]\nenabled = 1\nid = 0x31574152\n");
    put("atmosphere/hosts/emummc_31574152.txt", "127.0.0.1 *nintendo*\n");
    put("atmosphere/hosts/emummc.txt", "# nothing\n");
    CHECK(nintendo_dns::pctl_blocked());
}

static void scenario_report_with_log()
{
    paths::set_nand("sysmmc");
    put("atmosphere/hosts/sysmmc.txt", "127.0.0.1 api-%.pctl.srv.nintendo.net\n");
    put("atmosphere/logs/dns_mitm_startup.log", "line one\nredirecting api-%.pctl.srv.nintendo.net\n");
    const std::string r = nintendo_dns::report();
    CHECK(r.find("redirecting api-") != std::string::npos);
}

// How many lines of `level` hold `text`.
static int logged(char level, const std::string& text)
{
    int n = 0;
    for (const std::string& line : aurore::Logger::lines()) n += line[0] == level && line.find(text) != std::string::npos;
    return n;
}

static void scenario_said_once()
{
    // Today asks every 5 s: a redirection the owner chose is said once a run
    // and for each server, as information; the rest is in Verbose.
    paths::set_nand("sysmmc");
    put("atmosphere/hosts/sysmmc.txt", "127.0.0.1 *nintendo*\n");
    for (int i = 0; i < 50; i++) CHECK(nintendo_dns::pctl_blocked() && nintendo_dns::time_blocked());
    CHECK(logged('W', "is redirected") == 0);
    CHECK(logged('I', "is redirected") == 2);
    CHECK(logged('I', std::string(dns_hosts::PCTL_HOST) + " is redirected by atmosphere/hosts/sysmmc.txt") == 1);
    CHECK(logged('I', std::string(dns_hosts::TIME_HOST) + " is redirected by atmosphere/hosts/sysmmc.txt") == 1);
    CHECK(logged('V', "is redirected (asked 50 times)") == 2);
    // A server left alone says nothing.
    CHECK(!nintendo_dns::redirected("example.org"));
    CHECK(logged('I', "example.org") == 0);
}

static void scenario_unknown_nand()
{
    // Neither SysMMC nor emuMMC (no Atmosphère seen): no hosts file is tried.
    paths::set_nand("other");
    put("atmosphere/hosts/sysmmc.txt", "127.0.0.1 *nintendo*\n");
    CHECK(!nintendo_dns::pctl_blocked());
}

// Runs `scenario` in a child, in a fresh folder: the cached read is per process.
static void run(const char* name, void (*scenario)())
{
    fflush(stdout);
    fflush(stderr);
    const pid_t pid = fork();
    REQUIRE(pid >= 0);
    if (pid == 0) {
        TempDir tmp(name, TempDir::Enter);
        scenario();
        _exit(*check_failures_() == 0 ? 0 : 1);
    }
    int status = 0;
    REQUIRE(waitpid(pid, &status, 0) == pid);
    if (!CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 0)) fprintf(stderr, "  in scenario %s\n", name);
}

int main()
{
    run("none", scenario_none);
    run("pctl", scenario_pctl);
    run("time", scenario_time_only);
    run("mitm_off", scenario_mitm_off);
    run("emummc", scenario_emummc_id);
    run("emummc raw id", scenario_emummc_raw_id);
    run("report", scenario_report_with_log);
    run("said once", scenario_said_once);
    run("other", scenario_unknown_nand);
    return CHECK_DONE("nintendo_dns");
}

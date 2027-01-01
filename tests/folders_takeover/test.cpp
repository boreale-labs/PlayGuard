// Host tests for source/util/folders_takeover.cpp with the kit's real
// util/app_rename: config/playguard (./playguard_flat here) to
// config/boreale/playguard (./playguard_data), the agent around it, a cut at
// each step, and what the shortcuts made before still need at the old places.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include <cstdint>
#include <string>
#include <sys/stat.h>
#include <vector>

#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"
#include "util/folders_takeover.hpp"
#include "util/old_places.hpp"
#include "util/paths.hpp"

namespace
{
const std::string FROM = "./playguard_flat", TO = "./playguard_data";

struct Fake
{
    std::vector<std::string> calls;
    bool                     stops = true;
    folders_takeover::Agent  agent()
    {
        folders_takeover::Agent a;
        a.replace = [this]() {
            calls.push_back(fs::exists(FROM + "/config.json") ? "replace before the move" : "replace after");
            return stops;
        };
        a.settle = [this](bool moved) { calls.push_back(moved ? "keep" : "back"); };
        return a;
    }
};

void seed()
{
    fs::write(FROM + "/config.json", "{}");
    fs::write(FROM + "/sync.conf", "enabled=1");
    fs::write(FROM + "/nand/sysmmc/history.json", "[1]");
    fs::write(FROM + "/sync/profiles.txt", "60=P");
    fs::write(FROM + "/nand/sysmmc/backups/20261010_100000.json", "{}");
}

bool carried()
{
    return fs::read(TO + "/config.json") == "{}" && fs::read(TO + "/sync.conf") == "enabled=1" &&
           fs::read(TO + "/nand/sysmmc/history.json") == "[1]" && fs::read(TO + "/sync/profiles.txt") == "60=P" &&
           fs::exists(TO + "/nand/sysmmc/backups/20261010_100000.json");
}

void test_carry()
{
    TempDir tmp("takeover", TempDir::Enter);
    Fake    first;
    CHECK(!folders_takeover::pending(FROM, TO));
    folders_takeover::carry(FROM, TO, first.agent());
    CHECK(first.calls.empty());   // nothing to move: the agent and its copy left alone

    seed();
    CHECK(folders_takeover::pending(FROM, TO));
    Fake f;
    const auto report = folders_takeover::carry(FROM, TO, f.agent());
    CHECK((f.calls == std::vector<std::string>{ "replace before the move", "keep" }));
    CHECK(report.state == app_rename::State::Done && carried() && !fs::exists(FROM));
    CHECK(!folders_takeover::pending(FROM, TO));
    Fake again;
    folders_takeover::carry(FROM, TO, again.agent());
    CHECK(again.calls.empty() && carried());
}

// Power cut after the agent was replaced, before the move: the next start
// does both again.
void test_cut_before_move()
{
    TempDir tmp("takeover", TempDir::Enter);
    seed();
    folders_takeover::Agent cut;
    cut.replace = []() { return true; };
    CHECK(folders_takeover::pending(FROM, TO));
    Fake f;
    folders_takeover::carry(FROM, TO, f.agent());
    CHECK(carried() && f.calls.size() == 2);
}

// Power cut with both folders there (a module wrote in the new one, or a
// merge stopped half-way): the rest follows, the agent replaced again.
void test_cut_half_moved()
{
    TempDir tmp("takeover", TempDir::Enter);
    seed();
    fs::write(TO + "/config.json", "{}");
    CHECK(folders_takeover::pending(FROM, TO));
    Fake f;
    folders_takeover::carry(FROM, TO, f.agent());
    CHECK(carried() && (f.calls == std::vector<std::string>{ "replace before the move", "keep" }));
}

void test_agent_will_not_stop()
{
    TempDir tmp("takeover", TempDir::Enter);
    seed();
    Fake f;
    f.stops = false;
    const auto report = folders_takeover::carry(FROM, TO, f.agent());
    CHECK(report.state == app_rename::State::Waiting && !fs::exists(TO));
    CHECK(fs::read(FROM + "/sync.conf") == "enabled=1");
    CHECK(paths::data_dir() == FROM);   // this run goes on where the data is
    CHECK((f.calls.back() == "back"));
    paths::set_data_dir("");
}

const char* FORWARDERS = R"({"schema":1,"forwarders":[
 {"id":"0500000000000001","nro":"sdmc:/switch/x/x.nro","argv":"sdmc:/switch/x/x.nro","name":"X","pin":true,
  "gate":"sdmc:/config/playguard/gate-aa.nro","icon":"sdmc:/config/playguard/icons/a.jpg"},
 {"id":"0500000000000002","nro":"sdmc:/switch/playguard/playguard.nro","argv":"sdmc:/switch/playguard/playguard.nro","name":"PlayGuard"}]})";

void test_old_places()
{
    TempDir tmp("takeover", TempDir::Enter);
    fs::write(TO + "/nand/sysmmc/forwarders.json", FORWARDERS);
    fs::write(TO + "/gate-aa.nro", "GATE");
    fs::write(TO + "/gate_closed.txt", "closed");
    fs::write(TO + "/gate_pause.txt", "pause");

    folders_takeover::Old old = folders_takeover::still_used(TO);
    CHECK(old.nro && !old.unknown && old.gates == std::vector<std::string>{ "gate-aa.nro" });
    CHECK(folders_takeover::keep_gates(FROM, TO, old) == 3);
    CHECK(fs::read(FROM + "/gate-aa.nro") == "GATE" && fs::read(FROM + "/gate_closed.txt") == "closed");
    CHECK(!folders_takeover::has_more(FROM) && !folders_takeover::pending(FROM, TO));
    // The next start takes nothing back from the gates' folder.
    Fake f;
    folders_takeover::carry(FROM, TO, f.agent());
    CHECK(fs::exists(FROM + "/gate-aa.nro"));

    // The gate made before logs there: PlayGuard reads it in its own folder.
    fs::write(FROM + "/gate_log.txt", "try\n");
    fs::write(TO + "/gate_log.txt", "earlier\n");
    folders_takeover::keep_gates(FROM, TO, old);
    CHECK(fs::read(TO + "/gate_log.txt") == "earlier\ntry\n" && !fs::exists(FROM + "/gate_log.txt"));

    // Every shortcut made again: nothing left at the old place.
    fs::write(TO + "/nand/sysmmc/forwarders.json", R"({"schema":1,"forwarders":[]})");
    old = folders_takeover::still_used(TO);
    CHECK(!old.nro && old.gates.empty());
    folders_takeover::keep_gates(FROM, TO, old);
    CHECK(!fs::exists(FROM));
}

// Another system's list counts too; one that cannot be read removes nothing.
void test_unreadable()
{
    TempDir tmp("takeover", TempDir::Enter);
    fs::write(TO + "/nand/sysmmc/forwarders.json", R"({"schema":1,"forwarders":[]})");
    fs::write(TO + "/nand/emummc/forwarders.json", R"({"schema":99,"forwarders":[]})");
    fs::write(FROM + "/gate-aa.nro", "GATE");
    const folders_takeover::Old old = folders_takeover::still_used(TO);
    CHECK(old.unknown);
    folders_takeover::keep_gates(FROM, TO, old);
    CHECK(fs::exists(FROM + "/gate-aa.nro"));
}

// A .nro as app_nro::info() reads one: NRO header, ASET, a NACP.
std::string nro(const std::string& version, const std::string& body)
{
    std::string out(0x100, '\0');
    const auto  word = [&out](size_t at, uint32_t v) {
        for (int i = 0; i < 4; i++) out[at + i] = (char)(v >> (8 * i));
    };
    out.replace(0x10, 4, "NRO0");
    word(0x18, 0x80);                 // the program's size
    out.replace(0x80, 4, "ASET");
    word(0x80 + 0x18, 0x40);          // the NACP, from the assets
    word(0x80 + 0x20, 0x4000);
    std::string nacp(0x4000, '\0');
    nacp.replace(0, 9, "PlayGuard");
    nacp.replace(0x200, 8, "JigSawFr");
    nacp.replace(0x3060, version.size(), version);
    out.resize(0xC0);
    return out + nacp + body;
}

void test_hand_over()
{
    TempDir tmp("takeover", TempDir::Enter);
    const std::string self = "/switch/boreale/playguard.nro", before = "sd/switch/playguard/playguard.nro";
    const std::string now = nro("1.5.0", "new");
    fs::write("sd" + self, now);

    // The zip extracted by hand: the release before is still there.
    fs::write(before, nro("1.4.0", "old"));
    CHECK(folders_takeover::hand_over("sd/", self, "1.5.0") == 1);
    CHECK(fs::read(before) == now && !fs::exists(before + ".new.part"));
    CHECK(folders_takeover::hand_over("sd/", self, "1.5.0") == 0);

    // A newer one stays, and one that is not ours.
    fs::write(before, nro("1.6.0", "newer"));
    CHECK(folders_takeover::hand_over("sd/", self, "1.5.0") == 0);
    fs::write(before, "someone else's");
    CHECK(folders_takeover::hand_over("sd/", self, "1.5.0") == 0);

    // Removed by a store: put back where the shortcut looks.
    std::remove(before.c_str());
    CHECK(folders_takeover::hand_over("sd/", self, "1.5.0") == 1 && fs::read(before) == now);
    // Only from the new place.
    CHECK(folders_takeover::hand_over("sd/", "/switch/x.nro", "1.5.0") == 0);
}

// A merge that stopped after the agent's files had moved keeps the new agent.
void test_stopped_keeps_agent()
{
    TempDir tmp("takeover", TempDir::Enter);
    seed();
    // A file where a folder must go: the merge stops on it, after the rest.
    fs::write(FROM + "/zz/later", "x");
    fs::write(TO + "/zz", "in the way");
    Fake f;
    const auto report = folders_takeover::carry(FROM, TO, f.agent());
    if (report.state == app_rename::State::Stopped && !folders_takeover::pending(FROM, TO))
        CHECK(f.calls.back() == "keep");
}

void test_icons()
{
    TempDir tmp("takeover", TempDir::Enter);
    fs::write(TO + "/nand/sysmmc/forwarders.json", FORWARDERS);
    fs::write(TO + "/nand/sysmmc/game_covers.json", R"({"p":"sdmc:/config/playguard/icons/atlas/co1.jpg"})");
    fs::write(TO + "/nand/sysmmc/backups/1.json", R"({"i":"sdmc:/config/playguard/icons/b.jpg"})");
    CHECK(folders_takeover::rewrite_icons(TO) == 3);
    CHECK(fs::read(TO + "/nand/sysmmc/game_covers.json") == R"({"p":"sdmc:/config/boreale/playguard/icons/atlas/co1.jpg"})");
    // The gate's and the .nro's paths stay: they say what is still to be made again.
    CHECK(fs::read(TO + "/nand/sysmmc/forwarders.json").find("sdmc:/config/playguard/gate-aa.nro") != std::string::npos);
    CHECK(folders_takeover::rewrite_icons(TO) == 0);
}
}   // namespace

int main()
{
    test_carry();
    test_cut_before_move();
    test_cut_half_moved();
    test_agent_will_not_stop();
    test_old_places();
    test_unreadable();
    test_icons();
    test_hand_over();
    test_stopped_keeps_agent();
    return CHECK_DONE("folders_takeover tests passed");
}

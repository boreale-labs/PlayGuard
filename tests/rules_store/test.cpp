// Host tests for source/util/rules_store.cpp: nand/<system>/rules.json on the
// SD card, read and written whole. No file reads as no rules; a written file
// reads back; a write keeps the keys this version does not know; a file from a
// newer schema is never written over; an unusable file reads as absent.
#include "check.h"
#include "temp_dir.hpp"

#include <string>

#include "util/paths.hpp"
#include "util/rules_store.hpp"

static rules_file::Rules sample()
{
    rules_file::Rules r;
    r.valid = true;
    r.active = true;
    for (int i = 0; i < 7; i++) r.nominal[i] = (uint16_t)(30 + i);
    r.week_budget_min = 240;
    return r;
}

static void test_path()
{
    CHECK(rules_store::file() == paths::nand_dir() + "/rules.json");
}

static void test_missing()
{
    TempDir tmp("rules_store_missing", TempDir::Enter);
    const rules_file::Rules r = rules_store::load();
    CHECK(!r.valid && !r.newer);
}

static void test_round_trip()
{
    TempDir tmp("rules_store_rt", TempDir::Enter);
    std::string err;
    CHECK(rules_store::save(sample(), &err));
    CHECK(err.empty());
    const rules_file::Rules r = rules_store::load();
    CHECK(r.valid && !r.newer && r.active);
    CHECK(r.nominal[0] == 30 && r.nominal[6] == 36 && r.week_budget_min == 240);
    // Written again over itself: the same rules.
    CHECK(rules_store::save(r, &err));
    CHECK(rules_store::load().week_budget_min == 240);
}

static void test_keeps_unknown_keys()
{
    TempDir tmp("rules_store_keep", TempDir::Enter);
    CHECK(paths::ensure_dir(paths::nand_dir()));
    CHECK(paths::atomic_write(rules_store::file(),
        R"({"schema":1,"nominal":[1,1,1,1,1,1,1],"future_key":{"a":[1,2]}})", nullptr));
    rules_file::Rules r = rules_store::load();
    CHECK(r.valid);
    r.week_budget_min = 90;
    CHECK(rules_store::save(r));
    std::string text;
    CHECK(paths::read_file(rules_store::file(), text));
    CHECK(text.find("future_key") != std::string::npos);
    CHECK(rules_store::load().week_budget_min == 90);
}

static void test_newer_never_overwritten()
{
    TempDir tmp("rules_store_newer", TempDir::Enter);
    CHECK(paths::ensure_dir(paths::nand_dir()));
    const std::string newer = R"({"schema":99,"nominal":[1,1,1,1,1,1,1]})";
    CHECK(paths::atomic_write(rules_store::file(), newer, nullptr));
    rules_file::Rules r = rules_store::load();
    CHECK(!r.valid && r.newer);
    std::string err;
    CHECK(!rules_store::save(r, &err));
    CHECK(!err.empty());
    std::string text;
    CHECK(paths::read_file(rules_store::file(), text));
    CHECK(text == newer);
}

// The days PlayGuard lowered for a rule: written as the agent records its own
// (sync_rules), read back only while the console still holds that limit.
static void test_state()
{
    TempDir tmp("rules_store_state", TempDir::Enter);
    CHECK(rules_store::state_file() == paths::nand_dir() + "/sync/rules_state.txt");
    rules_file::Rules r = sample();   // 30..36
    r.nominal[6] = 1440;
    uint16_t week[7] = { 30, 31, 10, 33, 34, 35, 65535 };
    CHECK(rules_store::lowered(week) == 0);
    std::string err;
    CHECK(rules_store::record_held(r, week, 0x7F, &err));
    CHECK(rules_store::lowered(week) == 0x04);
    week[2] = 11;   // changed since by someone else
    CHECK(rules_store::lowered(week) == 0);
    // Only the days given are settled, and a day with no limit can be lowered too.
    week[2] = 32;
    week[6] = 50;
    CHECK(rules_store::record_held(r, week, 0x40));
    week[2] = 10;
    CHECK(rules_store::lowered(week) == 0x44);
    // Back at the parent's week: the day is no longer the rules'.
    week[2] = 32;
    week[6] = 1440;
    CHECK(rules_store::record_held(r, week, 0x7F));
    week[2] = 10;
    week[6] = 50;
    CHECK(rules_store::lowered(week) == 0);
    // A newer version's record is left alone.
    const std::string newer = "schema=99\nx=1\n";
    CHECK(paths::atomic_write(rules_store::state_file(), newer, nullptr));
    CHECK(!rules_store::record_held(r, week, 0x7F, &err) && !err.empty());
    std::string text;
    CHECK(paths::read_file(rules_store::state_file(), text) && text == newer);
}

static void test_unusable()
{
    TempDir tmp("rules_store_bad", TempDir::Enter);
    CHECK(paths::ensure_dir(paths::nand_dir()));
    for (const char* bad : {"", "not json", "{}", R"({"schema":1,"nominal":[1,2,3]})", R"({"schema":0,"nominal":[1,1,1,1,1,1,1]})"}) {
        CHECK(paths::atomic_write(rules_store::file(), bad, nullptr));
        CHECK(!rules_store::load().valid);
    }
}

int main()
{
    test_path();
    test_missing();
    test_round_trip();
    test_keeps_unknown_keys();
    test_newer_never_overwritten();
    test_state();
    test_unusable();
    return CHECK_DONE("rules_store");
}

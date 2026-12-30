// Host tests for source/util/group_store.cpp: nand/<system>/group.json on the
// SD card. No file reads as no group; a written file reads back; a write keeps
// the keys this version does not know; a file of a newer schema is never
// written over; with no member left the file is removed; rules.json stays on
// while a link is asked for or made.
#include "check.h"
#include "temp_dir.hpp"

#include <string>

#include "util/group_store.hpp"
#include "util/paths.hpp"

static const char* SELF = "0a0a0a0a";
static const char* OTHER = "1a2b3c4d";

static void put(const std::string& text)
{
    CHECK(paths::ensure_dir(paths::nand_dir()));
    CHECK(paths::atomic_write(group_store::file(), text));
}

static void test_paths()
{
    CHECK(group_store::file() == paths::nand_dir() + "/group.json");
    CHECK(group_store::view_file() == paths::nand_dir() + "/sync/group_view.json");
    CHECK(group_store::common_file() == paths::nand_dir() + "/sync/common.json");
}

static void test_missing()
{
    TempDir tmp("group_store_missing", TempDir::Enter);
    const group_store::Loaded l = group_store::load();
    CHECK(!l.group.valid && !l.group.newer && l.raw.empty());
    CHECK(!group_store::holds_rules());
    CHECK(group_store::view_text().empty() && group_store::common_text().empty());
}

static void test_round_trip()
{
    TempDir tmp("group_store_rt", TempDir::Enter);
    group_store::Loaded l = group_store::load();
    CHECK(sync_group_ask(&l.group, SELF, OTHER, "7f3a9c21"));
    std::string err;
    CHECK(group_store::save(l, &err) && err.empty());
    group_store::Loaded back = group_store::load();
    CHECK(back.group.valid && std::string(back.group.id) == "7f3a9c21" && back.group.n_members == 1);
    CHECK(back.group.members[0].state == SyncMember_Asked);
    CHECK(group_store::holds_rules());   // asked: the rules are kept on for the answer
    CHECK(sync_group_set_reserved(&back.group, 60) && sync_group_set_offline_cap(&back.group, 30));
    CHECK(group_store::save(back, &err));
    back = group_store::load();
    CHECK(back.group.reserved_min == 60 && sync_group_offline_cap(&back.group) == 30 && back.group.rev == 2);
}

static void test_unknown_keys_kept()
{
    TempDir tmp("group_store_unknown", TempDir::Enter);
    put(R"({"schema":1,"id":"7f3a9c21","rev":4,"quota_min":120,"later":{"a":1},"members":[{"id":"1a2b3c4d","state":"linked","since":"x"}]})");
    group_store::Loaded l = group_store::load();
    CHECK(l.group.valid && l.group.id[0]);
    CHECK(sync_group_set_offline_cap(&l.group, 30));
    CHECK(group_store::save(l));
    std::string text;
    CHECK(paths::read_file(group_store::file(), text));
    CHECK(text.find("\"later\"") != std::string::npos && text.find("\"since\"") != std::string::npos);
    CHECK(text.find("\"offline_cap_min\":30") != std::string::npos);
    CHECK(text.find("quota_min") == std::string::npos);   // no longer a setting of the group
}

static void test_newer_left_alone()
{
    TempDir tmp("group_store_newer", TempDir::Enter);
    const std::string newer = R"({"schema":9,"id":"7f3a9c21","members":[{"id":"1a2b3c4d","state":"linked"}]})";
    put(newer);
    group_store::Loaded l = group_store::load();
    CHECK(!l.group.valid && l.group.newer);
    CHECK(!group_store::holds_rules());
    std::string err;
    CHECK(!group_store::save(l, &err) && !err.empty());
    std::string text;
    CHECK(paths::read_file(group_store::file(), text) && text == newer);
}

static void test_unreadable_is_absent()
{
    TempDir tmp("group_store_bad", TempDir::Enter);
    put("not json at all");
    group_store::Loaded l = group_store::load();
    CHECK(!l.group.valid && !l.group.newer);
    // Written anew over it.
    CHECK(sync_group_ask(&l.group, SELF, OTHER, "7f3a9c21"));
    CHECK(group_store::save(l));
    CHECK(group_store::load().group.valid);
}

static void test_empty_removes()
{
    TempDir tmp("group_store_empty", TempDir::Enter);
    put(R"({"schema":1,"id":"7f3a9c21","members":[{"id":"1a2b3c4d","state":"left"}]})");
    group_store::Loaded l = group_store::load();
    CHECK(l.group.valid && !group_store::holds_rules());   // only a console left: nothing to hold
    l.group.n_members = 0;
    CHECK(group_store::save(l));
    std::string text;
    CHECK(!paths::read_file(group_store::file(), text));
}

int main()
{
    test_paths();
    test_missing();
    test_round_trip();
    test_unknown_keys_kept();
    test_newer_left_alone();
    test_unreadable_is_absent();
    test_empty_removes();
    return CHECK_DONE("group_store");
}

// Host tests for source/util/people_store.cpp: nand/<system>/people.json on
// the SD card, rewritten over its own text, and what goes with an unlink.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include <string>

#include "check.h"
#include "temp_dir.hpp"
#include "util/paths.hpp"
#include "util/people_store.hpp"

namespace
{
const char* A = "0a0a0a0a";
const char* B = "0b0b0b0b";
const std::string U1(32, '1'), U2(32, '2');

void test_round_trip_and_prune()
{
    TempDir tmp("people_store", TempDir::Enter);
    people_store::Loaded l = people_store::load();
    CHECK(!l.people.valid && l.raw.empty());
    CHECK(sync_people_put(&l.people, "p1", "Léa", A, U1.c_str()) && sync_people_put(&l.people, "p1", "Léa", B, U2.c_str()));
    sync_people_stamp(&l.people, "7f3a9c21", A);
    std::string err;
    CHECK(people_store::save(l, &err) && err.empty());
    l = people_store::load();
    CHECK(l.people.valid && l.people.rev == 1 && l.people.n_accounts == 2);

    SyncGroup g;
    sync_group_clear(&g);
    CHECK(sync_group_ask(&g, A, B, "7f3a9c21") && sync_group_leave(&g, A, B));
    people_store::prune(g);   // B unlinked
    l = people_store::load();
    CHECK(l.people.n_accounts == 1 && l.people.rev == 1);

    SyncGroup none;
    sync_group_clear(&none);
    people_store::prune(none);   // no group left
    CHECK(people_store::load().raw.empty());
}

void test_newer_left_alone()
{
    TempDir tmp("people_store_newer", TempDir::Enter);
    const std::string newer = "{\"schema\":2,\"people\":[]}";
    CHECK(paths::ensure_dir(paths::nand_dir()) && paths::atomic_write(people_store::file(), newer));
    people_store::Loaded l = people_store::load();
    CHECK(l.people.newer);
    std::string err;
    CHECK(!people_store::save(l, &err) && !err.empty());
    SyncGroup none;
    sync_group_clear(&none);
    people_store::prune(none);
    CHECK(people_store::load().raw == newer);
}
}   // namespace

int main()
{
    test_round_trip_and_prune();
    test_newer_left_alone();
    return CHECK_DONE("people_store: all tests passed");
}

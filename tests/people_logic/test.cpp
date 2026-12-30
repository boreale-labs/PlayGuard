// Host tests for source/action/people_logic.cpp: the accounts of the group's
// consoles read, the matches proposed by name, and the changes.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include <algorithm>
#include <string>
#include <vector>

#include "action/people_logic.hpp"
#include "check.h"

using people_logic::Account;

namespace
{
const std::string A = "0a0a0a0a", B = "0b0b0b0b", C = "0c0c0c0c";
const std::vector<std::string> CONSOLES = { A, B, C };

std::string uid(char c)
{
    return std::string(32, c);
}

int next = 0;
std::string new_id()
{
    return "p" + std::to_string(++next);
}

SyncPeople empty()
{
    SyncPeople t;
    sync_people_clear(&t);
    return t;
}

void test_names()
{
    const std::string doc = R"({"schema":1,"games":{"01":"x"},"accounts":{")" + std::string(16, 'A') + std::string(16, 'B') +
                            R"(":"Léa","short":"no"}})";
    const auto list = people_logic::parse_names(B, doc);
    CHECK(list.size() == 1 && list[0].name == "Léa" && list[0].uid == std::string(16, 'a') + std::string(16, 'b') && list[0].console == B);
    CHECK(people_logic::parse_names(B, "").empty());
    CHECK(people_logic::parse_names(B, "{").empty());
    CHECK(people_logic::parse_names(B, R"({"schema":2,"accounts":{}})").empty());
}

void test_proposals()
{
    const std::vector<Account> accounts = { { A, uid('1'), "Léa" }, { B, uid('2'), "lea" }, { A, uid('3'), "Ben" },
                                            { B, uid('4'), "Mia" },  { C, uid('5'), "" } };
    SyncPeople t = empty();
    auto v = people_logic::view(t, accounts, CONSOLES);
    CHECK(v.persons.empty() && v.unmatched.size() == 5);
    auto p = people_logic::proposals(v);
    CHECK(p.size() == 1 && p[0].person.empty() && p[0].accounts.size() == 2);
    CHECK(people_logic::apply(t, p, new_id));
    v = people_logic::view(t, accounts, CONSOLES);
    CHECK(v.persons.size() == 1 && v.persons[0].accounts.size() == 2 && v.unmatched.size() == 3);
    CHECK(people_logic::proposals(v).empty());
    // A third console's account of that name joins the person.
    auto more = accounts;
    more.push_back({ C, uid('6'), "LEA" });
    p = people_logic::proposals(people_logic::view(t, more, CONSOLES));
    CHECK(p.size() == 1 && p[0].person == v.persons[0].id && p[0].accounts.size() == 1);
    // A name twice on one console proposes nothing.
    const std::vector<Account> twins = { { A, uid('1'), "Sam" }, { A, uid('2'), "Sam" }, { B, uid('3'), "Sam" } };
    CHECK(people_logic::proposals(people_logic::view(empty(), twins, CONSOLES)).empty());
    // The same account id is the same person, whatever the names.
    const std::vector<Account> linked = { { A, uid('7'), "Kid" }, { B, uid('7'), "Junior" } };
    CHECK(people_logic::proposals(people_logic::view(empty(), linked, CONSOLES)).size() == 1);
}

void test_changes()
{
    const Account lea{ A, uid('1'), "Léa" }, lili{ B, uid('2'), "Lili" }, other{ C, uid('3'), "L" };
    const std::vector<Account> accounts = { lea, lili, other };
    SyncPeople t = empty();
    CHECK(people_logic::match(t, lea, lili, new_id));
    auto v = people_logic::view(t, accounts, CONSOLES);
    CHECK(v.persons.size() == 1 && v.persons[0].name == "Lili" && v.persons[0].accounts[0].name == "Léa");
    // Matched with an account that is already a person: it joins it.
    CHECK(people_logic::match(t, other, lili, new_id));
    v = people_logic::view(t, accounts, CONSOLES);
    CHECK(v.persons.size() == 1 && v.persons[0].accounts.size() == 3);
    // Separated: each on its own, and not proposed again.
    CHECK(people_logic::separate(t, v.persons[0], new_id));
    v = people_logic::view(t, accounts, CONSOLES);
    CHECK(v.persons.empty() && v.apart.size() == 3 && v.unmatched.empty() && people_logic::proposals(v).empty());
    // A renamed account stays matched; a console out of the group is not shown.
    CHECK(people_logic::match(t, lea, lili, new_id));
    v = people_logic::view(t, { { A, uid('1'), "Renamed" }, lili }, { A, B });
    CHECK(v.persons.size() == 1 && std::ranges::any_of(v.persons[0].accounts, [](const Account& a) { return a.name == "Renamed"; }));
    CHECK(people_logic::view(t, { lea }, { A }).persons.empty());
    CHECK(people_logic::join(t, v.persons[0].id, other) && !people_logic::join(t, "nobody", other));
}
}   // namespace

int main()
{
    test_names();
    test_proposals();
    test_changes();
    return CHECK_DONE("people_logic: all tests passed");
}

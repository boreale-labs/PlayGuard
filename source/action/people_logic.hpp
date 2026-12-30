// people_logic — who plays on the linked consoles, as the screen needs it:
// the accounts of the group's consoles, the persons the table says
// (boreale-link's sync_people.h), the matches PlayGuard can propose by the
// accounts' names, and the changes a parent makes. Nothing is matched without
// the parent saying so. Pure: no console, no UI, no file
// (tests/people_logic).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <string>
#include <vector>

#include "sync/sync_people.h"

namespace people_logic
{

struct Account
{
    std::string console;
    std::string uid;    // 32 lower-case hex digits
    std::string name;   // its nickname there; "" not known
};

// The accounts of a console's `names` document (names.json of a linked
// console): none when it is unreadable or of a newer schema.
std::vector<Account> parse_names(const std::string& console, const std::string& text);

// Two nicknames that mean the same account: case and accents aside. "" for a
// name with nothing to compare.
std::string fold(const std::string& name);

struct Person
{
    std::string id;
    std::string name;
    std::vector<Account> accounts;   // two or more: the same person on several consoles
};

struct View
{
    std::vector<Person>  persons;    // the matched ones, by name
    std::vector<Account> apart;      // said to stand on their own
    std::vector<Account> unmatched;  // nobody said yet
};
// `accounts`: every account of the group's consoles, this one's first. An
// account of the table whose console is not among them is not shown; one whose
// console is there but no longer has it stays, without a name.
View view(const SyncPeople& table, const std::vector<Account>& accounts, const std::vector<std::string>& consoles);

// A match PlayGuard can propose: these accounts are one person.
struct Proposal
{
    std::string          person;     // the id of the person they join; "" a new one
    std::string          name;
    std::vector<Account> accounts;   // the ones to add
};
// By the account's id, else its name: undecided accounts of different
// consoles, one a console, or an undecided one that joins a person. An
// ambiguous name (twice on a console, two persons) proposes nothing.
std::vector<Proposal> proposals(const View& v);

// The changes; each returns whether `table` changed. `new_id` gives the id of
// a new person (8 hex digits, another each call).
using NewId = std::function<std::string()>;
bool apply(SyncPeople& table, const std::vector<Proposal>& list, const NewId& new_id);
// `a` and `b` are the same person.
bool match(SyncPeople& table, const Account& a, const Account& b, const NewId& new_id);
// `a` joins the person `id`.
bool join(SyncPeople& table, const std::string& id, const Account& a);
// `a` stands on its own, and is not proposed again.
bool keep_apart(SyncPeople& table, const Account& a, const NewId& new_id);
// The accounts of a person stand on their own again.
bool separate(SyncPeople& table, const Person& p, const NewId& new_id);

}   // namespace people_logic

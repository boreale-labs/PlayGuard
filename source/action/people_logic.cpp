// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/people_logic.hpp"

#include <algorithm>
#include <cctype>
#include <map>

#include "bl_jread.h"
#include "util/profiles.hpp"

namespace people_logic
{

namespace
{
constexpr int NAMES_SCHEMA = 1;

const Account* find(const std::vector<Account>& list, const std::string& console, const std::string& uid)
{
    for (const Account& a : list)
        if (a.console == console && a.uid == uid) return &a;
    return nullptr;
}

bool has_console(const std::vector<Account>& list, const std::string& console)
{
    return std::ranges::any_of(list, [&](const Account& a) { return a.console == console; });
}

bool put(SyncPeople& t, const std::string& id, const std::string& name, const Account& a)
{
    return sync_people_put(&t, id.c_str(), name.c_str(), a.console.c_str(), a.uid.c_str());
}
}   // namespace

std::string fold(const std::string& name)
{
    std::string out = profiles::file_stem(name);
    std::ranges::transform(out, out.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return out;
}

std::vector<Account> parse_names(const std::string& console, const std::string& text)
{
    std::vector<Account> out;
    std::vector<BlJTok>  t(1024);
    int n = bl_jread_parse(text.data(), text.size(), t.data(), (int)t.size());
    if (n == -2) {   // a console with a great many games
        t.resize(8192);
        n = bl_jread_parse(text.data(), text.size(), t.data(), (int)t.size());
    }
    if (n < 1 || t[0].type != BlJ_Obj) return out;
    for (int i = 1, k = 0; k < t[0].size && i + 1 < n; k++) {
        const int key = i, val = i + 1;
        i = bl_jread_skip(t.data(), n, val);
        int64_t schema = 0;
        if (bl_jread_eq(text.data(), &t[key], "schema") && (!bl_jread_int(text.data(), &t[val], &schema) || schema > NAMES_SCHEMA)) return {};
        if (!bl_jread_eq(text.data(), &t[key], "accounts") || t[val].type != BlJ_Obj) continue;
        for (int j = val + 1, m = 0; m < t[val].size && j + 1 < n; m++, j = bl_jread_skip(t.data(), n, j + 1)) {
            std::string uid = text.substr(t[j].start, t[j].end - t[j].start);
            std::ranges::transform(uid, uid.begin(), [](unsigned char c) { return (char)std::tolower(c); });
            char name[SYNC_PEOPLE_NAME_MAX] = {};
            if (sync_people_uid_ok(uid.c_str()) && bl_jread_str(text.data(), &t[j + 1], name, sizeof(name)))
                out.push_back({ console, uid, name });
        }
    }
    return out;
}

View view(const SyncPeople& table, const std::vector<Account>& accounts, const std::vector<std::string>& consoles)
{
    View v;
    const auto here = [&](const std::string& c) { return std::ranges::find(consoles, c) != consoles.end(); };
    for (size_t i = 0; i < table.n_people; i++) {
        Person p{ table.people[i].id, table.people[i].name, {} };
        for (size_t k = 0; k < table.n_accounts; k++) {
            const SyncPersonAccount& a = table.accounts[k];
            if (a.person != i || !here(a.console)) continue;
            const Account* known = find(accounts, a.console, a.uid);
            p.accounts.push_back(known ? *known : Account{ a.console, a.uid, "" });
        }
        // In the order of `consoles`: this console's account first.
        std::ranges::stable_sort(p.accounts, {}, [&](const Account& x) { return std::ranges::find(consoles, x.console) - consoles.begin(); });
        if (p.accounts.size() > 1) v.persons.push_back(std::move(p));
        else if (p.accounts.size() == 1 && !p.accounts[0].name.empty()) v.apart.push_back(p.accounts[0]);
    }
    for (const Account& a : accounts)
        if (sync_people_of(&table, a.console.c_str(), a.uid.c_str()) < 0) v.unmatched.push_back(a);
    std::ranges::stable_sort(v.persons, {}, [](const Person& p) { return fold(p.name); });
    return v;
}

std::vector<Proposal> proposals(const View& v)
{
    // Undecided accounts by name; two with one id are one, whatever their names.
    std::map<std::string, std::vector<Account>> groups;
    std::map<std::string, std::string>          key_of_uid;
    for (const Account& a : v.unmatched) {
        const auto by_uid = key_of_uid.find(a.uid);
        std::string key = by_uid != key_of_uid.end() ? by_uid->second : fold(a.name);
        if (key.empty()) continue;
        key_of_uid.emplace(a.uid, key);
        groups[key].push_back(a);
    }
    std::vector<Proposal> out;
    for (const auto& [key, list] : groups) {
        const bool twice = std::ranges::any_of(list, [&](const Account& a) {
            return std::ranges::count_if(list, [&](const Account& b) { return b.console == a.console; }) > 1;
        });
        if (twice) continue;
        const Person* joins = nullptr;
        size_t        matches = 0;
        for (const Person& p : v.persons) {
            const bool named = fold(p.name) == key || std::ranges::any_of(p.accounts, [&](const Account& a) { return fold(a.name) == key; });
            if (!named) continue;
            joins = &p;
            matches++;
        }
        if (matches > 1) continue;
        if (joins) {
            Proposal pr{ joins->id, joins->name, {} };
            for (const Account& a : list)
                if (!has_console(joins->accounts, a.console)) pr.accounts.push_back(a);
            if (!pr.accounts.empty()) out.push_back(std::move(pr));
        } else if (list.size() > 1) {
            out.push_back({ "", list.front().name, list });
        }
    }
    return out;
}

bool apply(SyncPeople& table, const std::vector<Proposal>& list, const NewId& new_id)
{
    bool changed = false;
    for (const Proposal& p : list) {
        const std::string id = p.person.empty() ? new_id() : p.person;
        for (const Account& a : p.accounts) changed |= put(table, id, p.name, a);
    }
    return changed;
}

bool match(SyncPeople& table, const Account& a, const Account& b, const NewId& new_id)
{
    // Into the person one of them already is, when that one has others.
    for (const Account* x : { &b, &a }) {
        const int i = sync_people_of(&table, x->console.c_str(), x->uid.c_str());
        if (i < 0) continue;
        const std::string id = table.people[i].id, name = table.people[i].name;
        return put(table, id, name, x == &b ? a : b);
    }
    const std::string id = new_id();
    // Named after the one chosen: "the same person as b".
    bool changed = put(table, id, b.name, a);
    changed |= put(table, id, b.name, b);
    return changed;
}

bool join(SyncPeople& table, const std::string& id, const Account& a)
{
    const int i = sync_people_person(&table, id.c_str());
    if (i < 0) return false;
    const std::string name = table.people[i].name;
    return put(table, id, name, a);
}

bool keep_apart(SyncPeople& table, const Account& a, const NewId& new_id)
{
    return put(table, new_id(), a.name, a);
}

bool separate(SyncPeople& table, const Person& p, const NewId& new_id)
{
    bool changed = false;
    for (const Account& a : p.accounts) {
        changed |= sync_people_remove(&table, a.console.c_str(), a.uid.c_str());
        changed |= keep_apart(table, a, new_id);
    }
    return changed;
}

}   // namespace people_logic

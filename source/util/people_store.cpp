// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/people_store.hpp"

#include <cstdio>
#include <vector>

#include "util/klog.hpp"
#include "util/paths.hpp"

namespace people_store
{

std::string file()
{
    return paths::nand_dir() + "/people.json";
}

std::string names_file(const std::string& console)
{
    return paths::nand_dir() + "/sync/peers/" + console + "/names.json";
}

Loaded load()
{
    Loaded l;
    sync_people_clear(&l.people);
    if (!paths::read_file(file(), l.raw)) {
        klog::verbose("people", "people.json: none");
        return l;
    }
    std::vector<BlJTok> toks(SYNC_PEOPLE_TOKENS);
    sync_people_parse(&l.people, l.raw.data(), l.raw.size(), toks.data(), (int)toks.size());
    if (l.people.newer) klog::warn("people", "people.json was written by a newer version ({} bytes): left alone", l.raw.size());
    else if (!l.people.valid) klog::warn("people", "people.json is not readable ({} bytes): read as no table", l.raw.size());
    else
        klog::debug("people", "people.json read: {} person(s), {} account(s), revision {}", l.people.n_people, l.people.n_accounts,
                    l.people.rev);
    return l;
}

bool save(const Loaded& l, std::string* error)
{
    std::vector<BlJTok> toks(SYNC_PEOPLE_TOKENS);
    std::string         out(SYNC_PEOPLE_FILE_MAX, '\0');
    size_t              n = 0;
    if (!sync_people_rewrite(l.raw.data(), l.raw.size(), &l.people, toks.data(), (int)toks.size(), out.data(), out.size(), &n)) {
        const char* why = l.people.newer ? "people.json was written by a newer version" : "people.json does not fit";
        if (error) *error = why;
        klog::error("people", "people.json not written: {}", why);
        return false;
    }
    out.resize(n);
    std::string why;
    if (!paths::ensure_dir(paths::nand_dir()) || !paths::atomic_write(file(), out, &why)) {
        if (error) *error = why.empty() ? "cannot create " + paths::nand_dir() : why;
        klog::error("people", "people.json not written: {}", why);
        return false;
    }
    klog::info("people", "people.json written ({} bytes): {} person(s), {} account(s), revision {}", n, l.people.n_people,
               l.people.n_accounts, l.people.rev);
    return true;
}

std::string names_text(const std::string& console)
{
    std::string text;
    if (sync_group_console_ok(console.c_str())) paths::read_file(names_file(console), text);
    klog::verbose("people", "names.json of a linked console: {} bytes", text.size());
    return text;
}

void prune(const SyncGroup& group)
{
    Loaded l = load();
    if (l.raw.empty() || l.people.newer || group.newer) return;
    if (!group.id[0]) {
        const bool gone = std::remove(file().c_str()) == 0;
        std::remove((file() + ".tmp").c_str());
        klog::info("people", "no group left: people.json {}", gone ? "removed" : "was not there");
        return;
    }
    bool changed = false;
    for (size_t i = 0; i < group.n_members; i++)
        if (group.members[i].state == SyncMember_Left) changed |= sync_people_forget(&l.people, group.members[i].id);
    if (changed) save(l);
}

}   // namespace people_store

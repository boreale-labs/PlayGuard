// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/group_store.hpp"

#include <cstdio>

#include "util/klog.hpp"
#include "util/paths.hpp"

namespace group_store
{

std::string file()
{
    return paths::nand_dir() + "/group.json";
}

std::string view_file()
{
    return paths::nand_dir() + "/sync/group_view.json";
}

std::string common_file()
{
    return paths::nand_dir() + "/sync/common.json";
}

namespace
{
std::function<void()> s_tell;
}

void on_saved(std::function<void()> tell)
{
    s_tell = std::move(tell);
}

Loaded load()
{
    Loaded l;
    sync_group_clear(&l.group);
    if (!paths::read_file(file(), l.raw)) {
        klog::verbose("group", "group.json: none");
        return l;
    }
    sync_group_parse(&l.group, l.raw.data(), l.raw.size());
    if (l.group.newer) klog::warn("group", "group.json was written by a newer version ({} bytes): read as no group, left alone", l.raw.size());
    else if (!l.group.valid) klog::warn("group", "group.json is not readable ({} bytes): read as no group", l.raw.size());
    else
        klog::debug("group", "group.json read: group {}, {} member(s), revision {}", l.group.id[0] ? "set" : "none",
                    l.group.n_members, l.group.rev);
    return l;
}

bool save(const Loaded& l, std::string* error)
{
    if (l.group.newer) {
        if (error) *error = "group.json was written by a newer version";
        klog::warn("group", "group.json not written: a newer version's");
        return false;
    }
    if (sync_group_empty(&l.group)) {
        // No member left: no group, and no file (the agent's card goes back to the console alone).
        const bool gone = std::remove(file().c_str()) == 0;
        std::remove((file() + ".tmp").c_str());
        klog::info("group", "no member left: group.json {}", gone ? "removed" : "was not there");
        if (s_tell) s_tell();
        return true;
    }
    char   out[SYNC_GROUP_FILE_MAX];
    size_t n = 0;
    if (!sync_group_rewrite(l.raw.data(), l.raw.size(), &l.group, out, sizeof(out), &n)) {
        if (error) *error = "group.json does not fit";
        klog::error("group", "group.json not written: it does not fit {} bytes", sizeof(out));
        return false;
    }
    if (!paths::ensure_dir(paths::nand_dir())) {
        if (error) *error = "cannot create " + paths::nand_dir();
        klog::error("group", "group.json not written: {} cannot be created", paths::nand_dir());
        return false;
    }
    std::string why;
    if (!paths::atomic_write(file(), std::string(out, n), &why)) {
        if (error) *error = why;
        klog::error("group", "group.json not written: {}", why);
        return false;
    }
    klog::info("group", "group.json written ({} bytes): {} member(s), revision {}", n, l.group.n_members, l.group.rev);
    if (s_tell) s_tell();
    return true;
}

std::string view_text()
{
    std::string text;
    paths::read_file(view_file(), text);
    klog::verbose("group", "group_view.json: {} bytes", text.size());
    return text;
}

std::string common_text()
{
    std::string text;
    paths::read_file(common_file(), text);
    klog::verbose("group", "common.json: {} bytes", text.size());
    return text;
}

bool shared()
{
    const Loaded l = load();
    return l.group.valid && !l.group.newer && l.group.id[0] && sync_group_active(&l.group);
}

bool holds_rules()
{
    const Loaded l = load();
    if (!l.group.valid || !l.group.id[0]) return false;
    for (size_t i = 0; i < l.group.n_members; i++)
        if (l.group.members[i].state != SyncMember_Left) return true;
    return false;
}

}   // namespace group_store

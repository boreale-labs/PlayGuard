// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/group_history_store.hpp"

#include <cstdio>
#include <fstream>

#include "sync/sync_group.h"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"

namespace group_history_store
{

namespace
{
// A year file is about 1 KB a day played: well under this.
constexpr size_t LINE_MAX_BYTES = 4096;

bool write(const std::string& content, std::string* error)
{
    std::string why;
    if (!paths::ensure_dir(paths::nand_dir()) || !paths::atomic_write(file(), content, &why)) {
        if (error) *error = why.empty() ? "cannot create " + paths::nand_dir() : why;
        klog::error("group", "group_history.json not written: {}", why);
        return false;
    }
    klog::info("group", "group_history.json written ({} bytes)", content.size());
    return true;
}
}   // namespace

std::string file()
{
    return paths::nand_dir() + "/group_history.json";
}

std::string peer_dir(const std::string& console)
{
    return paths::nand_dir() + "/sync/peers/" + console;
}

std::string text()
{
    std::string out;
    paths::read_file(file(), out);
    return out;
}

bool choose(const std::string& console, group_activity::Back back, int64_t today, std::string* error)
{
    if (!sync_group_console_ok(console.c_str())) {
        if (error) *error = "not a console id";
        klog::warn("group", "history choice refused: not a console id");
        return false;
    }
    const auto next = group_activity::with_choice(text(), console, back, today);
    if (!next) {
        if (error) *error = "group_history.json was written by a newer version";
        klog::warn("group", "group_history.json not written: a newer version's");
        return false;
    }
    return write(*next, error);
}

void prune(const std::set<std::string>& kept)
{
    const auto next = group_activity::without_others(text(), kept);
    if (!next) return;
    klog::debug("group", "history choices of unlinked consoles removed");
    write(*next, nullptr);
}

std::string index_text(const std::string& console)
{
    std::string out;
    if (sync_group_console_ok(console.c_str())) paths::read_file(peer_dir(console) + "/index.json", out);
    klog::verbose("group", "index.json of a linked console: {} bytes", out.size());
    return out;
}

void read_peer(group_activity::Console& c, int64_t today)
{
    if (!sync_group_console_ok(c.id.c_str())) return;
    const std::string dir = peer_dir(c.id);
    std::string       names;
    if (paths::read_file(dir + "/names.json", names)) group_activity::add_names(c, names);

    // One file a year, a row a line.
    const int last = date::civil_from_days(today).year;
    size_t    lines = 0, files = 0;
    for (int year = SYNC_GA_YEAR_MIN; year <= last; year++) {
        std::ifstream in(dir + "/" + std::to_string(year) + ".json");
        if (!in) continue;
        files++;
        std::string line;
        while (std::getline(in, line)) {
            if (line.size() > LINE_MAX_BYTES) {
                klog::verbose("group", "a line of {} bytes skipped", line.size());
                continue;
            }
            lines++;
            group_activity::add_peer_line(c, line);
        }
    }
    std::string doc;
    if (paths::read_file(dir + "/today.json", doc)) group_activity::add_today(c, doc, today);
    group_activity::add_index(c, index_text(c.id));
    klog::debug("group", "a linked console read: {} year file(s), {} line(s), {} day(s), {} period(s) covered", files, lines, c.days.size(),
                c.covered.size());
}

}   // namespace group_history_store

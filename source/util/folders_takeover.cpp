// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/folders_takeover.hpp"

#include <algorithm>
#include <cstdio>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#include <aurore/extern/nlohmann/json.hpp>

#include "app_id.h"
#include "util/app_nro.hpp"
#include "util/forwarders.hpp"
#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/old_places.hpp"
#include "util/paths.hpp"
#include "util/update.hpp"

namespace folders_takeover
{
namespace
{
bool exists(const std::string& path)
{
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

// What a gate made before writes or reads in its folder (core/gate.h).
bool gates_own(const std::string& name)
{
    return (name.starts_with("gate") && name.ends_with(".nro")) || name == "gate_log.txt" ||
           name.starts_with("gate_closed.txt") || name.starts_with("gate_pause.txt");
}

std::vector<std::string> names(const std::string& dir, bool folders)
{
    std::vector<std::string> out = folders ? paths::list_dirs(dir) : paths::list_files(dir, "");
    std::erase_if(out, [](const std::string& n) { return n == "." || n == ".."; });
    return out;
}

bool copy(const std::string& from, const std::string& to)
{
    std::string bytes, why;
    if (!paths::read_file(from, bytes)) return false;
    if (paths::atomic_write(to, bytes, &why)) return true;
    klog::warn("takeover", "{} not written: {}", to, why);
    return false;
}

std::string lower(std::string s)
{
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

// Whether both files are there with the same bytes; read in pieces (a .nro
// is some 20 MB).
bool same_bytes(const std::string& a, const std::string& b)
{
    FILE* fa = std::fopen(a.c_str(), "rb");
    FILE* fb = std::fopen(b.c_str(), "rb");
    bool  ok = fa && fb;
    std::vector<char> one(64 * 1024), two(64 * 1024);
    while (ok) {
        const size_t n = std::fread(one.data(), 1, one.size(), fa);
        ok = std::fread(two.data(), 1, two.size(), fb) == n && !std::ferror(fa) && !std::ferror(fb) &&
             std::equal(one.begin(), one.begin() + n, two.begin());
        if (n < one.size()) break;
    }
    if (fa) std::fclose(fa);
    if (fb) std::fclose(fb);
    return ok;
}

// `from` copied over `to` through a part file read back first.
bool put(const std::string& from, const std::string& to, std::string* why)
{
    const std::string part = to + ".new.part";   // remove_earlier() drops one a cut left
    FILE*             in   = std::fopen(from.c_str(), "rb");
    FILE*             out  = in ? std::fopen(part.c_str(), "wb") : nullptr;
    bool              ok   = out != nullptr;
    std::vector<char> buf(64 * 1024);
    for (size_t n; ok && (n = std::fread(buf.data(), 1, buf.size(), in)) > 0;) ok = std::fwrite(buf.data(), 1, n, out) == n;
    ok = ok && !std::ferror(in) && std::fflush(out) == 0 && fsync(fileno(out)) == 0;
    if (in) std::fclose(in);
    if (out && std::fclose(out) != 0) ok = false;
    if (ok && same_bytes(from, part) && paths::replace_file(to, part, "", why)) return true;
    std::remove(part.c_str());
    return false;
}
}   // namespace

size_t hand_over(const std::string& sd_root, const std::string& self, const std::string& version)
{
    const std::string place = app_nro::place_of(APP_ID);
    if (lower(self) != lower(place)) return 0;   // only from the new place
    const std::string root = !sd_root.empty() && sd_root.back() == '/' ? sd_root.substr(0, sd_root.size() - 1) : sd_root;
    const std::vector<std::string> before = app_nro::earlier_places(APP_ID);
    const bool none = std::ranges::none_of(before, [&](const std::string& p) { return paths::file_exists(root + p); });
    size_t written = 0;
    for (size_t n = 0; n < before.size(); n++) {
        const std::string file = root + before[n];
        if (none) {
            if (n > 0 || !paths::ensure_dir(file.substr(0, file.find_last_of('/')))) continue;
        } else {
            if (!paths::file_exists(file)) continue;
            const auto info = app_nro::info(file);
            if (!info || info->name != APP_NAME || info->author != "JigSawFr") continue;
            if (update::compare_versions(info->version, version) > 0 || same_bytes(root + place, file)) continue;
        }
        std::string why;
        if (!put(root + place, file, &why)) {
            klog::warn("takeover", "{} not replaced, its shortcut starts the build before: {}", before[n], why);
            continue;
        }
        written++;
        klog::info("takeover", "{}: this build put there for the shortcuts made before", before[n]);
    }
    return written;
}

bool pending(const std::string& from, const std::string& to)
{
    if (!exists(from)) return false;
    if (!exists(to)) return has_more(from);
    for (const char* name : { "sync.conf", "nand", "sync/profiles.txt" }) {
        const std::string before = from + "/" + name, after = to + "/" + name;
        if ((exists(before) || exists(before + ".tmp")) && !exists(after) && !exists(after + ".tmp")) return true;
    }
    return false;
}

bool has_more(const std::string& from)
{
    if (!names(from, true).empty()) return true;
    return !std::ranges::all_of(names(from, false), gates_own);
}

app_rename::Report carry(const std::string& from, const std::string& to, const Agent& agent)
{
    const bool waiting = pending(from, to);
    klog::debug("takeover", "{}: {}", from, waiting ? "still to move" : "nothing of the agent's to move");
    app_rename::Report report;
    if (waiting && agent.replace && !agent.replace()) {
        // It would write in the folder under us: left where it is for this run.
        paths::set_data_dir(from);
        report.state = app_rename::State::Waiting;
        report.lines.emplace_back('W', from + " not moved: the agent could not be stopped, tried again at the next start");
    } else if (has_more(from)) {
        // A folder that only keeps gates is not taken again: relocate() would
        // move them away from the shortcuts that start them.
        report = app_rename::relocate();
    }
    // A merge that stopped once what the agent reads had followed keeps the
    // new agent: the one before would run on a folder without its files.
    const bool moved = report.state != app_rename::State::Waiting &&
                       (report.state != app_rename::State::Stopped || !pending(from, to));
    // Only when it was replaced for a move: at any other start, a copy of the
    // agent before is one an update keeps until the new one has proven itself
    // (action/agent_watch).
    if (waiting && agent.settle) agent.settle(moved);
    return report;
}

Old still_used(const std::string& data_dir)
{
    Old               old;
    const std::string nand = data_dir + "/nand";
    for (const std::string& system : names(nand, true)) {
        const std::string file = nand + "/" + system + "/forwarders.json";
        if (!paths::exists_or_pending(file)) continue;
        std::string    text;
        nlohmann::json doc;
        if (!paths::read_file(file, text) || !json_util::parse(text, &doc) || !doc.is_object() ||
            (doc.contains("schema") && doc["schema"].is_number_integer() && doc["schema"].get<int>() > forwarders::SCHEMA)) {
            klog::warn("takeover", "{} cannot be read: nothing is removed from the old places", file);
            old.unknown = true;
            continue;
        }
        const nlohmann::json* list = json_util::array_at(doc, "forwarders");
        if (!list) continue;
        for (const forwarders::Made& m : forwarders::parse_list(list->dump())) {
            if (m.gone) continue;
            if (old_places::earlier_nro(m.nro) || (m.pin && old_places::earlier_nro(m.gate))) old.nro = true;
            if (!m.pin || !m.gate.starts_with(old_places::DATA_SDMC)) continue;
            const std::string name = m.gate.substr(std::string(old_places::DATA_SDMC).size());
            if (name.find('/') == std::string::npos && !std::ranges::contains(old.gates, name)) old.gates.push_back(name);
        }
    }
    klog::verbose("takeover", "old places: {} gate(s) still started, the .nro {}", old.gates.size(), old.nro ? "too" : "not");
    return old;
}

size_t keep_gates(const std::string& from, const std::string& to, const Old& old)
{
    size_t changed = 0;
    if (!exists(from) && old.gates.empty()) return 0;
    // What the gates made before logged: into the log PlayGuard reads.
    const std::string log = from + "/gate_log.txt";
    std::string       tries;
    if (paths::file_exists(log) && paths::read_file(log, tries)) {
        std::string all;
        paths::read_file(to + "/gate_log.txt", all);
        std::string why;
        if (paths::atomic_write(to + "/gate_log.txt", all + tries, &why)) std::remove(log.c_str());
    }
    if (!old.gates.empty()) {
        if (!paths::ensure_dir(from)) return changed;
        std::vector<std::string> wanted = old.gates;
        wanted.push_back("gate_closed.txt");
        wanted.push_back("gate_pause.txt");
        for (const std::string& name : wanted) {
            const std::string source = to + "/" + name, target = from + "/" + name;
            if (paths::file_exists(target) || !paths::file_exists(source)) continue;
            if (copy(source, target)) {
                changed++;
                klog::info("takeover", "{}: kept in {} for the shortcuts made before", name, from);
            }
        }
        return changed;
    }
    if (old.unknown) return changed;
    for (const std::string& name : names(from, false))
        if (gates_own(name) && std::remove((from + "/" + name).c_str()) == 0) {
            changed++;
            klog::debug("takeover", "{}: removed from {}, no shortcut starts it any more", name, from);
        }
    if (rmdir(from.c_str()) == 0) klog::info("takeover", "{} removed", from);
    return changed;
}

size_t rewrite_icons(const std::string& data_dir)
{
    size_t            changed = 0;
    const std::string nand = data_dir + "/nand";
    for (const std::string& system : names(nand, true)) {
        const std::string        dir = nand + "/" + system;
        std::vector<std::string> files = { dir + "/forwarders.json", dir + "/game_covers.json" };
        for (const std::string& n : paths::list_files(dir + "/backups", ".json")) files.push_back(dir + "/backups/" + n);
        for (const std::string& file : files) {
            std::string text;
            if (!paths::read_file(file, text)) continue;
            const std::string moved = old_places::moved_icons(text);
            if (moved == text) continue;
            std::string why;
            if (!paths::atomic_write(file, moved, &why)) {
                klog::warn("takeover", "{} not rewritten: {}", file, why);
                continue;
            }
            changed++;
        }
    }
    klog::debug("takeover", "icon paths: {} file(s) rewritten", changed);
    return changed;
}

}   // namespace folders_takeover

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/old_places.hpp"
#include "util/full_backup.hpp"

#include <algorithm>
#include <cstdio>
#include <functional>
#include <optional>

#include <aurore/cadran/ui/prefs.hpp>
#include <aurore/extern/nlohmann/json.hpp>

#include "sync/sync_group.h"

#include "util/activity_archive.hpp"
#include "util/activity_log.hpp"
#include "util/app_paths.hpp"
#include "util/carried_play.hpp"
#include "util/config.hpp"
#include "util/file_limit.hpp"
#include "util/game_covers.hpp"
#include "util/game_names.hpp"
#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"
#include "util/paths.hpp"
#include "util/play_owners.hpp"
#include "util/profiles.hpp"
#include "util/rules_file.hpp"
#include "util/sha256.hpp"
#include "util/title_id.hpp"

namespace full_backup
{

namespace
{
constexpr const char* BEFORE = "before_restore_";
constexpr const char* OWN    = "playguard_";
constexpr const char* OWNERS_JSON = "homebrew_owners.json";
constexpr const char* NAMES_JSON  = "game_names.json";
constexpr const char* COVERS_JSON = "game_covers.json";
constexpr const char* CARRIED_JSON = "carried_play.json";
constexpr const char* RULES_JSON  = "rules.json";
// What two readings of the same time may differ by (a game being played, a
// total rounded to the minute).
constexpr uint64_t SLACK_S = 60;

// The keys of config.json a backup carries: how PlayGuard looks and works.
// Left out: what protects it (pin_*, auto_relock, start_child, advanced,
// dev_mode), servers and tokens, and what was seen or read on this console.
constexpr const char* SETTING_KEYS[] = {
    "language", "theme", "theme_file", "text_size", "effects", "rail", "cadran_glow", "extra_auto_restore",
    "extra_amounts", "hidden_tabs", "start_tab", "week_start", "activity_period", "games_grid", "games_order", "check_grid",
    "export_format", "backup_keep", "controller_led", "haptics", "keep_awake_always", "clock_check", "intro",
    "update_via", "update_daily", "logs_keep", "logs_keep_days", "logs_keep_mb", "log_level", "log_max_kb",
    "log_keep_files", "support_reminder", "notices_system", "notices_summary", "notices_reminders",
    "notices_ack_remind", "notices_others", "look_shared",
};
// Only a Switch 1's: a Switch 2 refuses the controller light and follows no
// system release. Its backups do not carry them, and it takes none from one.
bool switch1_only(const char* key)
{
    const std::string_view k = key;
    return k == "controller_led" || k == "notices_system";
}

constexpr const char* LOOK_EXTRA = "look_extra";   // {"schema", "values"}: merged value by value

std::string dump(const nlohmann::json& j)
{
    return j.dump(2, ' ', false, nlohmann::json::error_handler_t::replace) + "\n";
}

bool hex(const std::string& s, size_t digits, bool upper)
{
    return s.size() == digits && s.find_first_not_of(upper ? "0123456789ABCDEF" : "0123456789abcdef") == std::string::npos;
}

bool ends_with(const std::string& s, const std::string& end)
{
    return s.size() >= end.size() && s.compare(s.size() - end.size(), end.size(), end) == 0;
}

bool system_ok(const std::string& s)
{
    return !s.empty() && s.size() <= 32 && s.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") == std::string::npos;
}

bool year_file(const std::string& name)
{
    return name.size() == 9 && ends_with(name, ".json") && name.find_first_not_of("0123456789") == 4;
}

std::string system_dir(const std::string& system) { return paths::data_dir() + "/nand/" + system; }
std::string in_system(const std::string& system, const std::string& name) { return "systems/" + system + "/" + name; }

// A file of the SD card into the pack, when there is one. False when it is
// there and cannot be read: a backup never leaves something out unsaid.
bool take(backup_pack::Pack& pack, const std::string& path, const std::string& name, std::string* error)
{
    if (!paths::exists_or_pending(path)) return true;
    std::string text;
    const file_limit::Read got = file_limit::read_whole(path, backup_pack::MAX_BYTES, text);
    if (got != file_limit::Read::Ok) {
        klog::error("backup", "full backup: {} cannot be read", path);
        if (error) *error = "cannot read " + path;
        return false;
    }
    klog::verbose("backup", "full backup: {} ({} bytes)", name, text.size());
    pack.files[name] = std::move(text);
    return true;
}

using Wanted = std::function<bool(const char*)>;

bool take_system(backup_pack::Pack& pack, const std::string& system, const Wanted& wanted, bool strict, std::string* error)
{
    const std::string dir = system_dir(system);
    if (wanted(part::ACTIVITY)) {
        for (const std::string& name : paths::list_files(dir + "/activity", ".json"))
            if (year_file(name) && !take(pack, dir + "/activity/" + name, in_system(system, "activity/" + name), error)) return false;
    }
    const std::pair<const char*, const char*> files[] = { { OWNERS_JSON, part::OWNERS },     { NAMES_JSON, part::NAMES },
                                                          { COVERS_JSON, part::COVERS },     { CARRIED_JSON, part::ACTIVITY },
                                                          { RULES_JSON, part::RULES } };
    for (const auto& [name, id] : files)
        if (wanted(id) && !take(pack, dir + "/" + name, in_system(system, name), error)) return false;
    // The copies the list names; one missing or none of PlayGuard's is left out.
    const auto covers = pack.files.find(in_system(system, COVERS_JSON));
    if (covers == pack.files.end()) return true;
    for (const auto& [id, cover] : game_covers::parse(covers->second).by_title) {
        const std::string path = game_covers::copy_path(dir, id);
        const std::vector<uint8_t> jpeg = game_covers::read_copy(path);
        if (!jpeg.empty()) {
            pack.files[in_system(system, "covers/" + title_id::text(id) + ".jpg")].assign(jpeg.begin(), jpeg.end());
            continue;
        }
        std::string bytes;
        if (strict && paths::exists_or_pending(path) && !paths::read_file(path, bytes)) {
            klog::error("backup", "full backup: {} cannot be read", path);
            if (error) *error = "cannot read " + path;
            return false;
        }
    }
    return true;
}

// The part an entry of the pack belongs to, null for one of none (accounts.json,
// which serves two).
const char* part_of(const std::string& name)
{
    if (name == "settings.json") return part::SETTINGS;
    if (name == "controls.json") return CONTROLS;
    if (name == "totals.json") return part::ACTIVITY;
    if (name.starts_with("profiles/")) return part::PROFILES;
    if (!name.starts_with("systems/")) return nullptr;
    if (name.find("/activity/") != std::string::npos) return part::ACTIVITY;
    if (name.find("/covers/") != std::string::npos) return part::COVERS;
    const std::string file = name.substr(name.rfind('/') + 1);
    if (file == CARRIED_JSON) return part::ACTIVITY;
    if (file == COVERS_JSON) return part::COVERS;
    if (file == RULES_JSON) return part::RULES;
    if (file == NAMES_JSON) return part::NAMES;
    if (file == OWNERS_JSON) return part::OWNERS;
    return nullptr;
}

std::string read(const std::string& path)
{
    std::string text;
    paths::read_file(path, text);
    return text;
}

// A confirmed link in that system's group.json; a newer version's is read as none.
bool linked_in(const std::string& system)
{
    const std::string text = read(system_dir(system) + "/group.json");
    if (text.empty()) return false;
    SyncGroup group;
    sync_group_clear(&group);
    sync_group_parse(&group, text.data(), text.size());
    return group.valid && sync_group_active(&group);
}

std::string accounts_text(const std::vector<Account>& accounts)
{
    nlohmann::json list = nlohmann::json::array();
    for (const Account& a : accounts) list.push_back({ { "uid", a.uid }, { "nickname", a.nickname } });
    return dump({ { "schema", SCHEMA }, { "accounts", list } });
}

std::string totals_text(const std::vector<Total>& totals)
{
    nlohmann::json list = nlohmann::json::array();
    for (const Total& t : totals)
        list.push_back({ { "title_id", t.title_id }, { "name", t.name }, { "account", t.account }, { "seconds", t.seconds },
                         { "launches", t.launches }, { "first", t.first }, { "last", t.last } });
    return dump({ { "schema", SCHEMA }, { "titles", list } });
}

// One of the pack's own documents; null when it is missing, no JSON object or
// of a newer schema.
nlohmann::json document(const backup_pack::Pack& pack, const std::string& name)
{
    nlohmann::json j;
    const auto it = pack.files.find(name);
    if (it == pack.files.end()) return nullptr;
    if (!json_util::parse(it->second, &j) || !j.is_object() || json_util::newer_schema(j, SCHEMA)) {
        klog::warn("backup", "full backup: {} not read", name);
        return nullptr;
    }
    return j;
}

uint64_t positive(const nlohmann::json& j, const char* key)
{
    return (uint64_t)std::max<int64_t>(0, json_util::integer_or(j, key, 0));
}

void fail(Part& p, const std::string& why)
{
    klog::warn("backup", "restore: {}", why);
    if (p.error.empty()) p.error = why;
}

bool write(Part& p, const std::string& path, const std::string& text)
{
    std::string error;
    if (paths::ensure_dir(path.substr(0, path.find_last_of('/'))) && paths::atomic_write(path, text, &error)) {
        klog::debug("backup", "restore: {} written ({} bytes)", path, text.size());
        return true;
    }
    fail(p, "not written: " + path + " " + error);
    return false;
}

// --- the play history ---------------------------------------------------------------

struct Rows
{
    std::map<std::string, std::vector<activity_log::Row>> by_source;   // the backup's own
    size_t count = 0;
    std::vector<activity_log::Row> all;
};

// The rows of a system of the backup, for the accounts here. Two accounts
// that became one are added up.
Rows rows_of(const Contents& from, const std::string& system, const Accounts& accounts, Part& p)
{
    std::map<std::pair<std::string, std::pair<std::string, std::string>>, activity_log::Row> rows;
    const std::string prefix = in_system(system, "activity/");
    for (auto it = from.pack.files.lower_bound(prefix); it != from.pack.files.end() && it->first.starts_with(prefix); ++it) {
        if (!year_file(it->first.substr(prefix.size()))) continue;
        activity_log::Document doc;
        if (activity_log::parse_json(it->second, &doc) != activity_log::Status::Ok) {
            fail(p, "not read in the backup: " + it->first);
            p.skipped++;
            continue;
        }
        p.skipped += doc.skipped_total();
        for (activity_log::Row& r : doc.rows) {
            if (const auto a = accounts.names.find(r.account); a != accounts.names.end()) r.account = a->second;
            if (r.source.empty()) r.source = activity_log::CONSOLE;
            const auto key = std::make_pair(r.date, std::make_pair(r.title_id.empty() ? "n:" + r.name : r.title_id, r.account));
            const auto [there, fresh] = rows.emplace(key, r);
            if (!fresh) there->second.seconds = std::min(activity_log::MAX_SECONDS, there->second.seconds + r.seconds);
        }
    }
    Rows out;
    out.count = rows.size();
    for (auto& [key, r] : rows) {
        out.all.push_back(r);
        out.by_source[r.source].push_back(std::move(r));
    }
    return out;
}

// The time before the dated history: per game and account, the console's total
// less the days that come back with it. `local`: the archive before the
// restore; `same_id`: a day this console had read itself before its reset is
// here already, as its own, and counts in "All time" no more, so it is carried.
std::vector<carried_play::Row> carried_of(const Contents& from, const Rows& rows, const std::vector<activity_log::Row>& local,
                                          bool same_id, const Accounts& accounts, const std::string& source)
{
    std::set<std::string> own;   // the console's rows already here
    const auto key = [](const activity_log::Row& r) { return r.date + r.title_id + r.account; };
    if (same_id)
        for (const activity_log::Row& r : local)
            if (r.source == activity_log::CONSOLE) own.insert(key(r));
    // As the history adds them up: a day's row of every account, else the accounts'.
    struct Day
    {
        bool all_there = false;
        uint64_t all = 0, each = 0;
    };
    std::map<std::string, std::map<std::string, Day>> every;                        // title -> date
    std::map<std::pair<std::string, std::string>, uint64_t> dated;                  // title, account
    for (const activity_log::Row& r : rows.all) {
        if (r.source != activity_log::CONSOLE || r.title_id.empty()) continue;
        const uint64_t s = own.count(key(r)) ? 0 : r.seconds;
        Day& d = every[r.title_id][r.date];
        if (r.account.empty()) d.all_there = true, d.all += s;
        else d.each += s, dated[{ r.title_id, r.account }] += s;
    }
    for (const auto& [title, days] : every)
        for (const auto& [day, d] : days) dated[{ title, "" }] += d.all_there ? d.all : d.each;

    std::map<std::pair<std::string, std::string>, carried_play::Row> out;
    for (const Total& t : from.console.totals) {
        const auto a = accounts.names.find(t.account);
        const std::string account = a == accounts.names.end() ? t.account : a->second;
        carried_play::Row& r = out[{ t.title_id, account }];
        r.title_id = t.title_id;
        r.account = account;
        if (r.name.empty()) r.name = t.name;
        r.seconds += t.seconds;   // two accounts that became one
        r.source = source;
    }
    for (auto& [k, r] : out) {
        const uint64_t days = dated.count(k) ? dated.at(k) : 0;
        r.seconds = r.seconds > days + SLACK_S ? r.seconds - days : 0;
    }
    // What that console had itself carried from an earlier one.
    const auto before = from.pack.files.find(in_system(from.system, CARRIED_JSON));
    if (before != from.pack.files.end())
        for (const carried_play::Row& c : carried_play::parse(before->second).rows) {
            const auto a = accounts.names.find(c.account);
            const std::string account = a == accounts.names.end() ? c.account : a->second;
            carried_play::Row& r = out[{ c.title_id, account }];
            r.title_id = c.title_id;
            r.account = account;
            if (r.name.empty()) r.name = c.name;
            r.seconds += c.seconds;
            r.source = source;
        }
    std::vector<carried_play::Row> list;
    for (auto& [k, r] : out)
        if (r.seconds) list.push_back(std::move(r));
    return list;
}

void restore_activity(const Contents& from, const std::string& system, const std::string& into, const Choice& choice, bool as_own,
                      bool same_id, Part& p, bool apply)
{
    const std::string dir = system_dir(into);
    const Rows rows = rows_of(from, system, choice.accounts, p);
    std::vector<activity_log::Row> local;
    activity_archive::load_all(dir + "/activity", &local);
    p.in_backup += rows.count;
    p.overlap_days += activity_log::merge(&local, rows.all, choice.source, false, true).overlap_days;

    // The same console: each row as it was, the imports made there included.
    std::map<std::string, std::vector<activity_log::Row>> groups;
    if (as_own) groups = rows.by_source;
    else if (!rows.all.empty()) groups[choice.source] = rows.all;
    for (const auto& [source, list] : groups) {
        if (apply) {
            const activity_archive::Outcome out = activity_archive::record(dir + "/activity", list, source, true);
            p.changes += out.added;
            if (out.refused) fail(p, out.error);
            p.kept += list.size() - std::min(list.size(), out.added);
        } else {
            const activity_log::MergeStats st = activity_log::merge(&local, list, source, false, true);
            p.changes += st.added;
            p.kept += st.kept;
        }
    }

    std::vector<carried_play::Row> carried;
    if (as_own) {
        const auto it = from.pack.files.find(in_system(system, CARRIED_JSON));
        if (it != from.pack.files.end()) carried = carried_play::parse(it->second).rows;
    } else if (system == from.system) carried = carried_of(from, rows, local, same_id, choice.accounts, choice.source);
    if (carried.empty()) return;
    carried_play::Carried here = carried_play::load(dir);
    if (here.newer) return fail(p, "carried_play.json is a newer version's");
    const size_t had = here.rows.size();
    const size_t added = carried_play::add(here, carried);
    // Said once: the figure of every account, or the accounts' when there is none.
    std::map<std::string, std::pair<uint64_t, uint64_t>> per_title;
    for (size_t i = had; i < here.rows.size(); i++)
        (here.rows[i].account.empty() ? per_title[here.rows[i].title_id].first : per_title[here.rows[i].title_id].second) +=
            here.rows[i].seconds;
    uint64_t total = 0;
    for (const auto& [id, s] : per_title) total += s.first ? s.first : s.second;
    std::string error;
    if (added && apply && !carried_play::save(dir, here, &error)) return fail(p, error);
    p.changes += added;
    p.carried_s += total;
}

// --- the choices per title ----------------------------------------------------------

void restore_owners(const std::string& text, const std::string& dir, const Choice& choice, const Console& here, bool other_system,
                    Part& p, bool apply)
{
    const std::string path = dir + "/" + OWNERS_JSON;
    play_owners::Owners mine = play_owners::parse(read(path));
    if (mine.newer) return fail(p, path + " is a newer version's");
    size_t changes = 0;
    for (const auto& [title, uid] : play_owners::parse(text).by_title) {
        p.in_backup++;
        const auto to = choice.accounts.uids.find(uid);
        // Another system's accounts are not known here: kept as they are when
        // the console is the same.
        std::string account = to != choice.accounts.uids.end() ? to->second : "";
        if (account.empty() && other_system && choice.origin == Origin::Same) account = uid;
        if (account.empty()) {
            klog::debug("backup", "restore: the account of {} is not on this console ({} known)", title_id::text(title), here.accounts.size());
            p.skipped++;
            continue;
        }
        if (play_owners::set(mine, title, account)) changes++;
    }
    if (changes && apply && mine.damaged) paths::put_aside(path);
    if (changes && apply && !write(p, path, play_owners::text(mine))) return;
    p.changes += changes;
}

void restore_names(const std::string& text, const std::string& dir, Part& p, bool apply)
{
    const std::string path = dir + "/" + NAMES_JSON;
    game_names::Names mine = game_names::parse(read(path));
    if (mine.newer) return fail(p, path + " is a newer version's");
    size_t changes = 0;
    for (const auto& [title, name] : game_names::parse(text).by_title) {
        p.in_backup++;
        if (game_names::set(mine, title, name.chosen, name.original)) changes++;
    }
    if (changes && apply && mine.damaged) paths::put_aside(path);
    if (changes && apply && !write(p, path, game_names::text(mine))) return;
    p.changes += changes;
}

void restore_covers(const Contents& from, const std::string& system, const std::string& dir, Part& p, bool apply)
{
    const std::string path = dir + "/" + COVERS_JSON;
    game_covers::Covers mine = game_covers::parse(read(path));
    if (mine.newer) return fail(p, path + " is a newer version's");
    size_t changes = 0;
    for (const auto& [title, cover] : game_covers::parse(old_places::moved_icons(from.pack.files.at(in_system(system, COVERS_JSON)))).by_title) {
        p.in_backup++;
        const auto copy = from.pack.files.find(in_system(system, "covers/" + title_id::text(title) + ".jpg"));
        // A JPEG, and one the screens would read.
        if (copy == from.pack.files.end() || copy->second.size() > game_covers::COPY_MAX_BYTES || !copy->second.starts_with("\xFF\xD8\xFF")) {
            p.skipped++;
            continue;
        }
        const std::string to = game_covers::copy_path(dir, title);
        const auto there = mine.by_title.find(title);
        const bool listed = there != mine.by_title.end() && there->second.picture == cover.picture && there->second.x == cover.x;
        if (listed && read(to) == copy->second) continue;
        // The picture before the list that names it.
        if (apply && !write(p, to, copy->second)) continue;
        game_covers::set(mine, title, cover);
        changes++;
    }
    if (changes && apply && mine.damaged) paths::put_aside(path);
    if (changes && apply && !write(p, path, game_covers::text(mine))) return;
    p.changes += changes;
}

void restore_profiles(const Contents& from, Part& p, bool apply)
{
    const std::string prefix = "profiles/";
    for (auto it = from.pack.files.lower_bound(prefix); it != from.pack.files.end() && it->first.starts_with(prefix); ++it) {
        const std::string name = it->first.substr(prefix.size());
        p.in_backup++;
        nlohmann::json j;
        if (name.find('/') != std::string::npos || !ends_with(name, ".json") || !json_util::parse(it->second, &j) || !j.is_object() ||
            json_util::newer_schema(j, profiles::SCHEMA)) {
            p.skipped++;
            continue;
        }
        const std::string path = paths::profiles_dir() + "/" + name;
        const std::string mine = read(path);
        if (mine == it->second) continue;
        if (json_util::parse(mine, &j) && json_util::newer_schema(j, profiles::SCHEMA)) {
            fail(p, path + " is a newer version's");
            continue;
        }
        if (!apply || write(p, path, it->second)) p.changes++;
    }
}

// Whether a rule applies: an inactive file, or one with no rule left, holds nothing.
bool rules_on(const rules_file::Rules& r)
{
    return r.valid && r.active && (r.week_budget_min > 0 || (r.breaks_interval_min > 0 && r.breaks_pause_min > 0));
}

// The pauses and the weekly budget, on or off as the backup has them; the week
// itself comes with the parental controls, which the console holds.
void restore_rules(const std::string& text, const std::string& dir, const Choice& choice, Part& p, bool apply)
{
    const rules_file::Rules kept = rules_file::parse(text);
    if (!kept.valid) {
        p.skipped++;
        return;
    }
    p.in_backup++;
    const std::string path = dir + "/" + RULES_JSON;
    rules_file::Rules mine = rules_file::parse(read(path));
    if (mine.newer) return fail(p, path + " is a newer version's");
    const bool on = rules_on(kept), was_on = rules_on(mine);
    const bool same = mine.breaks_interval_min == kept.breaks_interval_min && mine.breaks_pause_min == kept.breaks_pause_min &&
                      mine.week_budget_min == kept.week_budget_min && mine.week_first_day == kept.week_first_day;
    if (on == was_on && (same || !on)) return;
    // Turned on here: over the console's week. A file whose rules are off holds
    // the week of the day they were turned off.
    if (!was_on) {
        if (choice.week.size() != 7) return fail(p, "the console's limits cannot be read");
        std::copy(choice.week.begin(), choice.week.end(), mine.nominal);
        mine.valid = true;
    }
    // The consoles linked to this one keep the file on (group.json is there while a link is).
    mine.active = on || (mine.valid && mine.active && !read(dir + "/group.json").empty());
    mine.breaks_interval_min = kept.breaks_interval_min;
    mine.breaks_pause_min = kept.breaks_pause_min;
    mine.week_budget_min = kept.week_budget_min;
    mine.week_first_day = kept.week_first_day;
    if (apply && !write(p, path, rules_file::format(mine))) return;
    p.changes++;
}

// What tells two backups apart but for their dates: each entry's name and
// content, the parental controls without the time they were read at.
std::string print_of(const backup_pack::Pack& pack)
{
    Sha256 sum;
    const auto add = [&sum](const std::string& part) { sum.update(std::to_string(part.size()) + ":" + part); };
    for (const auto& [name, content] : pack.files) {
        add(name);
        nlohmann::json j;
        if (name == "controls.json" && json_util::parse(content, &j) && j.is_object()) {
            j.erase("created");
            add(dump(j));
        } else add(content);
    }
    // A link made or left changes what a restore says.
    if (const auto it = pack.about.find("linked"); it != pack.about.end() && !it->second.empty()) add("linked");
    return sum.hex();
}

// The backup's systems.
std::set<std::string> systems_of(const backup_pack::Pack& pack)
{
    std::set<std::string> out;
    for (auto it = pack.files.lower_bound("systems/"); it != pack.files.end() && it->first.starts_with("systems/"); ++it) {
        const size_t slash = it->first.find('/', 8);
        if (slash != std::string::npos && system_ok(it->first.substr(8, slash - 8))) out.insert(it->first.substr(8, slash - 8));
    }
    return out;
}
}   // namespace

std::string make(const std::tm& now, const std::string& version, const Console& console, const std::string& controls,
                 const std::string& shared, bool before, std::string* error, std::string* print,
                 std::vector<std::string>* parts)
{
    const bool strict = parts != nullptr;
    const Wanted wanted = [parts](const char* id) {
        return !parts || std::find(parts->begin(), parts->end(), id) != parts->end();
    };
    const auto unreadable = [error](const char* what) {
        klog::error("backup", "full backup: {} cannot be read", what);
        if (error) *error = std::string("cannot read ") + what;
        return std::string();
    };
    char created[32];
    std::strftime(created, sizeof created, "%Y-%m-%d %H:%M", &now);
    backup_pack::Pack pack;
    pack.app = APP;
    pack.version = version;
    pack.created = created;
    pack.about = { { "system", console.system }, { "console", console.id }, { "before", before ? "restore" : "" },
                   { "linked", linked_in(console.system) ? "1" : "" } };
    if (wanted(part::SETTINGS)) {
        if (const std::string s = settings_from(shared, console.switch2); !s.empty()) pack.files["settings.json"] = s;
        else if (strict) return unreadable("config.json");
    }
    if (wanted(CONTROLS)) {
        if (!controls.empty()) pack.files["controls.json"] = controls;
        else if (strict) return unreadable("the parental controls");
    }
    if (wanted(part::ACTIVITY) || wanted(part::OWNERS)) pack.files["accounts.json"] = accounts_text(console.accounts);
    if (wanted(part::ACTIVITY)) {
        // An empty list of totals is nothing to back up, once some parts may be left out.
        if (console.totals_ok && (!strict || !console.totals.empty())) pack.files["totals.json"] = totals_text(console.totals);
        else if (strict && !console.totals_ok) return unreadable("the play history");
    }
    const std::vector<std::string> profile_files =
        wanted(part::PROFILES) ? paths::list_files(paths::profiles_dir(), ".json") : std::vector<std::string>{};
    for (const std::string& name : profile_files) {
        if (!backup_pack::safe_name("profiles/" + name)) {
            klog::warn("backup", "full backup: profile {} left out, not a name PlayGuard gives", name);
            continue;
        }
        if (!take(pack, paths::profiles_dir() + "/" + name, "profiles/" + name, error)) return "";
    }
    for (const std::string& system : paths::list_dirs(paths::data_dir() + "/nand"))
        if (system_ok(system) && !take_system(pack, system, wanted, strict, error)) return "";
    if (parts) {
        std::set<std::string> put;
        for (const auto& [name, content] : pack.files)
            if (const char* id = part_of(name)) put.insert(id);
        std::erase_if(*parts, [&put](const std::string& id) { return !put.count(id); });
        if (parts->empty()) {
            klog::info("backup", "full backup not made: nothing in the parts chosen");
            if (error) *error = "nothing to back up in the parts chosen";
            return "";
        }
        // No history and no owner after all: no one to match the accounts with.
        if (!put.count(part::ACTIVITY) && !put.count(part::OWNERS)) pack.files.erase("accounts.json");
        klog::debug("backup", "full backup: {} part(s)", parts->size());
    }
    if (print) *print = print_of(pack);
    const std::string bytes = backup_pack::write(now, pack);
    if (bytes.empty() && error) *error = "too much to keep in one file";
    klog::info("backup", "full backup made: {} files, {} bytes", pack.files.size(), bytes.size());
    return bytes;
}

std::string save(const std::string& bytes, const std::tm& now, bool before, std::string* error)
{
    char stamp[32];
    std::strftime(stamp, sizeof stamp, "%Y%m%d_%H%M%S", &now);
    const std::string stem = paths::full_backups_dir() + "/" + (before ? BEFORE : OWN) + stamp;
    std::string path = stem + ".zip";
    for (int n = 2; paths::exists_or_pending(path) && n < 100; n++) path = stem + "_" + std::to_string(n) + ".zip";
    if (!paths::ensure_dir(paths::full_backups_dir()) || !paths::atomic_write(path, bytes, error)) {
        klog::error("backup", "full backup not written: {}", path);
        if (error && error->empty()) *error = "cannot write " + path;
        return "";
    }
    // Read back: a card that lies is known now, not on the day it is needed.
    std::string back;
    if (!paths::read_file(path, back) || back != bytes) {
        klog::error("backup", "full backup {} does not read back as written, removed", path);
        std::remove(path.c_str());
        if (error) *error = "the SD card did not keep what was written";
        return "";
    }
    klog::info("backup", "full backup written and checked: {} ({} bytes)", path, bytes.size());
    return path;
}

bool is_before(const std::string& name) { return name.starts_with(BEFORE); }

std::vector<std::string> list()
{
    std::vector<std::string> names = paths::list_files(paths::full_backups_dir(), ".zip");
    // By the stamp, whatever comes before it.
    const auto stamp = [](const std::string& n) {
        for (const char* p : { BEFORE, OWN })
            if (n.starts_with(p)) return n.substr(std::string(p).size());
        return n;
    };
    std::sort(names.begin(), names.end(), [&](const std::string& a, const std::string& b) {
        const std::string x = stamp(a), y = stamp(b);
        return x != y ? x > y : a > b;
    });
    return names;
}

size_t prune_before(size_t keep)
{
    size_t seen = 0, gone = 0;
    for (const std::string& name : list())
        if (is_before(name) && ++seen > keep && std::remove((paths::full_backups_dir() + "/" + name).c_str()) == 0) gone++;
    if (gone) klog::info("backup", "{} old state(s) kept before a restore removed", gone);
    return gone;
}

std::vector<std::string> parts_of(const std::string& file)
{
    if (file == "accounts.json") return { part::ACTIVITY, part::OWNERS };   // whom the history and the homebrews are matched to
    if (const char* id = part_of(file)) return { id };
    return {};
}

backup_pack::Status open(const std::string& bytes, Contents* out)
{
    Contents c;
    const backup_pack::Status st = backup_pack::read(bytes, APP, &c.pack);
    if (st != backup_pack::Status::Ok) return st;
    c.created = c.pack.created;
    c.system = c.pack.about["system"];
    if (!system_ok(c.system)) c.system.clear();
    c.console.system = c.system;
    c.console.id = c.pack.about["console"];
    const nlohmann::json accounts = document(c.pack, "accounts.json");
    if (const nlohmann::json* list = json_util::array_at(accounts, "accounts"))
        for (const nlohmann::json& a : *list) {
            Account one{ json_util::string_at(a, "uid"), json_util::string_at(a, "nickname") };
            if (hex(one.uid, 32, true) && one.nickname.size() <= activity_log::MAX_ACCOUNT) c.console.accounts.push_back(std::move(one));
        }
    const nlohmann::json totals = document(c.pack, "totals.json");
    if (const nlohmann::json* list = json_util::array_at(totals, "titles")) {
        c.console.totals_ok = true;
        for (const nlohmann::json& t : *list) {
            Total one{ json_util::string_at(t, "title_id"), json_util::string_at(t, "name"), json_util::string_at(t, "account"),
                       positive(t, "seconds"), (uint32_t)std::min<uint64_t>(positive(t, "launches"), UINT32_MAX), positive(t, "first"),
                       positive(t, "last") };
            if (hex(one.title_id, 16, false)) c.console.totals.push_back(std::move(one));
        }
    }
    if (const auto it = c.pack.files.find("controls.json"); it != c.pack.files.end()) c.controls = it->second;
    c.settings = document(c.pack, "settings.json").is_object();
    c.linked = c.pack.about["linked"] == "1";
    klog::info("backup", "full backup of {} opened: version {}, system {}, {} account(s), {} total(s), {}", c.created, c.pack.version,
               c.system, c.console.accounts.size(), c.console.totals.size(), c.linked ? "linked consoles" : "no linked console");
    *out = std::move(c);
    return backup_pack::Status::Ok;
}

bool needs_relink(const Contents& from, const Console& here)
{
    return from.linked && !linked_in(here.system);
}

Origin origin(const Contents& from, const Console& here)
{
    if (from.console.id.empty() || here.id.empty()) return Origin::Unknown;
    if (from.console.id != here.id) return Origin::Other;
    if (from.system != here.system) return Origin::Same;   // its totals are another system's
    // No play history in it (left out of the backups): nothing a reset would change.
    bool history = false;
    for (const auto& [name, content] : from.pack.files)
        if (const char* id = part_of(name); id && std::string(id) == part::ACTIVITY) history = true;
    if (!history) return Origin::Same;
    if (!from.console.totals_ok || !here.totals_ok) return Origin::Unknown;
    std::map<std::string, uint64_t> now;
    for (const Total& t : here.totals)
        if (t.account.empty()) now[t.title_id] = t.seconds;
    for (const Total& t : from.console.totals)
        if (t.account.empty() && now[t.title_id] + SLACK_S < t.seconds) {
            klog::info("backup", "the console now counts {} s of {}, the backup {}: its play data started again", now[t.title_id],
                       t.title_id, t.seconds);
            return Origin::Reset;
        }
    return Origin::Same;
}

Accounts match_accounts(const Contents& from, const Console& here, const std::map<std::string, std::string>& chosen)
{
    Accounts out;
    for (const Account& a : from.console.accounts) {
        const Account* to = nullptr;
        if (const auto c = chosen.find(a.nickname); c != chosen.end()) {
            for (const Account& h : here.accounts)
                if (h.nickname == c->second) to = &h;
        } else {
            for (const Account& h : here.accounts)
                if (h.uid == a.uid) to = &h;
            if (!to)
                for (const Account& h : here.accounts)
                    if (h.nickname == a.nickname) to = &h;
        }
        if (!to) continue;
        out.names[a.nickname] = to->nickname;
        out.uids[a.uid] = to->uid;
    }
    return out;
}

const std::vector<std::string>& part_ids()
{
    static const std::vector<std::string> ids = { part::ACTIVITY, CONTROLS,    part::RULES,  part::PROFILES,
                                                  part::SETTINGS, part::NAMES, part::COVERS, part::OWNERS };
    return ids;
}

std::vector<Held> holds(const std::string& bytes)
{
    backup_pack::Pack pack;
    if (backup_pack::read(bytes, APP, &pack) != backup_pack::Status::Ok) return {};
    std::map<std::string, Held> found;
    std::set<std::string> days;
    uint64_t accounts = 0;
    for (const auto& [name, content] : pack.files) {
        if (name == "accounts.json") accounts = content.size();
        const char* id = part_of(name);
        if (!id) continue;
        const std::string file = name.substr(name.rfind('/') + 1);
        size_t count = 0;
        if (name.starts_with("profiles/") || name.find("/covers/") != std::string::npos) count = 1;
        else if (name.find("/activity/") != std::string::npos) {
            activity_log::Document doc;
            if (activity_log::parse_json(content, &doc) == activity_log::Status::Ok)
                for (const activity_log::Row& row : doc.rows) days.insert(row.date);
        } else if (file == NAMES_JSON) count = game_names::parse(content).by_title.size();
        else if (file == OWNERS_JSON) count = play_owners::parse(content).by_title.size();
        Held& held = found[id];
        held.id = id;
        held.count += count;
        held.bytes += content.size();
    }
    if (const auto it = found.find(part::ACTIVITY); it != found.end()) {
        it->second.count = days.size();
        it->second.bytes += accounts;
    }
    std::vector<Held> out;
    for (const std::string& id : part_ids())
        if (const auto it = found.find(id); it != found.end()) out.push_back(it->second);
    return out;
}

Report restore(const Contents& from, const Console& here, const Choice& choice, const std::set<std::string>& parts, bool apply)
{
    Report report;
    const std::set<std::string> systems = systems_of(from.pack);
    const bool same = choice.origin == Origin::Same;
    for (const std::string& system : systems) {
        // The backup has nothing of the system that runs now (a console with
        // no emuMMC, say): what its own system had comes here, as an import.
        const bool moved = system == from.system && !systems.count(here.system);
        const std::string into = moved ? here.system : system;
        const std::string dir = system_dir(into);
        const auto has = [&](const char* id, const char* name) {
            return parts.count(id) && from.pack.files.count(in_system(system, name));
        };
        klog::debug("backup", "restore: system {} into {} ({})", system, into, apply ? "written" : "counted");
        if (parts.count(part::ACTIVITY)) {
            Part p;
            restore_activity(from, system, into, choice, same && !moved, choice.origin == Origin::Reset && !moved, p, apply);
            if (p.in_backup || p.changes || p.skipped) {
                Part& sum = report[part::ACTIVITY];
                sum.in_backup += p.in_backup;
                sum.changes += p.changes;
                sum.kept += p.kept;
                sum.skipped += p.skipped;
                sum.overlap_days += p.overlap_days;
                sum.carried_s += p.carried_s;
                if (sum.error.empty()) sum.error = p.error;
            }
        }
        if (has(part::OWNERS, OWNERS_JSON))
            restore_owners(from.pack.files.at(in_system(system, OWNERS_JSON)), dir, choice, here, into != here.system,
                           report[part::OWNERS], apply);
        if (has(part::NAMES, NAMES_JSON)) restore_names(from.pack.files.at(in_system(system, NAMES_JSON)), dir, report[part::NAMES], apply);
        if (has(part::COVERS, COVERS_JSON)) restore_covers(from, system, dir, report[part::COVERS], apply);
        if (into == here.system && has(part::RULES, RULES_JSON))
            restore_rules(from.pack.files.at(in_system(system, RULES_JSON)), dir, choice, report[part::RULES], apply);
    }
    if (parts.count(part::PROFILES)) {
        Part p;
        restore_profiles(from, p, apply);
        if (p.in_backup) report[part::PROFILES] = p;
    }
    if (parts.count(part::SETTINGS) && from.settings) {
        Part& p = report[part::SETTINGS];
        p.in_backup = document(from.pack, "settings.json").size() - 1;   // less its schema
        if (settings_into(choice.shared, from.pack.files.at("settings.json"), &p.changes, here.switch2).empty()) fail(p, "config.json is not read");
    }
    for (const auto& [id, p] : report)
        klog::info("backup", "restore: {}: {} in the backup, {} {}, {} kept, {} left out{}", id, p.in_backup, p.changes,
                   apply ? "changed" : "to change", p.kept, p.skipped, p.error.empty() ? "" : ", " + p.error);
    return report;
}

std::string settings_from(const std::string& shared, bool switch2)
{
    nlohmann::json j;
    if (!json_util::parse(shared, &j) || !j.is_object() || json_util::newer_schema(j, config::SCHEMA)) return "";
    nlohmann::json out = { { "schema", SCHEMA } };
    for (const char* key : SETTING_KEYS)
        if (const auto it = j.find(key); it != j.end() && !(switch2 && switch1_only(key))) out[key] = *it;
    if (const nlohmann::json* extra = json_util::object_at(j, LOOK_EXTRA)) out[LOOK_EXTRA] = *extra;
    return dump(out);
}

std::string settings_into(const std::string& current, const std::string& kept, size_t* changes, bool switch2)
{
    size_t n = 0;
    nlohmann::json j, k;
    if (!json_util::parse(current, &j) || !j.is_object() || json_util::newer_schema(j, config::SCHEMA)) return "";
    if (!json_util::parse(kept, &k) || !k.is_object() || json_util::newer_schema(k, SCHEMA)) return "";
    for (const char* key : SETTING_KEYS)
        if (const auto it = k.find(key); it != k.end() && !(switch2 && switch1_only(key)) && (!j.contains(key) || j[key] != *it)) {
            klog::verbose("backup", "setting {} differs", key);
            j[key] = *it;
            n++;
        }
    const nlohmann::json* extra = json_util::object_at(k, LOOK_EXTRA);
    const nlohmann::json* mine  = json_util::object_at(j, LOOK_EXTRA);
    if (extra && !json_util::newer_schema(*extra, ui::EXTRA_SCHEMA) && !(mine && json_util::newer_schema(*mine, ui::EXTRA_SCHEMA)))
        if (const nlohmann::json* values = json_util::object_at(*extra, "values")) {
            nlohmann::json section = mine ? *mine : nlohmann::json{ { "schema", ui::EXTRA_SCHEMA } };
            if (!json_util::object_at(section, "values")) section["values"] = nlohmann::json::object();
            for (const auto& item : values->items()) {
                nlohmann::json& to = section["values"][item.key()];
                if (to == item.value()) continue;
                to = item.value();
                n++;
            }
            j[LOOK_EXTRA] = section;
        }
    if (changes) *changes = n;
    return dump(j);
}

}   // namespace full_backup

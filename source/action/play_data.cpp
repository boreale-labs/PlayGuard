// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/play_data.hpp"

#include <aurore.hpp>
#include <cstdlib>
#include <format>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <vector>

#include "core/owned_log.h"
#include "util/activity_archive.hpp"
#include "util/carried_play.hpp"
#include "util/homebrew_view.hpp"
#include "util/paths.hpp"
#include "util/play_cache.hpp"
#include "action/first_read.hpp"
#include "action/game_rename.hpp"
#include "action/homebrews.hpp"
#include "action/play_journal_flow.hpp"
#include "action/title_names.hpp"
#include "util/number.hpp"
#include "util/system_titles.hpp"
#include "util/title_id.hpp"
#include "util/klog.hpp"

namespace play_data
{

namespace
{
struct Entry
{
    std::shared_ptr<const PlayStats> stats;
    // The dated archive's figures for this account (Year, History), built
    // after each read and after an import; null until then.
    std::shared_ptr<const activity_history::History> history;
    bool        has_account = false;   // a read of this run told whose nickname `nickname` is
    std::string nickname;
    std::chrono::steady_clock::time_point read_at;   // never fresh when from the SD card
    bool busy = false;
    // The account's hours with the homebrews given to it, and which these
    // were: read with its data, null when it has none or they could not be.
    std::shared_ptr<const OwnedLog> owned_log;
    std::set<uint64_t> owned;
    // Every account's entry alone: each account's time per day as published,
    // and who had which homebrew then.
    std::shared_ptr<const account_time::Days> days;
    std::map<uint64_t, Key> days_given;
    // What shown() made last, and from what.
    struct
    {
        std::shared_ptr<const PlayStats> made, base, all;
        std::shared_ptr<const OwnedLog> log;
        unsigned version = 0;
    } view;
};
std::map<Key, Entry> s_entries;
std::map<int, std::function<void()>> s_listeners;
bool s_first_asked = false;   // every account's first read of the run (first_read)
int s_next_id = 1;

// What each cache file holds, as a hash of its encoding without the time of
// the read (which changes at every read): a read that found the same is not
// written again. Read by save(), off the UI thread.
std::mutex s_saved_lock;
std::map<Key, size_t> s_saved;

size_t content_hash(const PlayStats& stats)
{
    // `now` only moves the day windows at the next start (shift_days): an
    // older one of the same day, with the same windows, shifts them the same.
    auto copy = std::make_unique<PlayStats>(stats);
    copy->now = 0;
    return std::hash<std::string>()(play_cache::encode(*copy));
}

std::string cache_file(const Key& key)
{
    return paths::nand_cache_dir() + "/activity_" + (key.empty() ? std::string("all") : key) + ".bin";
}

// Local days between two user-clock times, or 0 when the time zone cannot say.
int days_between(u64 from, u64 to)
{
    const TimeRule* rule = time_console_rule();
    LocalTime a, b;
    if (!rule || !rule->to_local(rule->ctx, from, &a) || !rule->to_local(rule->ctx, to, &b)) return 0;
    return (int)(calendar_days_from_civil(b.year, b.month, b.day) - calendar_days_from_civil(a.year, a.month, a.day));
}

// `key`'s entry; the first time, the last run's read from the SD card, its
// day windows moved to today. Shown at once, read again as soon as asked.
Entry& entry(const Key& key)
{
    auto it = s_entries.find(key);
    if (it != s_entries.end()) return it->second;
    Entry& e = s_entries[key];
    std::string bytes;
    if (!paths::read_file(cache_file(key), bytes)) return e;
    auto data = std::make_shared<PlayStats>();
    if (!play_cache::decode(bytes, *data)) return e;
    {
        std::lock_guard<std::mutex> lock(s_saved_lock);
        s_saved[key] = content_hash(*data);
    }
    u64 now = 0;
    time_local_now(&now, nullptr);
    if (now) play_cache::shift_days(*data, days_between(data->now, now));
    klog::debug("play", "cache of {} read from the SD card, {} games", key.empty() ? "every account" : "one account", (size_t)data->count);
    e.stats   = data;
    e.read_at = std::chrono::steady_clock::time_point::min();
    return e;
}

void on_name(void*, u32 done, u32 total, const GameStat* g)
{
    first_read::step(first_read::Read::PLAY, done, total, g->app_id, g->name);
}

void save(const Key& key, const PlayStats& stats)
{
    if (R_FAILED(stats.rc)) return;   // nothing worth keeping
    // Read every 5 min: most reads find what the file already holds (unless
    // Clear the cache removed it since).
    const size_t hash = content_hash(stats);
    {
        std::lock_guard<std::mutex> lock(s_saved_lock);
        const auto it = s_saved.find(key);
        if (it != s_saved.end() && it->second == hash && paths::exists_or_pending(cache_file(key))) return;
    }
    std::string error;
    if (!paths::ensure_dir(paths::nand_cache_dir()) ||
        !paths::atomic_write(cache_file(key), play_cache::encode(stats), &error)) {
        aurore::Logger::warning("play_data: cache not saved: {}", error);
        return;
    }
    std::lock_guard<std::mutex> lock(s_saved_lock);
    s_saved[key] = hash;
}

bool local_today(u64 now, date::Ymd* out)
{
    const TimeRule* rule = time_console_rule();
    LocalTime today;
    if (!rule || !rule->to_local(rule->ctx, now, &today)) return false;
    *out = date::Ymd{ today.year, today.month, today.day };
    return true;
}

// Off the UI thread: `rows` (the complete days of a fresh read, none after an
// import) into the year files (util/activity_archive), then the archive's
// figures for `account` read, kept for `key`, and the listeners told.
void update_archive(const Key& key, const std::string& account, const date::Ymd& today, std::vector<activity_log::Row> rows)
{
    aurore::async([key, account, today, rows = std::move(rows), homebrew = homebrews::for_history(key)]() {
        const std::string dir = paths::nand_dir() + "/activity";
        if (!rows.empty()) {
            const activity_archive::Outcome out = activity_archive::record(dir, rows);
            if (out.refused) aurore::Logger::warning("play_data: activity archive: {}", out.error);
        }
        std::vector<activity_log::Row> all;
        activity_archive::load_all(dir, &all);
        auto history = std::make_shared<const activity_history::History>(activity_history::build(all, account, today, homebrew, carried_play::load(paths::nand_dir()).rows));
        if (playstats_cancelled()) return;
        aurore::sync([key, history]() {
            s_entries[key].history = history;
            notify();
        });
    });
}

// A fresh read's complete days go into the archive. Names are read here:
// title_names is for the UI thread.
void archive_days(const Key& key, const PlayStats& stats, const std::string& account)
{
    date::Ymd today;
    if (!local_today(stats.now, &today)) return;
    std::vector<activity_log::Row> rows;
    if (activity_archive::recordable(stats))
        rows = activity_archive::day_rows(stats, today, account, [](const GameStat& g) { return known_name(g); });
    update_archive(key, account, today, std::move(rows));
}

void reload_history(const Key& key, const Entry& e)
{
    date::Ymd today;
    if (e.has_account && e.stats && local_today(e.stats->now, &today)) update_archive(key, e.nickname, today, {});
}
}   // namespace

Key key_of(const PlayAccount* account)
{
    if (!account) return "";
    return title_id::text(account->uid[0]) + title_id::text(account->uid[1]);
}

std::shared_ptr<const PlayStats> latest(const Key& key)
{
    Entry& e = entry(key);
    // A read kept past midnight: its "today" is yesterday. Moved to today
    // here, in the one place every screen and the sync read it from (a copy:
    // whoever holds the older read keeps it).
    if (e.stats && e.stats->windows_ok) {
        u64 now = 0;
        if (time_local_now(&now, nullptr) && now) {
            const int days = days_between(e.stats->now, now);
            if (days > 0) {
                auto moved = std::make_shared<PlayStats>(*e.stats);
                if (play_cache::advance(*moved, days, now)) {
                    klog::debug("play", "midnight passed: the read moved {} day(s) to today", days);
                    e.stats = moved;
                    if (e.days) {
                        auto later = std::make_shared<account_time::Days>(*e.days);
                        account_time::shift(*later, days);
                        e.days = later;
                    }
                }
            }
        }
    }
    return e.stats;
}

std::shared_ptr<const PlayStats> shown(const Key& key)
{
    const std::shared_ptr<const PlayStats> base = latest(key);
    if (!base) return base;
    const std::shared_ptr<const PlayStats> all = key.empty() ? base : latest("");
    Entry& e = entry(key);
    const std::set<uint64_t> owned = homebrews::owned(key);
    // Read for the homebrews it has now, or not at all.
    const std::shared_ptr<const OwnedLog> log = e.owned == owned ? e.owned_log : nullptr;
    auto& v = e.view;
    if (v.made && v.base == base && v.all == all && v.log == log && v.version == homebrews::version()) return v.made;
    auto made = std::make_shared<PlayStats>();
    homebrew_view::show(*base, all.get(), owned, log.get(), homebrews::groups(), *made);
    klog::debug("play", "figures shown for {}: {} title(s) of {}, {} homebrew(s) given to it", key.empty() ? "every account" : "one account",
                (size_t)made->count, (size_t)base->count, owned.size());
    v = { made, base, all, log, homebrews::version() };
    return made;
}

std::shared_ptr<const account_time::Days> account_days()
{
    const Key every;
    latest(every);   // moved to today, when midnight passed
    const Entry& e = entry(every);
    return e.days_given == homebrews::given() ? e.days : nullptr;
}

void owners_changed(const std::vector<Key>& keys)
{
    for (const Key& key : keys) {
        auto it = s_entries.find(key);
        // Read again by the next screen that shows it.
        if (!key.empty() && it != s_entries.end()) it->second.read_at = std::chrono::steady_clock::time_point::min();
    }
    reload_history();
    notify();
    fetch(nullptr);   // the time per account the link to Home Assistant publishes
}

std::shared_ptr<const activity_history::History> history(const Key& key)
{
    auto it = s_entries.find(key);
    return it == s_entries.end() ? nullptr : it->second.history;
}

void reload_history()
{
    for (const auto& [key, e] : s_entries) reload_history(key, e);
}

bool fresh(const Key& key, std::chrono::seconds max_age)
{
    const Entry& e = entry(key);
    return e.stats && e.read_at != std::chrono::steady_clock::time_point::min() &&
           std::chrono::steady_clock::now() - e.read_at < max_age;
}

bool busy(const Key& key)
{
    auto it = s_entries.find(key);
    return it != s_entries.end() && it->second.busy;
}

void fetch(const PlayAccount* account)
{
    const Key key = key_of(account);
    Entry& e = entry(key);
    if (e.busy) {
        klog::verbose("play", "read already running");
        return;
    }
    e.busy = true;
    const bool one = account != nullptr;
    klog::debug("play", "reading the play log ({})", account ? "one account" : "every account");
    const PlayAccount who = one ? *account : PlayAccount{};
    // The last read (this run's, or the SD card's): the names it holds are
    // not read from each game again.
    const std::shared_ptr<const PlayStats> known = e.stats;
    // The homebrews given to the account: their figures are in every
    // account's read, asked for too when it is old; their hours are read here.
    const std::set<uint64_t> owned = homebrews::owned(key);
    if (!owned.empty() && !fresh("", std::chrono::minutes(1)) && !busy("")) fetch(nullptr);
    std::string owners;
    std::map<uint64_t, Key> given;
    if (!one) {
        u64 now = 0;
        date::Ymd today;
        const bool dated = time_local_now(&now, nullptr) && now && local_today(now, &today);
        owners = homebrews::owners_text(dated ? date::format(today) : "");
        given  = homebrews::given();
    }
    const bool watched = !one && !s_first_asked;
    if (watched) {
        s_first_asked = true;
        first_read::begin(first_read::Read::PLAY, known ? known->count : 0);
    }
    aurore::async([key, one, who, known, owned, owners, given, watched]() {
        auto data = std::make_shared<PlayStats>();
        playstats_remember(known.get());
        const auto started = std::chrono::steady_clock::now();
        playstats_fetch_watched(data.get(), one ? &who : nullptr, watched ? on_name : nullptr, nullptr);
        if (watched) first_read::end(first_read::Read::PLAY);
        klog::debug("play", "play log read in {} ms: rc {:#010x}, {} games", (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - started).count(), (unsigned)data->rc, (size_t)data->count);
        std::shared_ptr<const account_time::Days> days;
        if (!one && R_SUCCEEDED(data->rc)) days = std::make_shared<const account_time::Days>(account_time::read(owners));
        std::shared_ptr<OwnedLog> log;
        if (!owned.empty()) {
            log = std::make_shared<OwnedLog>();
            const std::vector<uint64_t> ids(owned.begin(), owned.end());
            const Result rc = owned_log_read(&who, ids.data(), ids.size(), log.get());
            klog::debug("play", "hours with {} homebrew(s) given to the account: rc {:#010x}, {} session(s)", ids.size(), (unsigned)rc,
                        log->hours.sessions);
            if (R_FAILED(rc)) {
                klog::warn("play", "hours of the account's homebrews not read (0x{:08X})", (unsigned)rc);
                log.reset();
            }
        }
        // Quitting: cut short, so neither kept nor shown.
        if (playstats_cancelled()) return;
        if (data->approximate) aurore::Logger::info("play_data: only the newest part of the log was read (clock set back?)");
        // Kept for the next run from here, off the UI thread: a slow SD card
        // must not hold a frame (one file per account, one read at a time).
        save(key, *data);
        aurore::sync([key, data, one, who, log, owned, days, given]() {
            title_names::learn(*data);   // the forwarders' names, kept for when they are gone
            Entry& done = s_entries[key];
            done.has_account = true;
            done.nickname    = one ? std::string(who.nickname) : std::string();
            done.busy      = false;
            done.stats     = data;
            done.owned_log = log;
            done.owned     = owned;
            done.days      = days;
            done.days_given = given;
            // Given to another meanwhile: read again when next shown.
            done.read_at = owned == homebrews::owned(key) ? std::chrono::steady_clock::now()
                                                          : std::chrono::steady_clock::time_point::min();
            archive_days(key, *data, done.nickname);
            if (key.empty()) play_journal_flow::after_read(*data);   // the older days, when due
            // The accounts read before it know the homebrews only now.
            if (key.empty())
                for (auto& [other, theirs] : s_entries)
                    if (!homebrews::owned(other).empty()) reload_history(other, theirs);
            notify();
            if (key.empty()) homebrews::settle();   // a forwarder made again is known only now
            if (key.empty() && given != homebrews::given()) fetch(nullptr);   // given to another meanwhile
        });
    });
}

void notify()
{
    // A copy: a listener may unlisten (its tab closed) while called.
    const auto listeners = s_listeners;
    for (const auto& l : listeners) l.second();
}

int listen(std::function<void()> on_read)
{
    const int id = s_next_id++;
    s_listeners[id] = std::move(on_read);
    return id;
}

void unlisten(int id)
{
    s_listeners.erase(id);
}

std::string system_name(u64 app_id)
{
    const char* key = system_titles::key(app_id);
    if (key) return aurore::getStr("playguard/system_titles/" + std::string(key));
    // An applet this build does not know (a newer firmware's): named
    // generically with its ID, never left to read as a deleted game.
    if (system_titles::is_applet(app_id))
    {
        const std::string id = title_id::text(app_id);
        klog::verbose("play", "title {} is an unlisted system applet, named generically", id);
        return aurore::getStr("playguard/system_titles/unknown", id);
    }
    return "";
}

namespace
{
// A title with no name of its own (its control data gone or unreadable): a
// system program's, else the one recorded (a forwarder deleted since), else
// "Homebrew (<ID>)" for a homebrew; "" for a game.
std::string fallback_name(u64 app_id, const std::string& id)
{
    const std::string system = system_name(app_id);
    if (!system.empty()) return system;
    const std::string kept = title_names::recorded(app_id);
    if (!kept.empty()) return kept;
    const SyncTitleKind kind = title_names::kind(app_id);
    if (kind == SyncTitle_PlayGuard) return "PlayGuard";   // its own forwarder
    if (kind == SyncTitle_Homebrew) return aurore::getStr("playguard/games/homebrew_unnamed", id);
    return "";
}
}   // namespace

std::string unnamed(const std::string& id)
{
    const std::string name = fallback_name(number::parse<uint64_t>(id, 16).value_or(0), id);
    return name.empty() ? aurore::getStr("playguard/games/unnamed", id) : name;
}

std::string known_name(const GameStat& g)
{
    if (g.name[0]) return g.name;
    const std::string system = system_name(g.app_id);
    return system.empty() ? title_names::recorded(g.app_id) : system;
}

std::string installed_name(const GameFacts& g)
{
    const std::string chosen = game_rename::chosen(g.app_id, g.name);
    if (!chosen.empty()) return chosen;
    return g.name[0] ? std::string(g.name) : unnamed(title_id::text(g.app_id));
}

std::string game_name(const GameStat& g)
{
    const std::string chosen = game_rename::chosen(g.app_id, known_name(g));
    return chosen.empty() ? own_name(g) : chosen;
}

std::string own_name(const GameStat& g)
{
    if (g.name[0]) return g.name;
    const std::string id = title_id::text(g.app_id);
    const std::string name = fallback_name(g.app_id, id);
    return name.empty() ? aurore::getStr("playguard/activity/deleted_game", id) : name;
}

const std::vector<PlayAccount>& accounts()
{
    // Kept only once the console has answered: a failed read is asked again
    // by the next call, not frozen as "no account" until the app restarts.
    static bool read = false;
    static std::vector<PlayAccount> list;
    if (read) return list;
    PlayAccount buf[PLAYSTATS_MAX_ACCOUNTS];
    Result rc = 0;
    const size_t n = playstats_accounts(buf, PLAYSTATS_MAX_ACCOUNTS, &rc);
    if (R_FAILED(rc)) {
        aurore::Logger::error("play_data: accounts not listed (0x{:08X}), will be asked again", (unsigned)rc);
        return list;
    }
    list.assign(buf, buf + n);
    read = true;
    aurore::Logger::debug("play_data: {} account(s) listed", n);
    return list;
}

uint64_t today_total_s(const PlayStats& stats)
{
    uint64_t total = 0;
    for (uint32_t i = 0; i < stats.count; i++) total += stats.games[i].today_s;
    return total;
}

}   // namespace play_data

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/group_activity.hpp"

#include <aurore.hpp>

#include <algorithm>
#include <chrono>
#include <format>
#include <map>
#include <set>

#include "action/linked_flow.hpp"
#include "action/play_data.hpp"
#include "core/local_time.h"
#include "util/activity_archive.hpp"
#include "util/date.hpp"
#include "util/group_history_store.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/title_id.hpp"

using namespace aurore::literals;

namespace group_activity
{

namespace
{
std::shared_ptr<const Data> s_latest;
bool s_busy = false;
unsigned s_generation = 0;   // drop() makes a read in flight stale
std::vector<std::function<void()>> s_waiting;

std::string uid_text(uint64_t a, uint64_t b)
{
    return std::format("{:016x}{:016x}", a, b);
}

std::string lower(std::string s)
{
    for (char& c : s)
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    return s;
}

std::string key_of_id(uint64_t app_id)
{
    return game_key(lower(title_id::text(app_id)), "");
}

// What of this console is read on the UI thread.
struct Mine
{
    std::shared_ptr<const PlayStats> stats;
    std::shared_ptr<const account_time::Days> accounts;
    std::map<std::string, std::string> names;       // game key -> name
    std::map<std::string, std::string> nicknames;   // uid -> nickname
};

// The persons to choose from: the matched ones, then the accounts alone.
std::vector<Person> persons_of(const linked_flow::People& people)
{
    std::vector<Person> out;
    for (const people_logic::Person& p : people.view.persons) {
        Person q{ p.name, {} };
        for (const people_logic::Account& a : p.accounts) q.who.accounts.insert({ a.console, lower(a.uid) });
        out.push_back(std::move(q));
    }
    std::vector<people_logic::Account> alone = people.view.unmatched;
    alone.insert(alone.end(), people.view.apart.begin(), people.view.apart.end());
    std::map<std::string, int> seen;
    for (const Person& p : out) seen[p.name]++;
    for (const people_logic::Account& a : alone) seen[a.name]++;
    for (const people_logic::Account& a : alone) {
        std::string name = a.name.empty() ? "playguard/linked/people/unnamed"_i18n : a.name;
        // Two of one name are told apart by their console.
        if (seen[a.name] > 1) {
            const auto it = people.consoles.find(a.console);
            name += " · " + (a.console == people.self ? "playguard/linked/people/here"_i18n
                                                      : it != people.consoles.end() ? it->second : std::string());
        }
        out.push_back({ name, { { { a.console, lower(a.uid) } } } });
    }
    return out;
}

// Off the UI thread: this console's history and today's read.
void fill_self(Console& c, const Mine& mine, int64_t today, bool* history_read)
{
    c.names = mine.names;
    c.accounts = mine.nicknames;
    std::vector<activity_log::Row> rows;
    const activity_archive::Outcome read = activity_archive::load_all(paths::nand_dir() + "/activity", &rows);
    *history_read = read.refused == 0;
    if (read.refused) klog::warn("group", "{} year file(s) of the history not read: {}", read.refused, read.error);
    // Several titles may be one figure (the homebrews): added up, then set.
    std::map<std::pair<int64_t, std::pair<std::string, std::string>>, uint64_t> figures;
    size_t imports = 0;
    for (const activity_log::Row& r : rows) {
        if (activity_history::is_import(r.source)) {
            imports++;
            continue;
        }
        int64_t day = 0;
        if (!date::day_number(r.date, &day)) continue;
        const std::string game = game_key(r.title_id, r.name);
        if (!r.name.empty() && game != HOMEBREW && !c.names.count(game)) c.names[game] = r.name;
        figures[{ day, { game, r.account.empty() ? std::string() : c.uid_of(r.account) } }] += r.seconds;
    }
    for (const auto& [key, seconds] : figures) set_self(c, key.first, key.second.first, key.second.second, seconds);
    klog::debug("group", "this console's history: {} row(s), {} imported one(s) left out, {} day(s)", rows.size(), imports, c.days.size());

    // The last seven days as the console tells them now.
    if (mine.stats && mine.stats->windows_ok) {
        std::map<std::pair<int, std::string>, uint64_t> now;
        for (uint32_t i = 0; i < mine.stats->count; i++) {
            const GameStat& g = mine.stats->games[i];
            for (int k = 0; k < 7; k++)
                if (g.day_s[k]) now[{ k, key_of_id(g.app_id) }] += g.day_s[k];
        }
        for (const auto& [key, seconds] : now) set_self(c, today - key.first, key.second, "", seconds);
    }
    if (mine.accounts && mine.accounts->known)
        for (const PlayLogAccountDays& a : mine.accounts->shared)
            for (int k = 0; k < 7; k++)
                if (a.day_s[k]) c.days[today - k].totals[uid_text(a.uid[0], a.uid[1])] = a.day_s[k];
}
}   // namespace

bool available()
{
    return linked_flow::recent().linked > 0;
}

std::shared_ptr<const Data> latest()
{
    return s_latest;
}

void drop()
{
    klog::debug("group", "the group's activity forgotten");
    s_latest.reset();
    s_generation++;
}

void fetch(std::function<void()> done)
{
    s_waiting.push_back(std::move(done));
    if (s_busy) {
        klog::verbose("group", "the group's activity is being read already");
        return;
    }
    s_busy = true;
    const auto started = std::chrono::steady_clock::now();

    u64 now = 0;
    LocalTime local{};
    const bool dated = time_local_now(&now, &local) && now;
    const int64_t today = dated ? date::days_from_civil({ local.year, local.month, local.day }) : 0;
    const linked_flow::Status st = linked_flow::status();
    const linked_flow::People people = linked_flow::people(st);

    auto data = std::make_shared<Data>();
    data->today = today;
    data->persons = persons_of(people);
    Console self;
    self.id = st.self;
    self.self = true;
    data->consoles.push_back(std::move(self));
    for (const linked_logic::Console& k : st.consoles) {
        if (k.status != linked_logic::Status::Linked) continue;
        Console c;
        c.id = k.id;
        c.name = linked_flow::name_of(k);
        c.online = k.online;
        data->consoles.push_back(std::move(c));
    }

    Mine mine;
    mine.stats = play_data::latest("");
    mine.accounts = play_data::account_days();
    for (const PlayAccount& a : play_data::accounts()) mine.nicknames[uid_text(a.uid[0], a.uid[1])] = a.nickname;
    if (mine.stats)
        for (uint32_t i = 0; i < mine.stats->count; i++) {
            const GameStat& g = mine.stats->games[i];
            const std::string key = key_of_id(g.app_id);
            if (key != HOMEBREW) mine.names[key] = play_data::game_name(g);
        }

    const unsigned generation = s_generation;
    klog::debug("group", "reading the group's activity ({} console(s), {} person(s), dated {})", data->consoles.size(), data->persons.size(), dated);
    aurore::async([data, mine = std::move(mine), today, dated, generation, started]() {
        if (dated) {
            fill_self(data->consoles[0], mine, today, &data->history_read);
            for (size_t i = 1; i < data->consoles.size(); i++) group_history_store::read_peer(data->consoles[i], today);
        }
        aurore::sync([data, generation, started]() {
            s_busy = false;
            std::vector<std::function<void()>> waiting;
            waiting.swap(s_waiting);
            if (generation != s_generation) {
                klog::debug("group", "the group changed while its activity was read: dropped");
            } else {
                s_latest = data;
                klog::info("group", "group activity read in {} ms",
                           std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - started).count());
            }
            for (const auto& f : waiting)
                if (f) f();
        });
    });
}

}   // namespace group_activity

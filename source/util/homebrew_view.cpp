// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/homebrew_view.hpp"

#include <algorithm>
#include <cstring>

namespace homebrew_view
{

namespace
{
void add(GameStat& to, const GameStat& from)
{
    if (from.totals_ok) {
        to.totals_ok = true;
        to.total_s += from.total_s;
        to.launches += from.launches;
        if (from.first_played && (!to.first_played || from.first_played < to.first_played)) to.first_played = from.first_played;
        to.last_played = std::max(to.last_played, from.last_played);
    }
    to.today_s += from.today_s;
    to.week_s += from.week_s;
    for (int k = 0; k < 7; k++) to.day_s[k] += from.day_s[k];
    to.prev_week_s += from.prev_week_s;
    to.month_s += from.month_s;
}
}   // namespace

std::string same_name(const std::string& name)
{
    std::string out;
    bool space = false;
    for (const char c : name) {
        if (c == ' ' || (unsigned char)c < 0x20) {
            space = true;
            continue;
        }
        if (space && !out.empty()) out += ' ';
        space = false;
        out += c >= 'A' && c <= 'Z' ? (char)(c - 'A' + 'a') : c;
    }
    return out;
}

uint64_t Groups::shown_as(uint64_t id) const
{
    const auto it = into.find(id);
    return it != into.end() ? it->second : id;
}

std::vector<uint64_t> Groups::members(uint64_t id) const
{
    const uint64_t shown = shown_as(id);
    std::vector<uint64_t> out = { shown };
    for (const auto& [title, as] : into)
        if (as == shown && title != shown) out.push_back(title);
    return out;
}

Groups group(const PlayStats& all, const std::function<bool(const GameStat&)>& is_homebrew,
             const std::function<std::string(const GameStat&)>& name_of,
             const std::function<std::string(const GameStat&)>& chosen)
{
    Groups g;
    std::map<std::string, std::vector<const GameStat*>> names;
    std::map<std::string, uint64_t> renamed;   // own name -> a title that has another
    for (uint32_t i = 0; i < all.count && i < PLAYSTATS_MAX; i++) {
        const GameStat& s = all.games[i];
        if (!is_homebrew(s)) continue;
        g.into[s.app_id] = s.app_id;
        const std::string own = same_name(name_of(s)), given = chosen ? same_name(chosen(s)) : "";
        const std::string& name = given.empty() ? own : given;
        if (!name.empty()) names[name].push_back(&s);
        if (!own.empty() && own != name) renamed.emplace(own, s.app_id);
    }
    for (const auto& [name, titles] : names) {
        const GameStat* most = *std::max_element(titles.begin(), titles.end(), [](const GameStat* a, const GameStat* b) {
            return a->total_s != b->total_s ? a->total_s < b->total_s : a->app_id > b->app_id;
        });
        for (const GameStat* s : titles) g.into[s->app_id] = most->app_id;
        g.by_name[name] = most->app_id;
    }
    for (const auto& [own, id] : renamed) g.by_name.emplace(own, g.into[id]);
    return g;
}

void show(const PlayStats& base, const PlayStats* all, const std::set<uint64_t>& owned, const OwnedLog* log,
          const Groups& groups, PlayStats& out)
{
    out = base;
    out.count = 0;
    std::memset(out.games, 0, sizeof(out.games));
    std::map<uint64_t, uint32_t> at;
    auto take = [&](const GameStat& g) {
        const uint64_t id = groups.shown_as(g.app_id);
        const auto it = at.find(id);
        if (it != at.end()) {
            GameStat& to = out.games[it->second];
            // The name of the one it is shown as, when it has one.
            if (g.name[0] && (g.app_id == id || !to.name[0])) std::memcpy(to.name, g.name, sizeof(to.name));
            add(to, g);
            return;
        }
        if (out.count == PLAYSTATS_MAX) {
            out.truncated = true;
            return;
        }
        at[id] = out.count;
        GameStat& to = out.games[out.count++];
        to = g;
        to.app_id = id;
    };

    const bool adds = all && !owned.empty();
    for (uint32_t i = 0; i < base.count && i < PLAYSTATS_MAX; i++)
        if (!adds || !owned.count(base.games[i].app_id)) take(base.games[i]);
    if (!adds) return;
    for (uint32_t i = 0; i < all->count && i < PLAYSTATS_MAX; i++)
        if (owned.count(all->games[i].app_id)) take(all->games[i]);
    out.hours_ok     = base.hours_ok && log;
    out.prev_week_ok = base.prev_week_ok && log;
    if (out.hours_ok) out.hours = log->hours;
    if (out.prev_week_ok) out.prev_week_s = log->prev_week_s;
}

}   // namespace homebrew_view

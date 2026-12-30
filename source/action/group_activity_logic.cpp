// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/group_activity_logic.hpp"

#include <aurore/extern/nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <memory>

#include "util/date.hpp"

namespace group_activity
{

namespace
{
using nlohmann::json;

std::string lower(std::string s)
{
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

// A game's own title id, as util/console_telemetry's: not a homebrew's forwarder.
bool is_game_id(const std::string& id)
{
    if (id.size() != 16) return false;
    uint64_t v = 0;
    for (char c : id) {
        const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
        if (d < 0) return false;
        v = v * 16 + (uint64_t)d;
    }
    return v >= 0x0100000000010000ULL && v < 0x0200000000000000ULL && (v & 0x1FFF) == 0;
}

int64_t day_of(const std::string& date)
{
    int64_t day = 0;
    return date::day_number(date, &day) ? day : 0;
}

// A document of a schema this version reads (absent counts as 1); discarded else.
json parse_doc(const std::string& text)
{
    json j = json::parse(text, nullptr, false);
    if (!j.is_object()) return json();
    const auto s = j.find("schema");
    if (s != j.end() && (!s->is_number_integer() || s->get<int64_t>() > 1)) return json();
    return j;
}

std::string str(const json& j, const char* key)
{
    const auto it = j.find(key);
    return it != j.end() && it->is_string() ? it->get<std::string>() : std::string();
}

uint64_t seconds_of(const json& j, const char* key)
{
    const auto it = j.find(key);
    if (it == j.end() || !it->is_number_integer()) return 0;
    const int64_t v = it->get<int64_t>();
    return v > 0 && v <= 86400 ? (uint64_t)v : 0;
}
}   // namespace

std::string game_key(const std::string& title_id, const std::string& name)
{
    if (title_id.empty()) return "n:" + name;
    const std::string id = lower(title_id);
    return is_game_id(id) ? id : HOMEBREW;
}

std::map<std::string, uint64_t> Day::games() const
{
    std::map<std::string, uint64_t> out;
    for (const auto& [key, s] : this->by_account) out[key.second] += s;
    for (const auto& [game, s] : this->everyone) out[game] = s;
    return out;
}

std::map<std::string, uint64_t> Day::accounts() const
{
    std::map<std::string, uint64_t> out;
    for (const auto& [key, s] : this->by_account) out[key.first] += s;
    for (const auto& [uid, s] : this->totals) out[uid] = s;
    return out;
}

uint64_t Day::seconds() const
{
    uint64_t sum = 0;
    for (const auto& [game, s] : this->games()) sum += s;
    return sum;
}

std::string Console::uid_of(const std::string& nickname) const
{
    for (const auto& [uid, nick] : this->accounts)
        if (nick == nickname) return uid;
    return "nick:" + nickname;
}

void add_peer_line(Console& c, const std::string& line)
{
    SyncGaRow r;
    if (!sync_ga_row_parse(line.data(), line.size(), &r) || r.imported) return;
    const int64_t day = day_of(r.date);
    if (!day) return;
    Day& d = c.days[day];
    const std::string total = r.total;
    if (total == "account") {
        if (r.uid[0]) d.totals[r.uid] += r.seconds;
        return;
    }
    if (total == "homebrew") {
        d.everyone[HOMEBREW] += r.seconds;
        return;
    }
    if (!total.empty()) return;   // a total of a later version
    const std::string game = game_key(r.title_id, r.name);
    if (r.name[0] && game != HOMEBREW) c.names[game] = r.name;
    std::string account = r.uid;
    if (account.empty() && r.account[0]) account = c.uid_of(r.account);
    if (account.empty()) d.everyone[game] += r.seconds;
    else d.by_account[{ account, game }] += r.seconds;
}

void add_names(Console& c, const std::string& text)
{
    const json j = parse_doc(text);
    if (j.is_null()) return;
    const auto games = j.find("games");
    if (games != j.end() && games->is_object())
        for (const auto& [id, name] : games->items())
            if (name.is_string() && !name.get<std::string>().empty()) c.names[game_key(id, "")] = name.get<std::string>();
    const auto accounts = j.find("accounts");
    if (accounts != j.end() && accounts->is_object())
        for (const auto& [uid, name] : accounts->items())
            if (name.is_string()) c.accounts[lower(uid)] = name.get<std::string>();
}

void add_today(Console& c, const std::string& text, int64_t today)
{
    const json j = parse_doc(text);
    if (j.is_null()) return;
    const int64_t day = day_of(str(j, "local_date"));
    if (!day) return;
    c.last_news = std::max(c.last_news, day);
    // An older day the history holds is final there.
    if (day != today && c.days.count(day)) return;
    Day d;
    const auto apps = j.find("per_app");
    if (apps != j.end() && apps->is_array())
        for (const json& a : *apps) {
            if (!a.is_object()) continue;
            const std::string id = str(a, "app_id");
            if (!id.empty() && seconds_of(a, "s")) d.everyone[game_key(id, "")] += seconds_of(a, "s");
        }
    if (const uint64_t hb = seconds_of(j, "homebrew_s")) d.everyone[HOMEBREW] += hb;
    const auto per_account = j.find("per_account");
    if (per_account != j.end() && per_account->is_array())
        for (const json& a : *per_account)
            if (a.is_object() && !str(a, "uid").empty()) d.totals[lower(str(a, "uid"))] += seconds_of(a, "s");
    // Today's games by account are not told: what the history had of the date goes.
    c.days[day] = std::move(d);
    if (day == today) c.covered.push_back({ day, day });
}

void add_index(Console& c, const std::string& text)
{
    auto x = std::make_unique<SyncGaIndex>();
    sync_ga_index_parse(x.get(), text.data(), text.size());
    if (!x->valid) return;
    for (size_t i = 0; i < x->n_covered; i++) {
        const int64_t from = day_of(x->covered[i].from), to = day_of(x->covered[i].to);
        if (!from || !to || to < from) continue;
        c.covered.push_back({ from, to });
        c.last_news = std::max(c.last_news, to);
    }
}

void set_self(Console& c, int64_t day, const std::string& game, const std::string& account, uint64_t seconds)
{
    if (!day) return;
    Day& d = c.days[day];
    if (account.empty()) d.everyone[game] = seconds;
    else d.by_account[{ account, game }] = seconds;
}

int64_t period_start(int period, int64_t today)
{
    switch (period) {
        case 0: return today;
        case 1: return today - 6;
        case 3: return today - 29;
        case 4: {
            date::Ymd d = date::civil_from_days(today);
            d.month = d.day = 1;
            return date::days_from_civil(d);
        }
        default: return 0;
    }
}

Result aggregate(const std::vector<Console>& consoles, const std::string& console, const Who& who, int64_t from, int64_t today)
{
    Result out;
    std::vector<const Console*> shown;
    for (const Console& c : consoles)
        if (console.empty() || c.id == console) shown.push_back(&c);
    out.week.assign(7, std::vector<uint64_t>(shown.size(), 0));
    std::map<std::string, GameLine> games;
    const int64_t week_start = today - 6;

    for (size_t n = 0; n < shown.size(); n++) {
        const Console& c = *shown[n];
        ConsoleLine line;
        line.id = c.id;
        line.name = c.name;
        line.self = c.self;
        line.last_news = c.last_news;
        line.online = c.online;

        for (const auto& [day, d] : c.days) {
            if (day > today || (day < from && day < week_start)) continue;
            // What this day holds for who is shown.
            std::map<std::string, uint64_t> of_games;
            uint64_t seconds = 0;
            if (who.everyone()) {
                of_games = d.games();
                for (const auto& [game, s] : of_games) seconds += s;
            } else {
                for (const auto& [key, s] : d.by_account)
                    if (who.accounts.count({ c.id, key.first })) of_games[key.second] += s;
                uint64_t told = 0;
                for (const auto& [game, s] : of_games) told += s;
                for (const auto& [uid, s] : d.accounts())
                    if (who.accounts.count({ c.id, uid })) seconds += s;
                // Within a minute: the two are rounded apart.
                if (seconds > told + 60 && day >= from) out.games_partial = true;
            }
            const bool in_period = day >= from;
            if (day == today) line.sum.today += seconds;
            if (day >= week_start) {
                line.sum.week += seconds;
                out.week[(size_t)(day - week_start)][n] += seconds;
            }
            if (in_period) line.sum.period += seconds;
            for (const auto& [game, s] : of_games) {
                GameLine& g = games[game];
                if (g.by_console.empty()) {
                    g.key = game;
                    g.by_console.assign(shown.size(), 0);
                }
                if (g.name.empty()) {
                    const auto name = c.names.find(game);
                    if (name != c.names.end()) g.name = name->second;
                }
                if (day == today) g.sum.today += s;
                if (day >= week_start) g.sum.week += s;
                if (in_period) {
                    g.sum.period += s;
                    g.by_console[n] += s;
                }
            }
        }

        // What of the period is not known of another console.
        if (!c.self) {
            std::vector<Range> ranges = c.covered;
            std::sort(ranges.begin(), ranges.end(), [](const Range& a, const Range& b) { return a.from < b.from; });
            const int64_t start = from ? from : (ranges.empty() ? today : ranges.front().from);
            if (ranges.empty()) {
                line.since = today;
                line.holes = true;
            } else {
                if (ranges.front().from > start) line.since = ranges.front().from;
                int64_t next = std::max(start, ranges.front().from);
                for (const Range& r : ranges) {
                    if (r.from > next) line.holes = true;
                    next = std::max(next, r.to + 1);
                }
                if (next < today) line.holes = true;   // yesterday or older is missing
            }
        }

        out.total.today += line.sum.today;
        out.total.week += line.sum.week;
        out.total.period += line.sum.period;
        out.consoles.push_back(std::move(line));
    }

    for (auto& [key, g] : games)
        if (g.sum.period > 0) out.games.push_back(std::move(g));
    std::stable_sort(out.games.begin(), out.games.end(), [](const GameLine& a, const GameLine& b) { return a.sum.period > b.sum.period; });
    return out;
}

// ---- group_history.json ----

namespace
{
constexpr int YEAR_DAYS = 365;

int days_of(Back back)
{
    switch (back) {
        case Back::Days14: return 14;
        case Back::Days30: return 30;
        case Back::Days90: return 90;
        case Back::Year: return YEAR_DAYS;
        default: return 0;
    }
}

// The file as an object; a null json when it is a newer version's.
json history_doc(const std::string& text)
{
    json j = json::parse(text, nullptr, false);
    if (!j.is_object()) j = json::object();
    const auto s = j.find("schema");
    if (s != j.end() && s->is_number_integer() && s->get<int64_t>() > 1) return json();
    j["schema"] = 1;
    if (!j.contains("consoles") || !j["consoles"].is_array()) j["consoles"] = json::array();
    return j;
}
}   // namespace

Choice choice_of(const std::string& text, const std::string& console, int64_t today)
{
    const json j = history_doc(text);
    if (j.is_null()) return {};
    for (const json& e : j["consoles"]) {
        if (!e.is_object() || str(e, "id") != console) continue;
        const std::string mode = str(e, "mode");
        if (mode == "all") return { Back::All, "" };
        if (mode == "none") return { Back::None, "" };
        const std::string from = str(e, "from");
        const int64_t day = day_of(from);
        if (mode != "from" || !day) return {};
        // The date stays as days pass: it is the shortest choice that reached it when made.
        const int64_t span = e.value("days", (int64_t)0) > 0 ? e.value("days", (int64_t)0) : today - day + 1;
        const Back back = span <= 14 ? Back::Days14 : span <= 30 ? Back::Days30 : span <= 90 ? Back::Days90 : Back::Year;
        return { back, from };
    }
    return {};
}

std::optional<std::string> with_choice(const std::string& text, const std::string& console, Back back, int64_t today)
{
    json j = history_doc(text);
    if (j.is_null()) return std::nullopt;
    json& list = j["consoles"];
    json entry = json::object();
    entry["id"] = console;
    size_t at = list.size();
    for (size_t i = 0; i < list.size(); i++)
        if (list[i].is_object() && str(list[i], "id") == console) {
            entry = list[i];
            at = i;
            break;
        }
    entry.erase("from");
    entry.erase("days");
    if (back == Back::Recent) {
        if (at < list.size()) list.erase(at);
        return j.dump();
    }
    if (back == Back::All) entry["mode"] = "all";
    else if (back == Back::None) entry["mode"] = "none";
    else {
        entry["mode"] = "from";
        entry["from"] = date::format(date::civil_from_days(today - days_of(back) + 1));
        entry["days"] = days_of(back);
    }
    if (at < list.size()) list[at] = entry;
    else list.push_back(entry);
    return j.dump();
}

std::optional<std::string> without_others(const std::string& text, const std::set<std::string>& kept)
{
    if (text.empty()) return std::nullopt;
    json j = history_doc(text);
    if (j.is_null()) return std::nullopt;
    json list = json::array();
    for (const json& e : j["consoles"])
        if (!e.is_object() || kept.count(str(e, "id"))) list.push_back(e);
    if (list.size() == j["consoles"].size()) return std::nullopt;
    j["consoles"] = list;
    return j.dump();
}

bool erases(Back back, int64_t first, int64_t today)
{
    if (!first) return false;
    if (back == Back::None) return true;
    const int days = days_of(back);
    return days && first < today - days + 1;
}

Progress progress(const std::string& index_text)
{
    Progress p;
    auto x = std::make_unique<SyncGaIndex>();
    sync_ga_index_parse(x.get(), index_text.data(), index_text.size());
    if (!x->valid) return p;
    switch (x->state) {
        case SyncGaAsk_Asking: p.state = Progress::State::Asking; break;
        case SyncGaAsk_Receiving: p.state = Progress::State::Receiving; break;
        case SyncGaAsk_Done: p.state = Progress::State::Done; break;
        case SyncGaAsk_Refused: p.state = Progress::State::Refused; break;
        default: break;
    }
    p.got = x->got;
    p.of = x->of;
    p.days = sync_ga_index_days(x.get());
    p.bytes = x->bytes;
    if (x->n_covered) p.first = day_of(x->covered[0].from);
    // The state on disk of a request on its way reads back as "asking": the
    // days put away say it has begun.
    if (p.state == Progress::State::Asking && p.got > 0) p.state = Progress::State::Receiving;
    return p;
}

}   // namespace group_activity

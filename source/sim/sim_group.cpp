// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "sim/sim_group.hpp"

#include <aurore.hpp>

#include <cstdio>
#include <cstring>
#include <ctime>
#include <map>
#include <string>
#include <vector>

#include "bl_net.h"
#include "core/console_author.h"
#include "core/sim_env.h"
#include "sync/sync_common.h"
#include "sync/sync_group.h"
#include "sync/sync_group_activity.h"
#include "sync/sync_time.h"
#include "util/date.hpp"
#include "util/group_history_store.hpp"
#include "sim/sim_state.h"
#include "util/group_store.hpp"
#include "util/paths.hpp"
#include "util/pctl_ops_c.hpp"
#include "util/rules_store.hpp"
#include "util/sync_files.hpp"

namespace sim_group
{

namespace
{
struct Fake
{
    std::string id, name, model, role;
    int played = 0;
    std::vector<std::string> accounts;   // nicknames, for who plays
};

constexpr const char* THEIR_GROUP = "c0ffee01";   // the group of the console that asks
constexpr uint16_t THEIR_LIMIT = 120;   // their day limit, every day
// The pretend clock runs an hour ahead of the uptime, so that "offline since
// long" fits before it.
constexpr uint64_t AHEAD_MS = 3600000ULL;

std::vector<std::string> split(const std::string& s, char sep)
{
    std::vector<std::string> out;
    size_t at = 0;
    for (;;) {
        const size_t end = s.find(sep, at);
        out.push_back(s.substr(at, end == std::string::npos ? std::string::npos : end - at));
        if (end == std::string::npos) return out;
        at = end + 1;
    }
}

std::vector<Fake> fakes()
{
    std::vector<Fake> out;
    const char* spec = sim_env("PLAYGUARD_SIM_GROUP");
    if (!spec || !spec[0]) return out;
    for (const std::string& entry : split(spec, ';')) {
        const std::vector<std::string> f = split(entry, '|');
        if (f.size() < 4 || !sync_group_console_ok(f[0].c_str())) continue;
        Fake k{ f[0], f[1], f[2], f[3], 0, {} };
        if (f.size() > 4) k.played = std::atoi(f[4].c_str());
        if (f.size() > 5) k.accounts = split(f[5], ',');
        out.push_back(std::move(k));
    }
    return out;
}

std::string self_id()
{
    SyncConf c = sync_files::load();
    uint8_t  author[CONSOLE_AUTHOR_SIZE];
    unsigned rc = 0;
    sync_files::apply_console_id(c, console_author_read(author, &rc) ? author : nullptr);
    return sync_conf_id_valid(c.console_id) ? std::string(c.console_id) : std::string("5a0c3e11");
}

std::string today()
{
    const std::time_t now = std::time(nullptr);
    std::tm           tm{};
    localtime_r(&now, &tm);
    char out[11];
    std::strftime(out, sizeof(out), "%Y-%m-%d", &tm);
    return out;
}

void member(SyncGroup& card, const std::string& id, SyncMemberState state)
{
    std::snprintf(card.members[card.n_members].id, sizeof(card.members[0].id), "%s", id.c_str());
    card.members[card.n_members++].state = state;
}

// The play-time settings this console tells: rules.json's week, as the agent's
// reading of it; not told without one.
SyncTime own_time()
{
    SyncTime t;
    sync_time_clear(&t);
    const rules_file::Rules r = rules_store::load();
    if (!r.valid || !r.active) return t;
    t.set = true;
    t.rev = 1;
    for (int d = 0; d < 7; d++) t.days[d] = std::min<uint16_t>(r.nominal[d], SYNC_TIME_NOLIMIT);
    t.week_budget_min = r.week_budget_min;
    t.week_first_day = (uint8_t)(r.week_first_day < 0 ? 1 : r.week_first_day);
    t.bed = -1;
    return t;
}

// The card a pretend console publishes, given what this console's list says of it.
std::string card_of(const Fake& k, const SyncGroup& mine, const std::string& self, const std::vector<Fake>& all)
{
    SyncGroup card;
    sync_group_clear(&card);
    // A console that joins this one's group takes its settings; the group that
    // asks has its own, newer ones, which this console takes once PlayGuard is left.
    SyncTime time = own_time();
    if (k.role == "asks" || k.role == "ingroup") {
        sync_time_clear(&time);
        time.set = true;
        time.rev = 3;
        for (auto& d : time.days) d = THEIR_LIMIT;
        time.week_first_day = 1;
        time.bed = -1;
    }
    const SyncGroupMember* m = mine.valid ? sync_group_member(&mine, k.id.c_str()) : nullptr;
    const bool wanted = m && m->state != SyncMember_Left;
    if (k.role == "asks") {
        // Its own group; it lists this console as asked until accepted here, and drops it once refused.
        card.valid = true;
        std::snprintf(card.id, sizeof(card.id), "%s", THEIR_GROUP);
        card.rev = 3;
        if (!m) member(card, self, SyncMember_Asked);
        else if (m->state == SyncMember_Linked) member(card, self, SyncMember_Linked);
        for (const Fake& o : all)
            if (o.role == "ingroup") member(card, o.id, SyncMember_Linked);
    } else if (k.role == "ingroup") {
        card.valid = true;
        std::snprintf(card.id, sizeof(card.id), "%s", THEIR_GROUP);
        card.rev = 3;
        for (const Fake& o : all)
            if (o.role == "asks") member(card, o.id, SyncMember_Linked);
        if (wanted) member(card, self, SyncMember_Linked);   // it accepts what this console asks
    } else if (k.role == "refuses" && wanted) {
        // Its parent said no: its card lists this console as left.
        card.valid = true;
        member(card, self, SyncMember_Left);
    } else if ((k.role == "accepts" || k.role == "away") && wanted) {
        // It joined this console's group and took its settings.
        card = mine;
        card.n_members = 0;
        member(card, self, SyncMember_Linked);
    }
    char out[SYNC_GROUP_FILE_MAX];
    const size_t n = sync_group_card_build(card.valid ? &card : nullptr, k.name.c_str(), k.model.c_str(), &time, out, sizeof(out));
    return std::string(out, n);
}

// The `names` of a linked console, as the agent puts it away.
void write_names(const Fake& k)
{
    std::string doc = "{\"schema\":1,\"games\":{},\"accounts\":{";
    for (size_t i = 0; i < k.accounts.size(); i++) {
        char uid[33];
        std::snprintf(uid, sizeof(uid), "%.8s%024zx", k.id.c_str(), i + 1);
        doc += std::string(i ? "," : "") + "\"" + uid + "\":\"" + k.accounts[i] + "\"";
    }
    doc += "}}";
    const std::string dir = paths::nand_dir() + "/sync/peers/" + k.id;
    std::string       why;
    if (!paths::ensure_dir(dir) || !paths::atomic_write(dir + "/names.json", doc, &why))
        aurore::Logger::warning("sim agent: the accounts of a console not written: {}", why);
}

void write(const std::string& path, const std::string& text)
{
    std::string why;
    if (!paths::ensure_dir(paths::nand_dir() + "/sync") || !paths::atomic_write(path, text, &why))
        aurore::Logger::warning("sim agent: {} not written: {}", path, why);
}

// The made-up games of a linked console (two that this console has too, one of
// its own), and the minutes of each on a day `ago` days back: the same at every
// run, some days without play.
struct SimGame
{
    const char* id;
    const char* name;
};
constexpr SimGame GAMES[] = { { "0100a1b2c3d40000", "Star Kart Racers" }, { "0100a1b2c3d41000", "Island Builders" },
                              { "0100a1b2c3d4d000", "Moon Racer" } };

uint32_t sim_seconds(int ago, size_t game, int today_min)
{
    if (ago == 0) return game == 0 ? (uint32_t)(today_min - today_min / 4) * 60 : game == 2 ? (uint32_t)(today_min / 4) * 60 : 0;
    const uint32_t mix = (uint32_t)(ago * 37 + game * 17) % 11;
    return mix < 4 ? 0 : (mix * 5 + (game == 0 ? 10 : 0)) * 60;
}

// What the agent keeps of a linked console (peers/<id>/): as far back as
// group_history.json says, up to the 75 days this made-up console has.
void write_play(const Fake& k, bool away)
{
    using group_activity::Back;
    constexpr int HELD = 75, BROKER = 14;
    const std::time_t now = (std::time_t)sim_base_now();   // the simulated console's date
    std::tm           tm{};
    localtime_r(&now, &tm);
    const int64_t day = date::days_from_civil({ tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday });
    const group_activity::Choice choice = group_activity::choice_of(group_history_store::text(), k.id, day);
    if (choice.back == Back::None) {
        sync_ga_store_erase((paths::nand_dir() + "/sync/peers").c_str(), k.id.c_str());
        return;
    }
    int back = BROKER;
    if (choice.back == Back::All) back = HELD;
    else if (choice.back != Back::Recent) {
        int64_t from = 0;
        if (date::day_number(choice.from, &from)) back = (int)std::min<int64_t>(day - from + 1, HELD);
    }
    const int ended = away ? 3 : 0;   // an absent console's last news, days ago
    const std::string dir = group_history_store::peer_dir(k.id);
    std::string       why;
    if (!paths::ensure_dir(paths::nand_dir() + "/sync/peers") || !paths::ensure_dir(dir)) return;
    write_names(k);

    std::map<int, std::string> years;
    uint32_t bytes = 0;
    for (int ago = back - 1; ago > ended; ago--) {
        const date::Ymd   d = date::civil_from_days(day - ago);
        const std::string text = date::format(d);
        std::string&      rows = years[d.year];
        for (size_t g = 0; g < std::size(GAMES); g++) {
            const uint32_t seconds = sim_seconds(ago, g, k.played);
            if (!seconds) continue;
            // The first account plays two days out of three, the second the rest.
            const size_t who = k.accounts.size() > 1 && (ago + (int)g) % 3 == 0 ? 1 : 0;
            char uid[33];
            std::snprintf(uid, sizeof(uid), "%.8s%024zx", k.id.c_str(), who + 1);
            rows += std::string(rows.empty() ? "" : ",\n") + "{\"date\":\"" + text + "\",\"title_id\":\"" + GAMES[g].id + "\",\"name\":\"" +
                    GAMES[g].name + "\"" + (k.accounts.empty() ? "" : ",\"account\":\"" + k.accounts[who] + "\",\"uid\":\"" + uid + "\"") +
                    ",\"seconds\":" + std::to_string(seconds) + "}";
        }
    }
    for (const auto& [year, rows] : years) {
        const std::string doc = "{\"schema\":1,\"source\":\"console:" + k.id + "\",\"rows\":[\n" + rows + "\n]}\n";
        bytes += (uint32_t)doc.size();
        if (!paths::atomic_write(dir + "/" + std::to_string(year) + ".json", doc, &why))
            aurore::Logger::warning("sim agent: a year of a linked console not written: {}", why);
    }

    // Its `activity` document: today's, or the last one before it went.
    std::string apps, per_account;
    uint32_t    total = 0;
    for (size_t g = 0; g < std::size(GAMES); g++) {
        const uint32_t seconds = sim_seconds(ended, g, k.played);
        if (!seconds) continue;
        total += seconds;
        apps += std::string(apps.empty() ? "" : ",") + "{\"app_id\":\"" + GAMES[g].id + "\",\"s\":" + std::to_string(seconds) + "}";
    }
    if (!k.accounts.empty()) {
        char uid[33];
        std::snprintf(uid, sizeof(uid), "%.8s%024zx", k.id.c_str(), (size_t)1);
        per_account = std::string("{\"uid\":\"") + uid + "\",\"s\":" + std::to_string(total) + "}";
    }
    write(dir + "/today.json", "{\"schema\":1,\"local_date\":\"" + date::format(date::civil_from_days(day - ended)) + "\",\"total_s\":" +
                                   std::to_string(total) + ",\"per_app\":[" + apps + "],\"per_account\":[" + per_account + "]}");

    static SyncGaIndex x;
    x = SyncGaIndex{};
    x.valid = true;
    x.n_covered = 1;
    const std::string from = date::format(date::civil_from_days(day - back + 1));
    const std::string to = date::format(date::civil_from_days(day - std::max(ended, 1)));
    std::snprintf(x.covered[0].from, sizeof(x.covered[0].from), "%s", from.c_str());
    std::snprintf(x.covered[0].to, sizeof(x.covered[0].to), "%s", to.c_str());
    x.bytes = bytes;
    x.state = choice.back == Back::Recent ? SyncGaAsk_Idle : SyncGaAsk_Done;
    static char out[3072];
    const size_t n = sync_ga_index_build(&x, k.id.c_str(), out, sizeof(out));
    write(dir + "/index.json", std::string(out, n));
    aurore::Logger::info("sim agent: play time of a linked console put away: {} day(s)", back);
}
}   // namespace

bool on()
{
    return !fakes().empty();
}

void turn()
{
    const std::vector<Fake> all = fakes();
    if (all.empty()) return;
    const std::string self = self_id();
    const std::string date = today();
    const uint64_t    now = bl_now_ms() + AHEAD_MS;
    group_store::Loaded l = group_store::load();

    // Kept from one turn to the next, as the agent keeps them: that a console
    // refused is known from there only.
    static SyncGroupPeers peers;
    static BlJTok         toks[512];
    // Two rounds: a card follows what this console's list says, and the list what the cards say.
    for (int round = 0; round < 2; round++) {
        for (const Fake& k : all) {
            const std::string card = card_of(k, l.group, self, all);
            sync_group_peers_card(&peers, &l.group, self.c_str(), k.id.c_str(), card.data(), card.size());
        }
        SyncGroupEvent ev[SYNC_GROUP_EVENTS_MAX];
        const size_t   n = sync_group_settle(&l.group, self.c_str(), &peers, ev);
        for (size_t i = 0; i < n; i++) {
            aurore::Logger::info("sim agent: group: {} ({})", sync_group_event_name(ev[i].kind), ev[i].console);
            if (ev[i].kind == SyncGroupEvent_Refused) sync_group_peers_refused(&peers, ev[i].console);
        }
        if (n && !group_store::save(l)) aurore::Logger::warning("sim agent: group.json not saved");
        if (!n) break;
        l = group_store::load();
    }
    // The linked ones: whether they are there, and what they played today.
    for (const Fake& k : all) {
        const SyncGroupMember* m = l.group.valid ? sync_group_member(&l.group, k.id.c_str()) : nullptr;
        if (!m || m->state != SyncMember_Linked) continue;
        const bool away = k.role == "away";
        write_play(k, away);
        sync_group_peers_availability(&peers, &l.group, self.c_str(), k.id.c_str(), away ? "offline" : "online", away ? 7 : 6,
                                      away ? 1 : now);
        const std::string state = std::string("{\"schema\":1,\"ts\":") + std::to_string((long long)std::time(nullptr)) + ",\"local_date\":\"" + date +
                                  "\",\"timer\":{\"used_min\":" + std::to_string(k.played) + ",\"spent_raw_min\":" + std::to_string(k.played) +
                                  ",\"limit_today_min\":120,\"remaining_min\":" + std::to_string(std::max(0, 120 - k.played)) +
                                  "},\"activity_today\":{\"used_min\":" + std::to_string(k.played) + "}}";
        sync_group_peers_state(&peers, &l.group, self.c_str(), k.id.c_str(), state.data(), state.size(), toks, 512, away ? 1 : now);
    }
    sync_group_peers_prune(&peers, &l.group);

    const SyncTime time = own_time();
    char           out[SYNC_GROUP_FILE_MAX];
    const size_t   n = sync_group_view_build(&l.group, self.c_str(), &peers, &time, out, sizeof(out));
    write(group_store::view_file(), std::string(out, n));
    aurore::Logger::info("sim agent: group view written ({} bytes, {} console(s))", n, sync_group_peers_count(&peers));

    // The common time, as the agent works it out with the broker joined for a while.
    PtSample sample;
    pctl_play_timer_sample(&sample);
    SyncCommonInput in{};
    in.group = &l.group;
    in.peers = &peers;
    in.date = date.c_str();
    in.spent_ok = R_SUCCEEDED(sample.spent_rc);
    in.spent_s = in.spent_ok ? (uint32_t)(sample.spent_ns / 1000000000ULL) : 0;
    // What the group shares today is the day's limit: the lowest told until
    // every console holds the same settings.
    const std::time_t now_s = std::time(nullptr);
    std::tm           tm{};
    localtime_r(&now_s, &tm);
    uint16_t limit = time.set ? time.days[tm.tm_wday] : SYNC_TIME_NOLIMIT;
    bool     differs = false;
    for (const Fake& k : all) {
        const SyncGroupMember* m = l.group.valid ? sync_group_member(&l.group, k.id.c_str()) : nullptr;
        if (!m || m->state != SyncMember_Linked || (k.role != "asks" && k.role != "ingroup")) continue;
        differs |= limit != THEIR_LIMIT;
        limit = std::min(limit, THEIR_LIMIT);
    }
    in.limit_ok = limit < SYNC_TIME_NOLIMIT;
    in.limit_min = limit;
    in.limit_differs = differs;
    in.link = true;
    in.link_at_ms = 1;
    in.now_ms = now;
    static SyncCommonState record;
    static bool            record_ready = false;
    if (!record_ready) sync_common_state_clear(&record);
    record_ready = true;
    SyncCommonPlan plan;
    sync_common_plan(&in, &record, &plan);
    if (plan.status == SyncCommon_Off) {
        std::remove(group_store::common_file().c_str());
        aurore::Logger::info("sim agent: no common time");
        return;
    }
    char         doc[SYNC_COMMON_DOC_MAX];
    const size_t m = sync_common_build(&plan, &l.group, date.c_str(), doc, sizeof(doc));
    write(group_store::common_file(), std::string(doc, m));
    aurore::Logger::info("sim agent: common time written: {}, quota {} min, others {} min, {} left", sync_common_status_name(plan.status),
                         plan.quota_min, plan.others_min, plan.left_min);
}

}   // namespace sim_group

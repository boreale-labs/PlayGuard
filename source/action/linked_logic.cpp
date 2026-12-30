// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/linked_logic.hpp"

#include <aurore/extern/nlohmann/json.hpp>

#include <algorithm>
#include <cstdio>
#include <cstring>

#include "util/json_util.hpp"
#include "util/klog.hpp"

namespace linked_logic
{

namespace
{
// A document of ours: an object whose schema is known.
bool usable(const std::string& text, nlohmann::json* j, int known, bool* newer, const char* what)
{
    *newer = false;
    if (text.empty()) return false;
    if (!json_util::parse(text, j) || !j->is_object()) {
        klog::warn("group", "{}: not readable ({} bytes), read as absent", what, text.size());
        return false;
    }
    if (json_util::newer_schema(*j, known)) {
        klog::warn("group", "{}: written by a newer version, read as absent", what);
        *newer = true;
        return false;
    }
    return true;
}

int int_or(const nlohmann::json& j, const char* key, int fallback)
{
    int64_t v = 0;
    if (!json_util::integer_at(j, key, &v) || v < 0 || v > 24 * 60) return fallback;
    return (int)v;
}

// true 1, false 0, anything else (null, absent) -1.
int tri(const nlohmann::json& j, const char* key)
{
    const auto it = j.find(key);
    if (it == j.end() || !it->is_boolean()) return -1;
    return it->get<bool>() ? 1 : 0;
}

Status status_of(const std::string& word)
{
    if (word == "request") return Status::Request;
    if (word == "linked") return Status::Linked;
    if (word == "waiting") return Status::Waiting;
    if (word == "left") return Status::Left;
    return Status::Seen;   // "seen", and a word of a later version
}

// The order of the list: what asks for an answer first.
int rank(const Console& c)
{
    switch (c.status) {
        case Status::Request: return 0;
        case Status::Linked: return 1;
        case Status::Waiting: return 2;
        case Status::Seen: return c.same_group ? 3 : 4;
        case Status::Left: return 5;
    }
    return 6;
}

bool active(const SyncGroup& g)
{
    return g.valid && sync_group_active(&g);
}
}   // namespace

View parse_view(const std::string& text)
{
    View           v;
    nlohmann::json j;
    if (!usable(text, &j, SYNC_GROUP_VIEW_SCHEMA, &v.newer, "group_view.json")) return v;
    v.valid = true;
    v.self = json_util::string_at(j, "console");
    if (const auto it = j.find("time"); it != j.end() && it->is_object()) v.time_rev = (uint32_t)std::max(int_or(*it, "rev", 0), 0);
    if (const nlohmann::json* list = json_util::array_at(j, "consoles")) {
        for (const auto& e : *list) {
            if (!e.is_object()) continue;
            Console c;
            c.id = json_util::string_at(e, "id");
            if (!sync_group_console_ok(c.id.c_str())) {
                klog::verbose("group", "view: an entry without a usable console id is skipped");
                continue;
            }
            c.name = json_util::string_at(e, "name");
            c.model = json_util::string_at(e, "model");
            c.status = status_of(json_util::string_at(e, "status"));
            c.online = tri(e, "online");
            c.group = json_util::string_at(e, "group");
            c.time_rev = (uint32_t)std::max(int_or(e, "time_rev", 0), 0);
            c.refused = json_util::flag_at(e, "refused");
            v.consoles.push_back(std::move(c));
        }
    }
    klog::debug("group", "view read: {} console(s) seen by the agent, settings revision {}", v.consoles.size(), v.time_rev);
    return v;
}

Common parse_common(const std::string& text)
{
    Common         c;
    nlohmann::json j;
    if (!usable(text, &j, SYNC_COMMON_SCHEMA, &c.newer, "common.json")) return c;
    c.valid = true;
    const std::string status = json_util::string_at(j, "status");
    c.status = status == "waiting" ? SyncCommon_Waiting : status == "ok" ? SyncCommon_Ok : status == "degraded" ? SyncCommon_Degraded
               : status == "isolated" ? SyncCommon_Isolated : SyncCommon_Off;
    c.quota_min = int_or(j, "quota_min", 0);
    c.offline_cap_min = int_or(j, "offline_cap_min", SYNC_GROUP_OFFLINE_CAP_DEFAULT);
    c.reserved_min = int_or(j, "reserved_min", 0);
    c.extra_min = int_or(j, "extra_min", 0);
    c.conflict = json_util::flag_at(j, "conflict");
    c.applied = json_util::flag_at(j, "applied");
    c.limit_min = int_or(j, "limit_min", -1);
    c.own_min = int_or(j, "own_min", -1);
    c.others_min = int_or(j, "others_min", -1);
    c.played_min = int_or(j, "played_min", -1);
    c.left_min = int_or(j, "left_min", -1);
    if (const nlohmann::json* list = json_util::array_at(j, "members")) {
        for (const auto& e : *list) {
            if (!e.is_object()) continue;
            Member m;
            m.id = json_util::string_at(e, "id");
            if (!sync_group_console_ok(m.id.c_str())) continue;
            m.online = tri(e, "online");
            const std::string how = json_util::string_at(e, "how");
            m.how = how == "live" ? How::Live : how == "away" ? How::Away : how == "stale" ? How::Stale : How::Unknown;
            m.used_min = int_or(e, "used_min", -1);
            m.buffer_min = int_or(e, "buffer_min", 0);
            m.counted_min = int_or(e, "counted_min", 0);
            c.members.push_back(std::move(m));
        }
    }
    klog::debug("group", "common time read: {}, quota {} min, others {} min, {} left, {} member(s)", sync_common_status_name(c.status),
                c.quota_min, c.others_min, c.left_min, c.members.size());
    return c;
}

std::vector<Console> consoles(const SyncGroup& mine, const View& view)
{
    std::vector<Console> out;
    const bool has = mine.valid && mine.id[0];
    for (const Console& seen : view.consoles) {
        Console c = seen;
        // group.json says what a member is: the view may be a turn behind it.
        if (const SyncGroupMember* m = mine.valid ? sync_group_member(&mine, c.id.c_str()) : nullptr) {
            c.status = m->state == SyncMember_Asked ? Status::Waiting : m->state == SyncMember_Linked ? Status::Linked : Status::Left;
        } else if (c.status != Status::Request) {
            c.status = Status::Seen;   // no entry here any more: not a member
        }
        if (c.status != Status::Linked) c.online = -1;
        // Only of a console merely seen: asked again, its old answer is over.
        c.refused = c.refused && c.status == Status::Seen;
        if (c.refused) klog::verbose("group", "console ..{}: it refused the link asked", c.id.substr(c.id.size() - 2));
        c.same_group = c.status == Status::Seen && has && active(mine) && c.group == mine.id;
        out.push_back(std::move(c));
    }
    // The members the agent has not listed (no view yet, or never seen).
    for (size_t i = 0; mine.valid && i < mine.n_members; i++) {
        const SyncGroupMember& m = mine.members[i];
        if (std::ranges::any_of(out, [&m](const Console& c) { return c.id == m.id; })) continue;
        Console c;
        c.id = m.id;
        c.status = m.state == SyncMember_Asked ? Status::Waiting : m.state == SyncMember_Linked ? Status::Linked : Status::Left;
        out.push_back(std::move(c));
    }
    std::ranges::stable_sort(out, [](const Console& a, const Console& b) {
        if (rank(a) != rank(b)) return rank(a) < rank(b);
        if (a.name != b.name) return a.name < b.name;
        return a.id < b.id;
    });
    klog::verbose("group", "{} console(s) to show ({} in the view, {} member(s) in group.json)", out.size(), view.consoles.size(),
                  mine.valid ? mine.n_members : 0);
    return out;
}

size_t linked_count(const std::vector<Console>& list)
{
    return (size_t)std::ranges::count_if(list, [](const Console& c) { return c.status == Status::Linked; });
}

std::string group_id(const uint8_t random[4])
{
    char id[9];
    std::snprintf(id, sizeof(id), "%02x%02x%02x%02x", random[0], random[1], random[2], random[3]);
    return id;
}

Change ask(SyncGroup& mine, const std::string& self, const std::string& console, const std::string& new_id)
{
    if (mine.newer) return Change::Refused;
    if (const SyncGroupMember* m = mine.valid ? sync_group_member(&mine, console.c_str()) : nullptr;
        m && m->state != SyncMember_Left)
        return Change::Nothing;
    if (!sync_group_ask(&mine, self.c_str(), console.c_str(), new_id.c_str())) {
        klog::debug("group", "ask refused by the rules (a bad id, or no room: {} member(s))", mine.n_members);
        return Change::Refused;
    }
    return Change::Done;
}

Change accept(SyncGroup& mine, const std::string& self, const Console& from, const std::vector<Console>& all,
              std::vector<std::string>* also_asked)
{
    if (mine.newer || from.status != Status::Request || !sync_group_id_ok(from.group.c_str())) return Change::Refused;
    if (active(mine) && from.group != mine.id) return Change::OtherGroup;
    // Its card as the view tells it: the group it asks this console into. The
    // revision is not told: the agent takes the group's settings from it next.
    SyncGroup card;
    sync_group_clear(&card);
    card.valid = true;
    std::snprintf(card.id, sizeof(card.id), "%s", from.group.c_str());
    card.n_members = 1;
    std::snprintf(card.members[0].id, sizeof(card.members[0].id), "%s", self.c_str());
    card.members[0].state = SyncMember_Asked;
    if (!sync_group_accept(&mine, self.c_str(), from.id.c_str(), &card)) {
        klog::debug("group", "accept refused by the rules ({} member(s))", mine.n_members);
        return Change::Refused;
    }
    // The group's other consoles: asked at once, so that they only have to accept.
    for (const Console& c : all) {
        if (c.id == from.id || c.id == self || c.status != Status::Seen || c.group != from.group) continue;
        if (!sync_group_ask(&mine, self.c_str(), c.id.c_str(), mine.id)) continue;
        if (also_asked) also_asked->push_back(c.id);
    }
    return Change::Done;
}

Change leave(SyncGroup& mine, const std::string& self, const std::string& console)
{
    if (mine.newer) return Change::Refused;
    if (!sync_group_leave(&mine, self.c_str(), console.c_str())) return Change::Nothing;
    return Change::Done;
}

const Console* newer_settings(uint32_t mine, const std::vector<Console>& list)
{
    const Console* out = nullptr;
    if (mine == 0) return out;
    for (const Console& c : list)
        if (c.status == Status::Linked && c.time_rev > mine && (!out || c.time_rev > out->time_rev)) out = &c;
    return out;
}

Today today(const SyncGroup& mine, const Common& common)
{
    Today t;
    // What the group shares is the day's limit, which the agent tells: none,
    // or a day without a limit, and there is nothing to say.
    if (!active(mine) || !common.valid || common.status == SyncCommon_Off || common.quota_min <= 0) return t;
    t.extra_min = std::max(common.extra_min, 0);
    t.quota_min = common.quota_min + t.extra_min;
    if (common.status == SyncCommon_Waiting || common.others_min < 0) {
        t.kind = Today::Kind::Unknown;
        return t;
    }
    t.kind = Today::Kind::Known;
    t.others_min = common.others_min;
    t.left_min = common.left_min;
    t.degraded = common.status == SyncCommon_Degraded || common.status == SyncCommon_Isolated;
    t.applied = common.applied;
    return t;
}

int extra_ceiling(const Common& common, int extra_min)
{
    if (!common.valid || common.quota_min <= 0 || common.others_min < 0 || extra_min < 0) return -1;
    return std::clamp(common.quota_min + extra_min - common.others_min, 0, 1439);
}

}   // namespace linked_logic

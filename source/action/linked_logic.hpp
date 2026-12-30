// linked_logic — the consoles linked to this one, as the screens need them:
// the agent's two documents read (sync/group_view.json, sync/common.json), the
// list of consoles to show with what each is to this one, and the changes a
// parent makes to group.json (ask, accept, refuse or unlink). The group itself
// and its rules are boreale-link's (sync_group.h, sync_common.h); this adds
// nothing to them. Pure: no console, no UI, no file (tests/linked_logic).
//
// Both documents follow the schema rule (docs/contributing/formats.md): a
// missing or unreadable one is "nothing known", a newer `schema` is read as
// absent, an unknown key or word is skipped. Neither is ever written here.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "sync/sync_common.h"
#include "sync/sync_group.h"

namespace linked_logic
{

// What another console is to this one (sync_group.h's SyncPeerStatus).
enum class Status
{
    Request,   // it asks for a link: to accept or refuse here
    Linked,
    Waiting,   // this console asked, it has not answered
    Seen,      // on the broker, nothing between the two
    Left,      // unlinked or refused here; it has not seen it yet
};

struct Console
{
    std::string id;
    std::string name;     // "" not known (its card was never read)
    std::string model;    // "switch", "switch2" … "" not known
    Status      status = Status::Seen;
    int         online = -1;      // 1, 0, -1 not known (only followed once linked)
    std::string group;            // its own group's id, "" none or not known
    uint32_t    time_rev = 0;     // the revision of the play-time settings it tells, 0 not told
    // Seen, and in this console's group through another member: the two are
    // still to link (each pair confirms).
    bool same_group = false;
    // Seen, and it refused the link this console asked for: asking again is
    // possible, and the agent drops the word then.
    bool refused = false;
};

struct View
{
    bool        valid = false;   // a readable document of a known schema
    bool        newer = false;
    std::string self;            // this console's id, as the agent goes by
    uint32_t    time_rev = 0;    // the revision of the settings this console tells, 0 none
    std::vector<Console> consoles;
};
View parse_view(const std::string& text);

enum class How { Live, Away, Stale, Unknown };

struct Member
{
    std::string id;
    int online = -1;
    How how = How::Unknown;
    int used_min = -1, buffer_min = 0, counted_min = 0;
};

struct Common
{
    bool valid = false;
    bool newer = false;
    SyncCommonStatus status = SyncCommon_Off;
    // quota_min: what the group shares that day, the day's limit; extra_min
    // the extra time given to the whole group today, on top of it.
    int  quota_min = 0, offline_cap_min = SYNC_GROUP_OFFLINE_CAP_DEFAULT, reserved_min = 0, extra_min = 0;
    bool conflict = false;
    bool applied = false;     // the agent holds this console's limit to it
    int  limit_min = -1;      // this console's ceiling today
    int  own_min = -1, others_min = -1, played_min = -1, left_min = -1;   // -1 not known
    std::vector<Member> members;
};
Common parse_common(const std::string& text);

// The consoles to show: every one the agent saw, and the members it never
// saw, each with what `mine` (group.json, which PlayGuard writes first and the
// view follows) says of it. Requests first, then the linked ones, the ones
// asked, the ones of the same group still to link, the others, the ones left;
// by name within each.
std::vector<Console> consoles(const SyncGroup& mine, const View& view);

// How many of them are linked.
size_t linked_count(const std::vector<Console>& list);

// A group's id from four random bytes: 8 hex digits.
std::string group_id(const uint8_t random[4]);

enum class Change
{
    Done,
    Nothing,      // already so
    Refused,      // not possible: a bad id, no room left (8 consoles), a file of a newer version
    OtherGroup,   // this console is linked in another group: it leaves that one first
};

// This console asks `console` for a link; `new_id` is the group's id when it
// has none yet.
Change ask(SyncGroup& mine, const std::string& self, const std::string& console, const std::string& new_id);
// This console accepts the request of `from` (as consoles() gave it): it joins
// its group (the agent then takes the group's settings from it, its play-time
// settings included). `also_asked` gets the consoles of that group this
// one is not linked to yet, asked in the same go: each pair confirms, so the
// other members only have to accept.
Change accept(SyncGroup& mine, const std::string& self, const Console& from, const std::vector<Console>& all,
              std::vector<std::string>* also_asked = nullptr);
// Unlinks `console`, takes a request back, or refuses one.
Change leave(SyncGroup& mine, const std::string& self, const std::string& console);

// A linked console that tells newer play-time settings than this one (`mine`,
// the view's revision): this console's agent takes them once PlayGuard is no
// longer in front. nullptr when there is none, or nothing to compare.
const Console* newer_settings(uint32_t mine, const std::vector<Console>& list);

// What the group's time is today, for a line: Off (no linked console, or a day
// without a limit, which shares nothing), Unknown (the agent has not worked
// this console's part out yet), or the figures.
struct Today
{
    enum class Kind { Off, Unknown, Known } kind = Kind::Off;
    int  quota_min = 0;     // shared that day, the group's extra time included
    int  extra_min = 0;     // of which extra time
    int  others_min = 0;    // played on the other consoles (their buffers included)
    int  left_min = -1;     // what this console may still play of it, -1 not known
    bool degraded = false;  // a console is away, or this one is alone
    bool applied = true;
};
Today today(const SyncGroup& mine, const Common& common);

// The ceiling the agent gives this console once the group has `extra_min` of
// extra time today (sync_common_plan's sum): what is shared less what the
// others counted, 0..1439. -1 when the agent has not told the figures.
int extra_ceiling(const Common& common, int extra_min);

}   // namespace linked_logic

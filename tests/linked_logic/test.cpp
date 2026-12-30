// Host tests for source/action/linked_logic.cpp: the agent's two documents
// read with the schema rule (absent, newer, unknown field), the consoles to
// show with what each is to this one, a link asked for, accepted (the group's
// other consoles asked in the same go), refused and unlinked, and the group's
// time today.
#include "check.h"

#include <string>
#include <vector>

#include "action/linked_logic.hpp"

using namespace linked_logic;

static const std::string SELF = "0a0a0a0a";
static const std::string A = "1a2b3c4d", B = "2b2b2b2b", C = "3c3c3c3c";

static const char* VIEW = R"({"schema":1,"console":"0a0a0a0a","id":null,"rev":0,"time":{"rev":3,"days":[60,60,60,60,60,60,60]},"sync":[],"active":false,"later":true,
 "consoles":[{"id":"2b2b2b2b","name":"Living room","model":"oled","status":"seen","online":null,"group":null,"time_rev":null},
             {"id":"1a2b3c4d","name":"Bedroom","model":"switch2","status":"request","online":null,"group":"7f3a9c21","time_rev":5,"more":1},
             {"id":"nope","name":"Bad id","status":"seen"},
             {"id":"3c3c3c3c","name":"Attic","model":"lite","status":"later_word","online":null,"group":"7f3a9c21","time_rev":2}]})";

static SyncGroup none()
{
    SyncGroup g;
    sync_group_clear(&g);
    return g;
}

static const Console* find(const std::vector<Console>& list, const std::string& id)
{
    for (const Console& c : list)
        if (c.id == id) return &c;
    return nullptr;
}

static void test_view()
{
    // Absent, unreadable, newer: nothing known, and never an error.
    CHECK(!parse_view("").valid && !parse_view("").newer);
    CHECK(!parse_view("{nope").valid);
    CHECK(!parse_view("[1,2]").valid);
    const View newer = parse_view(R"({"schema":2,"consoles":[{"id":"1a2b3c4d","status":"linked"}]})");
    CHECK(!newer.valid && newer.newer && newer.consoles.empty());
    // Unknown keys and words are skipped, a bad entry alone.
    const View v = parse_view(VIEW);
    CHECK(v.valid && v.self == SELF && v.consoles.size() == 3 && v.time_rev == 3);
    CHECK(v.consoles[0].name == "Living room" && v.consoles[0].status == Status::Seen && v.consoles[0].group.empty());
    CHECK(v.consoles[0].time_rev == 0 && v.consoles[0].online == -1);
    CHECK(v.consoles[1].status == Status::Request && v.consoles[1].group == "7f3a9c21" && v.consoles[1].time_rev == 5);
    CHECK(v.consoles[2].status == Status::Seen);   // a word of a later version
    // No schema counts as 1.
    CHECK(parse_view(R"({"consoles":[]})").valid);
}

// A console that refused the link this one asked for (the view says it while it is only seen).
static void test_refused()
{
    const std::string view = R"({"schema":1,"consoles":[{"id":"1a2b3c4d","name":"Bedroom","status":"seen","refused":true},
        {"id":"2b2b2b2b","name":"Living room","status":"seen","refused":"yes"},{"id":"3c3c3c3c","name":"Attic","status":"seen"}]})";
    const View v = parse_view(view);
    CHECK(v.consoles[0].refused && !v.consoles[1].refused && !v.consoles[2].refused);
    std::vector<Console> list = consoles(none(), v);
    CHECK(find(list, A)->refused && find(list, A)->status == Status::Seen);
    // Asked again: group.json says so before the view does, and the old answer is over.
    SyncGroup g = none();
    CHECK(ask(g, SELF, A, "7f3a9c21") == Change::Done);
    list = consoles(g, v);
    CHECK(find(list, A)->status == Status::Waiting && !find(list, A)->refused);
    // Only a console merely seen is said to have refused.
    const View odd = parse_view(R"({"schema":1,"consoles":[{"id":"1a2b3c4d","status":"request","group":"7f3a9c21","refused":true}]})");
    list = consoles(none(), odd);
    CHECK(!find(list, A)->refused);
}

static void test_common()
{
    CHECK(!parse_common("").valid);
    CHECK(parse_common(R"({"schema":3,"status":"ok"})").newer);
    const Common c = parse_common(R"({"schema":1,"group":"7f3a9c21","active":true,"status":"degraded","local_date":"2026-12-29",
        "quota_min":120,"offline_cap_min":15,"reserved_min":0,"conflict":false,"applied":true,"limit_min":70,"own_min":40,
        "others_min":50,"played_min":90,"left_min":30,"new_key":[1],
        "members":[{"id":"1a2b3c4d","online":false,"how":"away","used_min":35,"buffer_min":15,"counted_min":50},
                   {"id":"2b2b2b2b","online":true,"how":"later","used_min":null,"buffer_min":0,"counted_min":0}]})");
    CHECK(c.valid && c.status == SyncCommon_Degraded && c.quota_min == 120 && c.applied && !c.conflict);
    CHECK(c.limit_min == 70 && c.own_min == 40 && c.others_min == 50 && c.left_min == 30);
    CHECK(c.members.size() == 2 && c.members[0].how == How::Away && c.members[0].buffer_min == 15 && c.members[0].online == 0);
    CHECK(c.members[1].how == How::Unknown && c.members[1].used_min == -1 && c.members[1].online == 1);
    // What is not known stays not known.
    const Common w = parse_common(R"({"schema":1,"status":"waiting","quota_min":120,"own_min":null,"others_min":null,"left_min":null})");
    CHECK(w.valid && w.status == SyncCommon_Waiting && w.own_min == -1 && w.others_min == -1 && w.left_min == -1);
    CHECK(parse_common(R"({"schema":1,"status":"word_of_later"})").status == SyncCommon_Off);
}

static void test_list()
{
    const View v = parse_view(VIEW);
    // No group: the request first, then the others by name.
    std::vector<Console> list = consoles(none(), v);
    CHECK(list.size() == 3 && list[0].id == A && list[0].status == Status::Request);
    CHECK(list[1].name == "Attic" && list[2].name == "Living room");
    CHECK(!list[1].same_group && linked_count(list) == 0);

    // group.json wins over a view that is a turn behind: B was just asked.
    SyncGroup g = none();
    CHECK(ask(g, SELF, B, "aaaa0001") == Change::Done);
    list = consoles(g, v);
    CHECK(find(list, B)->status == Status::Waiting && find(list, A)->status == Status::Request);
    // A member the agent never saw is listed, without a name.
    SyncGroup h = none();
    CHECK(ask(h, SELF, "9f9f9f9f", "aaaa0001") == Change::Done);
    list = consoles(h, v);
    CHECK(list.size() == 4 && find(list, "9f9f9f9f")->name.empty() && find(list, "9f9f9f9f")->status == Status::Waiting);
    // A view that still says "linked" of a console this one has no entry for: seen.
    const View stale = parse_view(R"({"schema":1,"consoles":[{"id":"1a2b3c4d","name":"Bedroom","status":"linked","online":true}]})");
    list = consoles(none(), stale);
    CHECK(list[0].status == Status::Seen && list[0].online == -1);
}

static void test_ask()
{
    SyncGroup g = none();
    CHECK(group_id((const uint8_t[]){ 0x7f, 0x3a, 0x9c, 0x21 }) == "7f3a9c21");
    CHECK(ask(g, SELF, SELF, "7f3a9c21") == Change::Refused);       // itself
    CHECK(ask(g, SELF, "zz", "7f3a9c21") == Change::Refused);       // not a console id
    CHECK(ask(g, SELF, A, "") == Change::Refused);                   // no id for a new group
    CHECK(ask(g, SELF, A, "7f3a9c21") == Change::Done && std::string(g.id) == "7f3a9c21");
    CHECK(ask(g, SELF, A, "ffff0000") == Change::Nothing);           // already asked
    CHECK(ask(g, SELF, B, "ffff0000") == Change::Done && std::string(g.id) == "7f3a9c21");   // the group keeps its id
    // Taken back, then asked again.
    CHECK(leave(g, SELF, A) == Change::Done && leave(g, SELF, A) == Change::Nothing);
    CHECK(ask(g, SELF, A, "ffff0000") == Change::Done);
    // Eight consoles at most: seven others.
    SyncGroup full = none();
    for (int i = 0; i < 7; i++) CHECK(ask(full, SELF, "c000000" + std::to_string(i), "7f3a9c21") == Change::Done);
    CHECK(ask(full, SELF, "c0000007", "7f3a9c21") == Change::Refused);
    // A file of a newer version is never changed.
    SyncGroup newer = none();
    newer.newer = true;
    CHECK(ask(newer, SELF, A, "7f3a9c21") == Change::Refused && leave(newer, SELF, A) == Change::Refused);
}

static void test_accept()
{
    const View v = parse_view(VIEW);
    std::vector<Console> list = consoles(none(), v);
    // Only a request is accepted.
    SyncGroup g = none();
    CHECK(accept(g, SELF, *find(list, B), list) == Change::Refused);
    // Accepting A joins its group, and asks C, a member of that group, in the same go.
    std::vector<std::string> more;
    CHECK(accept(g, SELF, *find(list, A), list, &more) == Change::Done);
    CHECK(std::string(g.id) == "7f3a9c21" && sync_group_active(&g));
    CHECK(sync_group_member(&g, A.c_str())->state == SyncMember_Linked);
    CHECK(more.size() == 1 && more[0] == C && sync_group_member(&g, C.c_str())->state == SyncMember_Asked);
    CHECK(!sync_group_member(&g, B.c_str()));   // B is in no group: left alone
    list = consoles(g, v);
    CHECK(find(list, A)->status == Status::Linked && find(list, C)->status == Status::Waiting && linked_count(list) == 1);

    // Linked in one group, a request from another: that group is left first.
    SyncGroup other = none();
    CHECK(ask(other, SELF, B, "aaaa0001") == Change::Done);
    other.members[0].state = SyncMember_Linked;
    list = consoles(other, v);
    CHECK(accept(other, SELF, *find(list, A), list) == Change::OtherGroup);
    CHECK(std::string(other.id) == "aaaa0001" && other.n_members == 1);
    // Only asked elsewhere (no link yet): the request is accepted, the group changes.
    SyncGroup asked = none();
    CHECK(ask(asked, SELF, B, "aaaa0001") == Change::Done);
    list = consoles(asked, v);
    CHECK(accept(asked, SELF, *find(list, A), list) == Change::Done && std::string(asked.id) == "7f3a9c21");

    // Refusing a request leaves a `left` entry for the other console to read.
    SyncGroup no = none();
    CHECK(leave(no, SELF, A) == Change::Done);
    CHECK(sync_group_member(&no, A.c_str())->state == SyncMember_Left && !sync_group_active(&no));
}

static void test_same_group()
{
    // Linked to A; C is in A's group and not linked here yet: to link, in amber.
    const View v = parse_view(VIEW);
    std::vector<Console> list = consoles(none(), v);
    SyncGroup g = none();
    CHECK(accept(g, SELF, *find(list, A), list) == Change::Done);
    CHECK(leave(g, SELF, C) == Change::Done);
    g.n_members = 1;   // as once C has seen it
    list = consoles(g, v);
    CHECK(find(list, C)->status == Status::Seen && find(list, C)->same_group);
    CHECK(!find(list, B)->same_group);
    // It comes before the consoles of no group.
    CHECK(list[0].id == A && list[1].id == C && list[2].id == B);
}

static void test_today()
{
    Common c = parse_common(R"({"schema":1,"status":"ok","quota_min":120,"applied":true,"own_min":10,"others_min":40,"played_min":50,"left_min":70})");
    // No group, a group nobody is linked in: off.
    CHECK(today(none(), c).kind == Today::Kind::Off);
    SyncGroup g = none();
    CHECK(ask(g, SELF, A, "7f3a9c21") == Change::Done);
    CHECK(today(g, c).kind == Today::Kind::Off);   // only asked
    g.members[0].state = SyncMember_Linked;
    Today t = today(g, c);
    CHECK(t.kind == Today::Kind::Known && t.quota_min == 120 && t.extra_min == 0 && t.others_min == 40 && t.left_min == 70 && !t.degraded &&
          t.applied);
    // The group's extra time is shared too.
    c.extra_min = 30;
    CHECK(today(g, c).quota_min == 150 && today(g, c).extra_min == 30);
    c.extra_min = 0;
    // Nothing told, or a day without a limit (status off): nothing to say.
    CHECK(today(g, Common{}).kind == Today::Kind::Off);
    c.status = SyncCommon_Off;
    CHECK(today(g, c).kind == Today::Kind::Off);
    c.status = SyncCommon_Waiting;
    CHECK(today(g, c).kind == Today::Kind::Unknown);
    c.status = SyncCommon_Degraded;
    c.applied = false;
    t = today(g, c);
    CHECK(t.kind == Today::Kind::Known && t.degraded && !t.applied);
}

// The limit extra time for the group gives this console: what is shared, less the others' part.
static void test_extra_ceiling()
{
    const Common c = parse_common(R"({"schema":1,"status":"ok","quota_min":120,"others_min":100,"extra_min":15})");
    CHECK(c.extra_min == 15);
    CHECK(extra_ceiling(c, 15) == 35 && extra_ceiling(c, 45) == 65);
    CHECK(extra_ceiling(c, 0) == 20);
    // The others past it all: nothing, never below.
    CHECK(extra_ceiling(parse_common(R"({"schema":1,"status":"ok","quota_min":30,"others_min":100})"), 15) == 0);
    CHECK(extra_ceiling(parse_common(R"({"schema":1,"status":"ok","quota_min":1439,"others_min":0})"), 60) == 1439);
    // Not told: unknown.
    CHECK(extra_ceiling(Common{}, 30) == -1);
    CHECK(extra_ceiling(parse_common(R"({"schema":1,"status":"waiting","quota_min":120,"others_min":null})"), 30) == -1);
}

static void test_newer_settings()
{
    const View v = parse_view(VIEW);
    SyncGroup g = none();
    std::vector<Console> list = consoles(none(), v);
    CHECK(accept(g, SELF, *find(list, A), list) == Change::Done);
    list = consoles(g, v);
    // A linked console tells revision 5: newer than 3, not than 5; nothing to compare without our own.
    CHECK(newer_settings(3, list) && newer_settings(3, list)->id == A);
    CHECK(!newer_settings(5, list));
    CHECK(!newer_settings(0, list));
}

int main()
{
    test_view();
    test_refused();
    test_common();
    test_list();
    test_ask();
    test_accept();
    test_same_group();
    test_today();
    test_extra_ceiling();
    test_newer_settings();
    return CHECK_DONE("linked_logic");
}

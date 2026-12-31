// The desktop build's agent_client: an agent simulated in the process, with
// the agent's own command dispatch (sysmodule/agent/source/agent_core.c).
// With PLAYGUARD_SIM_AGENT=running it runs as long as the simulated agent
// module does (PLAYGUARD_SIM_MODULES=agent:running; Connections › Components
// stops, starts and updates it): its exefs.nsp on the simulated SD card says
// which agent it is, one holding "old agent" speaking another protocol and
// one holding "broken agent" never answering. PLAYGUARD_SIM_AGENT_ORDER=
// "limit_uniform=90" hands PlayGuard that order once it said Hello. What
// PlayGuard pushes and answers is logged ("sim agent: …") for the smoke test.
// No broker: the simulated agent says it is online.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include <aurore.hpp>
#include <cstdio>
#include <cstring>
#include <ctime>

#include "core/sim_env.h"
#include "util/agent_client.hpp"
#include "util/group_store.hpp"
#include "util/modules.hpp"
#include "util/paths.hpp"
#include "util/sync_files.hpp"

#include "sim/sim_group.hpp"

#include "agent_core.h"
#include "bl_net.h"
#include "core/platform.h"
#include "sync/sync_ask.h"

namespace agent_client
{

namespace
{
AgentShared* s_agent = nullptr;
bool         s_open = false;
bool         s_order_sent = false;
SyncIntent   s_group_order{};
uint32_t     s_group_order_id = 0;
uint32_t     s_file_order_id = 1;
bool         s_confirms_orders = false;
SyncAsk      s_ask;                  // the child's time request, as the agent keeps it
uint32_t     s_ask_serial = 0;
uint8_t      s_ask_refused = 0;
uint32_t     s_answer_id = 0;        // the order that answers it
uint16_t     s_answer_min = 0;

uint64_t now_posix()
{
    u64 posix = 0;
    LocalTime t{};
    return time_local_now(&posix, &t) ? posix : (uint64_t)std::time(nullptr);
}

std::string today()
{
    u64 posix = 0;
    LocalTime t{};
    if (!time_local_now(&posix, &t)) return "";
    char day[24];   // room for what the compiler cannot bound
    std::snprintf(day, sizeof(day), "%04u-%02u-%02u", (unsigned)t.year, (unsigned)t.month, (unsigned)t.day);
    return day;
}

// What the installed exefs.nsp says: "old", "broken", "unconfirmed" (an agent from
// before AgentCmd_ConfirmsOrders) or "" (a good one).
std::string kind()
{
    std::string nsp;
    paths::read_file(modules::dir(paths::sd_root(), modules::get(modules::Id::Agent)) + "/exefs.nsp", nsp);
    if (nsp.contains("old agent")) return "old";
    if (nsp.contains("broken agent")) return "broken";
    if (nsp.contains("unconfirmed agent")) return "unconfirmed";
    return "";
}

bool present()
{
    const char* v = sim_env("PLAYGUARD_SIM_AGENT");
    if (!v || std::strcmp(v, "running")) return false;
    const bool up = sysmodule_running(modules::get(modules::Id::Agent).tid, nullptr) && kind() != "broken";
    if (!up && s_agent) {
        // The process ended: its session and its state with it.
        aurore::Logger::info("sim agent: stopped{}", s_open ? ", session lost" : "");
        s_open = false;
        delete s_agent;
        s_agent = nullptr;
    }
    return up;
}

AgentShared& agent()
{
    if (!s_agent) {
        s_agent = new AgentShared;
        agent_shared_init(s_agent, "9.9.9-sim");
        sync_ask_init(&s_ask);
        std::snprintf(s_agent->console_id, sizeof(s_agent->console_id), "5a0c3e11");
        s_agent->status.link.state = SyncLink_Online;
        s_agent->status.link.online_since_ms = bl_now_ms();
        s_agent->status.configured = 1;
        agent_log(s_agent, "simulated agent started");
    }
    return *s_agent;
}

// The agent loop's share of the time request (its ask_tick).
void ask_tick()
{
    AgentShared& a = agent();
    const SyncConf conf = sync_files::load();
    const uint64_t now = now_posix();
    const std::string day = today();
    sync_ask_tick(&s_ask, conf.time_requests, now, day.c_str());
    if (a.given_min) sync_ask_grant(&s_ask, a.given_min, now);
    a.given_min = 0;
    if (a.want_ask) {
        a.want_ask = false;
        const SyncAskBlock why = sync_ask_blocker(&s_ask, &conf, true, false, a.ask.limited_today != 0, now);
        if (why == SyncAskBlock_None) {
            sync_ask_make(&s_ask, a.ask.minutes, now, day.c_str(), now);
            aurore::Logger::info("sim agent: time request of {} min published", a.ask.minutes);
        }
        s_ask_refused = (uint8_t)why;
        s_ask_serial++;
    }
    AgentTimeRequest v;
    std::memset(&v, 0, sizeof(v));
    v.ts = s_ask.ts;
    v.minutes = s_ask.minutes;
    v.granted_min = s_ask.granted_min;
    v.status = (uint8_t)s_ask.status;
    v.enabled = conf.time_requests;
    v.block = (uint8_t)sync_ask_blocker(&s_ask, &conf, true, false, true, now);
    v.refused = s_ask_refused;
    v.serial = s_ask_serial;
    std::memcpy(v.id, s_ask.id, sizeof(v.id));
    a.time_request = v;
}

// What the agent's main loop does with what PlayGuard pushed: publishes it
// (here: logs it) and takes it.
void publish_pushed()
{
    AgentShared& a = agent();
    a.state_info.fresh = a.activity_info.fresh = a.names_info.fresh = a.week_info.fresh = false;
    for (int i = 0; i < AGENT_FINALS; i++)
        if (a.finals[i].fresh) {
            a.finals[i].fresh = false;
            aurore::Logger::info("sim agent: publish activity/{} ({} bytes)", a.finals[i].date, a.finals[i].len);
        }
}

Result call(uint32_t cmd, AgentCall& c)
{
    if (!present() || (!s_open && cmd != AgentCmd_Hello)) return 1;
    const Result rc = agent_dispatch(&agent(), cmd, &c);
    publish_pushed();
    ask_tick();
    // GetTimeRequest answers what the tick above just made of it.
    if (rc == 0 && cmd == AgentCmd_GetTimeRequest) std::memcpy(c.out, &agent().time_request, sizeof(AgentTimeRequest));
    return rc;
}

void confirms_group();
void confirms_orders_here();

// Hands PlayGuard the order "entity=payload".
void forward(const char* spec, uint32_t id)
{
    AgentOrder o;
    std::memset(&o, 0, sizeof(o));
    o.id = id;
    const char* eq = std::strchr(spec, '=');
    if (!eq) return;
    std::snprintf(o.entity, sizeof(o.entity), "%.*s", (int)(eq - spec), spec);
    std::snprintf(o.payload, sizeof(o.payload), "%s", eq + 1);
    // "time_request_answer=*:30": the waiting request's id, which a test cannot know.
    if (o.payload[0] == '*') {
        const std::string rest = o.payload + 1;
        std::snprintf(o.payload, sizeof(o.payload), "%s%s", s_ask.id, rest.c_str());
    }
    if (sync_apply_parse(o.entity, o.payload, std::strlen(o.payload), &o.intent) != SyncReason_None) return;
    if (sync_intent_is_group(o.intent.kind)) {
        // As the agent under "ask": only to a PlayGuard that said it can confirm it.
        if (!agent().app_confirms_group) return;
        s_group_order = o.intent;
        s_group_order_id = id;
    }
    if (sync_engine_order_approved(o.entity)) {
        // The agent declines by itself; a grant goes to PlayGuard like any order.
        if (!o.intent.minutes) {
            sync_ask_decline(&s_ask, now_posix());
            aurore::Logger::info("sim agent: time request declined");
            return;
        }
        s_answer_id = id;
        s_answer_min = (uint16_t)o.intent.minutes;
    }
    // As the agent: an order from a public broker without TLS is confirmed on the console.
    const SyncConf link = sync_files::load();
    o.confirm = s_confirms_orders && !link.tls && link.host[0] && bl_net_host_local(link.host) == 0;
    agent_forward(&agent(), &o);
}

// The order of PLAYGUARD_SIM_AGENT_ORDER, once.
void hand_order()
{
    const char* spec = sim_env("PLAYGUARD_SIM_AGENT_ORDER");
    if (s_order_sent || !spec || !std::strchr(spec, '=')) return;
    s_order_sent = true;
    forward(spec, 1);
}

// The orders a test writes while PlayGuard runs: the file named by
// PLAYGUARD_SIM_AGENT_ORDER_FILE, one "entity=payload", taken and removed.
void hand_file_order()
{
    const char* path = sim_env("PLAYGUARD_SIM_AGENT_ORDER_FILE");
    std::string spec;
    if (!path || !paths::read_file(path, spec) || spec.empty()) return;
    std::remove(path);
    while (!spec.empty() && (spec.back() == '\n' || spec.back() == '\r')) spec.pop_back();
    forward(spec.c_str(), ++s_file_order_id);
}

void confirms_group()
{
    const uint8_t on = 1;
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.in = &on;
    c.in_len = 1;
    call(AgentCmd_ConfirmsGroup, c);
}

void confirms_orders_here()
{
    s_confirms_orders = false;
    if (kind() == "unconfirmed") {
        aurore::Logger::info("sim agent: an earlier agent, it does not ask before an order from a public broker");
        return;
    }
    const uint8_t on = 1;
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.in = &on;
    c.in_len = 1;
    s_confirms_orders = call(AgentCmd_ConfirmsOrders, c) == 0;
}

// A confirmed order for the group: what the agent then does with group.json.
void apply_group_order()
{
    group_store::Loaded l = group_store::load();
    const std::time_t now = std::time(nullptr);
    std::tm           tm{};
    localtime_r(&now, &tm);
    char today[11];
    std::strftime(today, sizeof(today), "%Y-%m-%d", &tm);
    bool             changed = false;
    const SyncReason reason = sync_group_order(&l.group, &s_group_order, today, &changed);
    if (reason == SyncReason_None && changed && group_store::save(l)) {
        aurore::Logger::info("sim agent: order for the group applied, revision {}", (unsigned)l.group.rev);
        sim_group::turn();
    } else
        aurore::Logger::info("sim agent: order for the group: {}{}", sync_reason_name(reason), changed ? "" : ", nothing changed");
}
}   // namespace

bool available()
{
    return present();
}

bool open(AgentHelloReply* reply, Result* rc_out)
{
    std::memset(reply, 0, sizeof(*reply));
    if (!present()) return false;
    if (kind() == "old") {
        // An agent of an older protocol: the reply, no session.
        std::snprintf(reply->version, sizeof(reply->version), "0.9.0-sim");
        aurore::Logger::info("sim agent: Hello -> refused (old agent)");
        return true;
    }
    AgentHello hello;
    std::memset(&hello, 0, sizeof(hello));
    hello.protocol = AGENT_PROTOCOL;
    std::snprintf(hello.version, sizeof(hello.version), "sim");
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.in = &hello;
    c.in_len = sizeof(hello);
    c.out = reply;
    c.out_cap = sizeof(*reply);
    const Result rc = call(AgentCmd_Hello, c);
    if (rc_out) *rc_out = rc;
    s_open = rc == 0 && reply->accepted;
    aurore::Logger::info("sim agent: Hello -> {}", s_open ? "accepted" : "refused");
    if (s_open) confirms_group();
    if (s_open) confirms_orders_here();
    if (s_open) hand_order();
    if (s_open) sim_group::turn();   // the agent reads group.json at its start
    return rc == 0;
}

void close()
{
    if (!s_open) return;
    s_open = false;
    s_confirms_orders = false;
    if (s_agent) agent_session_closed(s_agent);
    aurore::Logger::info("sim agent: session closed");
}

bool confirms_orders()
{
    return s_confirms_orders;
}

bool connected()
{
    return s_open && present();
}

Result set_foreground(bool on)
{
    const uint8_t v = on ? 1 : 0;
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.in = &v;
    c.in_len = 1;
    return call(AgentCmd_SetForeground, c);
}

static Result send_buffer(uint32_t cmd, const std::string& data)
{
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.buf = data.data();
    c.buf_len = data.size();
    const Result rc = call(cmd, c);
    aurore::Logger::info("sim agent: push {} ({} bytes) -> {}", cmd, data.size(), rc);
    return rc;
}

Result push(AgentCmd cmd, const std::string& doc)
{
    return send_buffer(cmd, doc);
}

Result push_final(const std::string& date, const std::string& doc)
{
    return send_buffer(AgentCmd_PushFinal, date + "\n" + doc);
}

Result pop_order(AgentOrder* out)
{
    hand_file_order();
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.buf_out = out;
    c.buf_out_cap = sizeof(*out);
    return call(AgentCmd_PopOrder, c);
}

Result order_result(const AgentResult& r)
{
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.in = &r;
    c.in_len = sizeof(r);
    const Result rc = call(AgentCmd_OrderResult, c);
    aurore::Logger::info("sim agent: order {} -> {}", r.id, r.applied ? "applied" : sync_reason_name((SyncReason)r.reason));
    if (r.id == s_group_order_id && r.applied) apply_group_order();
    if (r.id == s_group_order_id) s_group_order_id = 0;
    if (r.id == s_answer_id && r.applied) sync_ask_grant(&s_ask, s_answer_min, now_posix());
    if (r.id == s_answer_id) s_answer_id = 0;
    return rc;
}

static Result plain(uint32_t cmd)
{
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    return call(cmd, c);
}

Result ask_time(const AgentAskTime& ask)
{
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.in = &ask;
    c.in_len = sizeof(ask);
    return call(AgentCmd_AskTime, c);
}

Result give_time(uint16_t minutes)
{
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.in = &minutes;
    c.in_len = sizeof(minutes);
    return call(AgentCmd_GiveTime, c);
}

Result time_request(AgentTimeRequest* out)
{
    std::memset(out, 0, sizeof(*out));
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.out = out;
    c.out_cap = sizeof(*out);
    return call(AgentCmd_GetTimeRequest, c);
}

Result sync_now()
{
    return plain(AgentCmd_SyncNow);
}

Result reload()
{
    aurore::Logger::info("sim agent: reload");
    const Result rc = plain(AgentCmd_ReloadConfig);
    if (rc == 0) sim_group::turn();   // PlayGuard saved: group.json is read again
    return rc;
}

Result status(AgentStatus* out)
{
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.buf_out = out;
    c.buf_out_cap = sizeof(*out);
    return call(AgentCmd_GetStatus, c);
}

Result records(AgentRecords* out)
{
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.out = out;
    c.out_cap = sizeof(*out);
    return call(AgentCmd_GetRecords, c);
}

Result log(std::string* out)
{
    std::string text(AGENT_LOG_LINES * AGENT_LOG_LINE + 1, '\0');
    AgentCall c;
    std::memset(&c, 0, sizeof(c));
    c.buf_out = &text[0];
    c.buf_out_cap = text.size();
    const Result rc = call(AgentCmd_GetLog, c);
    if (rc == 0) out->assign(text.c_str());
    return rc;
}

}   // namespace agent_client

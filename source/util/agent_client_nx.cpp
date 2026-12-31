// agent_client on the console: a session on pg:agent (agent_client.hpp).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#ifdef __SWITCH__
#include "util/agent_client.hpp"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <switch.h>

#include <aurore.hpp>
#include <string>

#include "app.hpp"
#include "util/kaihen_plugin.hpp"
#include "util/kaihen_session.hpp"

namespace agent_client
{

namespace
{
Service s_srv;
std::atomic<bool> s_open = false;   // the diagnostic report asks from its own thread
std::atomic<bool> s_confirms_orders = false;

// Atmosphère's sm answers whether a service is registered (command 65100,
// as libstratosphere's smAtmosphereHasService): asking sm for one that is
// not would wait until it is.
bool has_service(const char* name)
{
    const SmServiceName n = smEncodeName(name);
    u8 has = 0;
    const Result rc = hosversionAtLeast(12, 0, 0) ? tipcDispatchInOut(smGetServiceSessionTipc(), 65100, n, has)
                                                  : serviceDispatchInOut(smGetServiceSession(), 65100, n, has);
    return R_SUCCEEDED(rc) && has;
}

// A call that failed because the agent went away ends the session.
Result checked(Result rc)
{
    if (R_FAILED(rc) && R_MODULE(rc) == Module_Kernel) close();
    return rc;
}
}   // namespace

bool available()
{
    if (s_open) return true;
    // A Switch 2 has no service to look up: kaiHEN lists what its plugins publish.
    return app::switch2() ? kaihen_session::published(kaihen_plugin::AGENT) : has_service(AGENT_SERVICE_NAME);
}

static Result send_buffer(u32 cmd, const void* data, size_t size);

// After each Hello: this PlayGuard can ask the parent about an order for the
// group of linked consoles (under "ask", the agent only hands those to one
// that says so). An agent from before answers AGENT_RC_UNKNOWN_CMD.
static void confirms_group()
{
    const u8 on = 1;
    const Result rc = checked(serviceDispatchIn(&s_srv, AgentCmd_ConfirmsGroup, on));
    if (R_SUCCEEDED(rc)) aurore::Logger::debug("agent: told that orders for the group can be confirmed here");
    else if (rc == AGENT_RC_UNKNOWN_CMD) aurore::Logger::debug("agent: an earlier agent, orders for the group are not handed over");
    else aurore::Logger::warning("agent: not told that group orders can be confirmed here: {:#x}", (unsigned)rc);
}

// The same for any order the agent marks (AgentOrder.confirm: the broker is public and
// without TLS).
static void confirms_orders_here()
{
    const u8 on = 1;
    const Result rc = checked(serviceDispatchIn(&s_srv, AgentCmd_ConfirmsOrders, on));
    s_confirms_orders = R_SUCCEEDED(rc);
    if (R_SUCCEEDED(rc)) aurore::Logger::debug("agent: told that orders can be confirmed here");
    else if (rc == AGENT_RC_UNKNOWN_CMD) aurore::Logger::info("agent: an earlier agent, it does not ask before an order from a public broker");
    else aurore::Logger::warning("agent: not told that orders can be confirmed here: {:#x}", (unsigned)rc);
}

bool confirms_orders()
{
    return s_confirms_orders;
}

bool open(AgentHelloReply* reply, Result* rc_out)
{
    std::memset(reply, 0, sizeof(*reply));
    if (!s_open) {
        if (!available()) return false;
        const Result rc = app::switch2() ? kaihen_session::open(kaihen_plugin::AGENT, &s_srv) : smGetService(&s_srv, AGENT_SERVICE_NAME);
        if (rc_out) *rc_out = rc;
        if (R_FAILED(rc)) return false;
        s_open = true;
    }
    AgentHello hello;
    std::memset(&hello, 0, sizeof(hello));
    hello.protocol = AGENT_PROTOCOL;
    std::snprintf(hello.version, sizeof(hello.version), "%s", app::build(sizeof(hello.version)).c_str());
    const Result rc = checked(serviceDispatchInOut(&s_srv, AgentCmd_Hello, hello, *reply));
    if (rc_out) *rc_out = rc;
    if (R_FAILED(rc)) {
        close();
        return false;
    }
    if (!reply->accepted) {
        close();   // another protocol: nothing more to say
        return true;
    }
    // Hello's version field is cut at AGENT_WIRE_VERSION_MAX - 1 characters: a longer build
    // ("1.10.0-dev.12345+abcdef0") goes whole in its own command. An agent from before it
    // answers AGENT_RC_UNKNOWN_CMD and keeps the cut one: not an error.
    const std::string whole = app::build(256);
    if (whole.size() >= AGENT_WIRE_VERSION_MAX) {
        const Result vrc = send_buffer(AgentCmd_SetAppVersion, whole.data(), whole.size());
        aurore::Logger::debug("agent: whole version sent ({} characters): {:#x}", whole.size(), (unsigned)vrc);
    }
    confirms_group();
    confirms_orders_here();
    return true;
}

void close()
{
    if (!s_open) return;
    serviceClose(&s_srv);
    s_open = false;
    s_confirms_orders = false;
}

bool connected()
{
    return s_open;
}

Result set_foreground(bool on)
{
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    const u8 v = on ? 1 : 0;
    return checked(serviceDispatchIn(&s_srv, AgentCmd_SetForeground, v));
}

static Result send_buffer(u32 cmd, const void* data, size_t size)
{
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatch(&s_srv, cmd,
                                   .buffer_attrs = { SfBufferAttr_In | SfBufferAttr_HipcMapAlias },
                                   .buffers = { { data, size } }));
}

static Result receive_buffer(u32 cmd, void* data, size_t size)
{
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatch(&s_srv, cmd,
                                   .buffer_attrs = { SfBufferAttr_Out | SfBufferAttr_HipcMapAlias },
                                   .buffers = { { data, size } }));
}

Result push(AgentCmd cmd, const std::string& doc)
{
    return send_buffer(cmd, doc.data(), doc.size());
}

Result push_final(const std::string& date, const std::string& doc)
{
    const std::string data = date + "\n" + doc;
    return send_buffer(AgentCmd_PushFinal, data.data(), data.size());
}

Result pop_order(AgentOrder* out)
{
    std::memset(out, 0, sizeof(*out));
    return receive_buffer(AgentCmd_PopOrder, out, sizeof(*out));
}

Result order_result(const AgentResult& r)
{
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatchIn(&s_srv, AgentCmd_OrderResult, r));
}

Result ask_time(const AgentAskTime& ask)
{
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatchIn(&s_srv, AgentCmd_AskTime, ask));
}

Result give_time(uint16_t minutes)
{
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatchIn(&s_srv, AgentCmd_GiveTime, minutes));
}

Result time_request(AgentTimeRequest* out)
{
    std::memset(out, 0, sizeof(*out));
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatchOut(&s_srv, AgentCmd_GetTimeRequest, *out));
}

static Result plain(u32 cmd)
{
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatch(&s_srv, cmd));
}

Result sync_now()
{
    return plain(AgentCmd_SyncNow);
}

Result reload()
{
    return plain(AgentCmd_ReloadConfig);
}

Result status(AgentStatus* out)
{
    std::memset(out, 0, sizeof(*out));
    return receive_buffer(AgentCmd_GetStatus, out, sizeof(*out));
}

Result records(AgentRecords* out)
{
    std::memset(out, 0, sizeof(*out));
    if (!s_open) return MAKERESULT(Module_Libnx, LibnxError_NotInitialized);
    return checked(serviceDispatchOut(&s_srv, AgentCmd_GetRecords, *out));
}

Result log(std::string* out)
{
    std::string text(AGENT_LOG_LINES * AGENT_LOG_LINE + 1, '\0');
    const Result rc = receive_buffer(AgentCmd_GetLog, &text[0], text.size());
    if (R_SUCCEEDED(rc)) out->assign(text.c_str());
    return rc;
}

}   // namespace agent_client
#endif   // __SWITCH__

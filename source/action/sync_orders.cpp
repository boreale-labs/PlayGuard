// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/sync_orders.hpp"

#include <aurore.hpp>
#include <format>
#include <vector>

#include "action/breaks_flow.hpp"
#include "action/week_budget_flow.hpp"
#include "action/history_flow.hpp"
#include "action/linked_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/pt_flow.hpp"
#include "action/session_pause.hpp"
#include "action/time_up_screen.hpp"
#include "action/session_pause_logic.hpp"
#include "sync/sync_engine.h"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/group_store.hpp"
#include "util/config.hpp"
#include "util/date.hpp"
#include "util/profiles.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;

namespace sync_orders
{

namespace
{
std::string on_off(const char* on_key, const char* off_key, bool on)
{
    return aurore::getStr(on ? on_key : off_key);
}

// A saved profile's limits, by its display name (sync_exec's callback).
bool profile_days(void*, const char* name, uint16_t days[7])
{
    for (const auto& p : profiles::list())
        if (p.name == name) {
            for (int d = 0; d < 7; d++) days[d] = p.days[(size_t)d];
            return true;
        }
    return false;
}

std::vector<int> values(const int* v, int n)
{
    return std::vector<int>(v, v + n);
}

// The change history, as for the same change made on the console. `before`
// is the play timer before a bedtime change; none for a change the agent made
// (at `when`), whose bedtime is recorded as it was asked.
// A change the console refused with its error code: in the history as the
// same change refused on the console is (amber, never put back). PlayGuard's
// own refusals (the play timer counting, the parent declining, read-only, a
// value out of range) reached nothing on the console and are only answered.
void record_refused(const Order& o, const SyncOutcome& out, const std::string& source)
{
    const std::string detail = o.intent.kind == SyncIntent_Profile ? std::string(o.intent.profile) : std::string();
    const auto one = [](int v) { return v >= 0 ? std::vector<int>{ v } : std::vector<int>{}; };
    switch (out.change) {
        case SyncChange_Limits:
            history_flow::record_failure("limits", out.rc, values(out.before, 7), values(out.after, 7), source, detail);
            break;
        case SyncChange_Level:
            history_flow::record_failure("level", out.rc, one(out.before[0]), { out.after[0] }, source);
            break;
        case SyncChange_Vr: history_flow::record_failure("vr", out.rc, one(out.before[0]), { out.after[0] }, source); break;
        case SyncChange_Custom: history_flow::record_failure("custom", out.rc, {}, {}, source); break;
        case SyncChange_Alarm: history_flow::record_failure("alarm", out.rc, {}, {}, source); break;
        case SyncChange_Bedtime:
            history_flow::record_failure("bedtime", out.rc, {}, {}, source, o.entity + " = " + o.payload);
            break;
        case SyncChange_Unlock: history_flow::record_failure("unlock", out.rc, {}, {}, source); break;
        case SyncChange_Relock: history_flow::record_failure("relock", out.rc, {}, {}, source); break;
        default: break;   // nothing was asked of the console yet (it could not be read)
    }
}

void record(const Order& o, const SyncOutcome& out, const PtState* before, const std::string& when = "")
{
    const std::string source = out.source ? out.source : "remote";
    if (!out.applied && out.reason == SyncReason_PctlError) record_refused(o, out, source);
    if (!out.applied || !out.changed) return;
    const std::string detail = o.intent.kind == SyncIntent_Profile ? std::string(o.intent.profile) : std::string();
    switch (out.change) {
        case SyncChange_Limits:
            history_flow::record_values("limits", values(out.before, 7), values(out.after, 7), source, detail, when);
            break;
        case SyncChange_Level:
            if (out.before[0] >= 0)
                history_flow::record_values("level", { out.before[0] }, { out.after[0] }, "remote", "", when);
            break;
        case SyncChange_Custom:
            history_flow::record_values("custom", values(out.before, 3), values(out.after, 3), "remote", "", when);
            break;
        case SyncChange_Vr:
            if (out.before[0] >= 0) history_flow::record_values("vr", { out.before[0] }, { out.after[0] }, "remote", "", when);
            break;
        case SyncChange_Alarm:
            if (out.before[0] >= 0)
                history_flow::record_values("alarm", { out.before[0] }, { out.after[0] }, "remote", "", when);
            break;
        case SyncChange_Bedtime: {
            if (!before) {
                history_flow::record_event("bedtime", "remote", o.entity + " = " + o.payload, when);
                break;
            }
            PtState after;
            pctl_play_timer_query(&after);
            if (!before->valid || !after.valid) break;
            const std::string from = pt_flow::bedtime_text(*before), to = pt_flow::bedtime_text(after);
            if (from != to) history_flow::record_event("bedtime", "remote", from + " → " + to);
            break;
        }
        case SyncChange_Unlock: history_flow::record_event("unlock", "remote", "", when); break;
        case SyncChange_Relock: history_flow::record_event("relock", "remote", "", when); break;
        default: break;
    }
    if (o.intent.kind == SyncIntent_ConsoleLock && out.console_lock_after >= 0)
        history_flow::record_values("console_lock", { out.console_lock_after ? 0 : 1 }, { out.console_lock_after },
                                    "remote", "", when);
}

// What must be put back later (an unlock, the extra time, the console lock's
// limits) on the SD card before the console changes, as PlayGuard's own
// changes do (pt_flow, console_lock): state.json written now, not queued.
bool save_records(void*, const SyncRecords* r)
{
    if (!sync_files::records_into(*r, config::get())) return true;
    return ui::save_config_now();
}

// The limits an order gives, kept in rules.json too while its rules are on:
// else the agent would lower them back to the old week within a minute.
bool take_days(void* ctx, uint16_t days[7], uint8_t mask)
{
    return week_budget_flow::take_order_days(*static_cast<week_budget_flow::OrderDays*>(ctx), days, mask);
}

void days_done(void* ctx, bool written)
{
    week_budget_flow::order_days_done(*static_cast<week_budget_flow::OrderDays*>(ctx), written);
}

// Extra time during a pause counts from the day's own limit, as on the console.
bool parent_today(void*, uint16_t console, uint16_t* limit)
{
    return week_budget_flow::parent_today(ui::today_weekday(), console, *limit);
}

// One line per order result: Info when it was applied, Warning when the order
// was refused or failed, Info when the parent declined it here.
void log_result(const Order& o, const SyncOutcome& out)
{
    if (out.applied)
        aurore::Logger::info("sync: {}={} -> applied{}", o.entity, logged_payload(o.entity, o.payload), out.changed ? "" : " (nothing changed)");
    else if (out.reason == SyncReason_NotConfirmed && !out.rc)
        aurore::Logger::info("sync: {}={} -> declined at the console", o.entity, logged_payload(o.entity, o.payload));
    else
        aurore::Logger::warning("sync: {}={} -> refused: {} (rc 0x{:08X})", o.entity, logged_payload(o.entity, o.payload), sync_reason_name(out.reason),
                                (unsigned)out.rc);
    aurore::Logger::debug("sync: {} result: change {}, {} value(s), source '{}', relock {}", o.entity, (int)out.change, out.n,
                          out.source ? out.source : "", out.relock_failed ? "failed" : "fine");
}

SyncOutcome execute(const Order& o, bool remote_timer_writes)
{
    aurore::Logger::debug("sync: running order {}={} (kind {}, timer writes {})", o.entity, logged_payload(o.entity, o.payload), (int)o.intent.kind,
                          remote_timer_writes ? "allowed" : "off");
    // Protection › Pause parental controls while I'm in PlayGuard: the
    // console's unlock is then PlayGuard's own, ended as the parent leaves.
    const SyncIntentKind kind = o.intent.kind;
    // The pauses and the weekly budget are rules.json's, not the console's: no unlock, no history.
    if (sync_intent_is_breaks(kind)) {
        const SyncOutcome out = breaks_flow::take_order(o.intent, remote_timer_writes);
        log_result(o, out);
        return out;
    }
    if (sync_intent_is_week_budget(kind)) {
        const SyncOutcome out = week_budget_flow::take_order(o.intent, remote_timer_writes);
        log_result(o, out);
        return out;
    }
    const auto pause = session_pause_logic::on_remote(session_pause::active(), kind == SyncIntent_Unlock,
                                                      kind == SyncIntent_LockNow);
    // Already unlocked: kept so once PlayGuard is left (before the records,
    // which say whether to undo it at the next start, are read).
    if (pause == session_pause_logic::Remote::Adopt) {
        aurore::Logger::info("sync: the console was already unlocked, kept so when PlayGuard is left");
        session_pause::adopt();
    }
    auto& cfg = config::get();
    SyncRecords rec = sync_files::records_from(cfg);
    const std::string today = ui::today_date();
    SyncExecCtx ctx{};
    ctx.remote_timer_writes = remote_timer_writes;
    ctx.weekday = ui::today_weekday();
    ctx.today = today.c_str();
    ctx.rec = &rec;
    ctx.profile_days = profile_days;
    ctx.save_records = save_records;
    week_budget_flow::OrderDays given;
    ctx.ctx = &given;
    ctx.take_days = take_days;
    ctx.days_done = days_done;
    ctx.parent_today = parent_today;

    // A recorded bedtime goes back before the order, and an order that writes
    // one replaces it; the screen is closed after, without blocking.
    SyncBedtime bedtime{};
    time_up_screen::bind(ctx, bedtime);
    const bool restricted = time_up_screen::restricted_now();

    PtState before{};
    if (kind == SyncIntent_Bedtime || kind == SyncIntent_BedtimeEnd || kind == SyncIntent_BedtimeEnabled)
        pctl_play_timer_query(&before);

    SyncOutcome out;
    sync_exec(&o.intent, &ctx, &out);
    if (pause == session_pause_logic::Remote::End && out.applied) session_pause::stop();
    if (sync_files::records_into(rec, cfg)) ui::save_config();
    record(o, out, &before);
    log_result(o, out);
    time_up_screen::close(restricted, out);
    return out;
}

// An order for the group of linked consoles, handed over by the agent under
// "ask": PlayGuard only asks, behind the parental PIN, and answers. It writes
// nothing and calls nothing on the console: the agent writes group.json, and
// every linked console takes it from there.
void confirm_group(const Order& o, std::function<void(const SyncOutcome&)> done)
{
    const auto answer = [o, done](bool accepted) {
        SyncOutcome out;
        sync_outcome_init(&out);
        out.applied = accepted;
        if (!accepted) out.reason = SyncReason_NotConfirmed;
        aurore::Logger::info("sync: {}={} for the group -> {}", o.entity, logged_payload(o.entity, o.payload), accepted ? "accepted" : "declined");
        done(out);
    };
    ui::confirm(aurore::getStr("playguard/sync/group_ask_body", describe(o.intent)), "playguard/sync/ask_confirm"_i18n,
                [answer]() {
                    if (pin_lock::confirm()) return answer(true);
                    aurore::Logger::warning("sync: order for the group not accepted, the PIN was not entered");
                    ui::refuse(pin_lock::refusal_text());
                    answer(false);
                },
                [answer]() { answer(false); });
}

// Lock now and a report change nothing a child would want: never asked.
bool asks(SyncIntentKind k)
{
    return k != SyncIntent_LockNow;
}
}   // namespace

std::string logged_payload(const std::string& entity, const std::string& payload)
{
    if (!sync_engine_order_approved(entity.c_str())) return payload;
    const size_t colon = payload.rfind(':');
    return colon == std::string::npos ? std::string("?") : payload.substr(colon + 1) + " min";
}

std::string describe(const SyncIntent& in)
{
    switch (in.kind) {
        case SyncIntent_LimitDay:
            return aurore::getStr("playguard/sync/orders/limit_day", ui::day_name_in_text(in.day), ui::fmt_minutes(in.minutes));
        case SyncIntent_LimitUniform:
            return aurore::getStr("playguard/sync/orders/limit_uniform", ui::fmt_minutes(in.minutes));
        case SyncIntent_LimitsWeek: {
            if (in.mask == 0x7F) return aurore::getStr("playguard/sync/orders/limits_week", ui::days_summary(in.days));
            std::string list;
            for (int d = 0; d < 7; d++)
                if (in.mask & (1u << d))
                    list += (list.empty() ? "" : ", ") +
                            aurore::getStr("playguard/common/line", ui::day_name(d), ui::fmt_minutes(in.days[d]));
            return aurore::getStr("playguard/sync/orders/limits_days", list);
        }
        case SyncIntent_LimitToday:
            return aurore::getStr("playguard/sync/orders/limit_today", ui::fmt_minutes(in.minutes));
        case SyncIntent_RemoveLimit: return "playguard/sync/orders/remove_limit"_i18n;
        case SyncIntent_ConsoleLock:
            return on_off("playguard/sync/orders/console_lock_on", "playguard/sync/orders/console_lock_off", in.on);
        case SyncIntent_BonusTime: return aurore::getStr("playguard/sync/orders/bonus", ui::fmt_played(in.minutes));
        case SyncIntent_GroupBonusTime:
            return aurore::getStr("playguard/sync/orders/group_bonus", ui::fmt_played(in.minutes));
        case SyncIntent_GroupOfflineCap:
            return aurore::getStr("playguard/sync/orders/group_offline_cap", ui::fmt_minutes(in.minutes));
        case SyncIntent_StopToday: return "playguard/sync/orders/stop_today"_i18n;
        case SyncIntent_Unlock: return "playguard/sync/orders/unlock"_i18n;
        case SyncIntent_LockNow: return "playguard/sync/orders/lock_now"_i18n;
        case SyncIntent_Alarm: return on_off("playguard/sync/orders/alarm_on", "playguard/sync/orders/alarm_off", in.on);
        case SyncIntent_BedtimeEnabled:
            return on_off("playguard/sync/orders/bedtime_on", "playguard/sync/orders/bedtime_off", in.on);
        case SyncIntent_Bedtime: return aurore::getStr("playguard/sync/orders/bedtime", date::hh_mm(in.hour, in.minute));
        case SyncIntent_BedtimeEnd: return aurore::getStr("playguard/sync/orders/bedtime_end", date::hh_mm(in.hour, in.minute));
        case SyncIntent_BreakInterval:
            return in.minutes == 0 ? "playguard/sync/orders/break_off"_i18n
                                   : aurore::getStr("playguard/sync/orders/break_interval", ui::fmt_minutes(in.minutes));
        case SyncIntent_BreakPause: return aurore::getStr("playguard/sync/orders/break_pause", ui::fmt_minutes(in.minutes));
        case SyncIntent_WeekBudget:
            return in.minutes == 0 ? "playguard/sync/orders/week_budget_off"_i18n
                                   : aurore::getStr("playguard/sync/orders/week_budget", ui::fmt_minutes(in.minutes));
        case SyncIntent_Profile: return aurore::getStr("playguard/sync/orders/profile", std::string(in.profile));
        case SyncIntent_Level: return aurore::getStr("playguard/sync/orders/level", ui::level_name(in.level));
        case SyncIntent_Vr: return on_off("playguard/sync/orders/vr_on", "playguard/sync/orders/vr_off", in.on);
        case SyncIntent_Sns: return on_off("playguard/sync/orders/sns_on", "playguard/sync/orders/sns_off", in.on);
        case SyncIntent_Comm: return on_off("playguard/sync/orders/comm_on", "playguard/sync/orders/comm_off", in.on);
        case SyncIntent_ExportReport: return "playguard/sync/orders/export_report"_i18n;
        default: return "?";
    }
}

void run(const Order& o, SyncPolicy policy, bool remote_timer_writes, std::function<void(const SyncOutcome&)> done)
{
    aurore::Logger::debug("sync: order {}={} received, policy {}", o.entity, logged_payload(o.entity, o.payload),
                          policy == SyncPolicy_Auto ? "automatic" : "ask first");
    if (o.from_agent && sync_intent_is_group(o.intent.kind)) {
        klog::debug("group", "order for the group from the agent, confirmed here and carried out by it");
        if (policy != SyncPolicy_Auto) return confirm_group(o, std::move(done));
        // The agent carries these out itself under "auto": nothing to ask.
        SyncOutcome out;
        sync_outcome_init(&out);
        out.applied = true;
        done(out);
        return;
    }
    if (policy == SyncPolicy_Auto || !asks(o.intent.kind)) {
        // The broker authenticated the sender: Protection's "ask for the PIN
        // before a change" is for someone at the console.
        SyncOutcome out;
        {
            pin_lock::RemoteBypass bypass;   // off again whatever execute() does
            out = execute(o, remote_timer_writes);
        }
        done(out);
        return;
    }
    std::string body = aurore::getStr("playguard/sync/ask_body", describe(o.intent));
    // Still "extra time" when it reaches here, linked: the agent gave it to this
    // console alone (else it would be an order for the group, above).
    if (o.intent.kind == SyncIntent_BonusTime && group_store::shared()) {
        klog::debug("group", "extra time order asked on the console: it stays this console's");
        body += "\n\n" + "playguard/linked/this_console_only"_i18n;
    }
    ui::confirm(body, "playguard/sync/ask_confirm"_i18n,
                [o, remote_timer_writes, done]() { done(execute(o, remote_timer_writes)); },
                [done]() {
                    SyncOutcome out;
                    sync_outcome_init(&out);
                    out.reason = SyncReason_NotConfirmed;
                    done(out);
                });
}

void tell(const Order& o, const SyncOutcome& out)
{
    const std::string what = describe(o.intent);
    aurore::Logger::verbose("sync: telling the parent about {} ({})", o.entity, out.applied ? "applied" : "not applied");
    if (out.relock_failed) {
        aurore::Logger::error("sync: {} applied but the console could not be locked again", o.entity);
        ui::error(aurore::getStr("playguard/sync/done", what) + "\n\n" + "playguard/toast/relock_err"_i18n);
        return;
    }
    if (out.applied) {
        // For the group, PlayGuard only accepted it: the agent carries it out.
        ui::notify(aurore::getStr(o.from_agent && sync_intent_is_group(o.intent.kind) ? "playguard/sync/group_done"
                                                                                      : "playguard/sync/done", what));
        return;
    }
    if (out.reason == SyncReason_NotConfirmed && !out.rc) return;   // declined here: nothing to say
    std::string why = out.reason == SyncReason_NotConfirmed
                          ? pin_lock::refusal_text()   // the PIN screen's answer
                          : aurore::getStr(std::string("playguard/sync/reasons/") + sync_reason_name(out.reason));
    if (out.reason == SyncReason_PctlError && out.rc) why += " — " + ui::rc_text(out.rc);
    ui::notify(aurore::getStr("playguard/sync/refused", what, why));
}

void import(const sync_files::AgentEvent& ev, const std::string& when)
{
    if (!ev.applied) {
        aurore::Logger::verbose("sync: agent event {} not applied, skipped", ev.entity);
        return;
    }
    aurore::Logger::debug("sync: agent event {}={} imported (change {}, source '{}')", ev.entity, logged_payload(ev.entity, ev.payload), ev.change,
                          ev.source);
    Order o;
    o.entity = ev.entity;
    o.payload = ev.payload;
    // The intent only says which kind of order it was (a profile's name, the
    // console lock); the usual limit put back after midnight is none.
    if (sync_apply_parse(o.entity.c_str(), o.payload.c_str(), o.payload.size(), &o.intent) != SyncReason_None)
        o.intent = SyncIntent{};
    SyncOutcome out;
    sync_outcome_init(&out);
    out.applied = true;
    out.changed = true;
    out.change = (SyncChange)ev.change;
    out.n = (int)ev.before.size();
    for (size_t i = 0; i < ev.before.size() && i < 7; i++) out.before[i] = ev.before[i];
    for (size_t i = 0; i < ev.after.size() && i < 7; i++) out.after[i] = ev.after[i];
    out.source = ev.source.c_str();
    out.console_lock_after = ev.console_lock_after;
    // A play-time setting the agent took from a linked console (entities
    // "group_limits", "group_bedtime", "group_bedtime_end", "group_alarm"):
    // the payload is that console's id, said by its name.
    if (ev.source == "group") {
        const std::string from = linked_flow::name_of_id(ev.payload);
        aurore::Logger::verbose("sync: a setting taken from a linked console (change {})", (int)out.change);
        if (out.change == SyncChange_Limits)
            history_flow::record_values("limits", values(out.before, 7), values(out.after, 7), "group", from, when);
        else if (out.change == SyncChange_Alarm) {
            if (out.before[0] >= 0) history_flow::record_values("alarm", { out.before[0] }, { out.after[0] }, "group", from, when);
        } else
            history_flow::record_event("bedtime", "group", from, when);
        return;
    }
    record(o, out, nullptr, when);
}

}   // namespace sync_orders

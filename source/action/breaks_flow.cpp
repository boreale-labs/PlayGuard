// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/breaks_flow.hpp"

#include <utility>
#include <aurore.hpp>

#include <algorithm>

#include "action/week_budget_flow.hpp"
#include "app.hpp"
#include "util/rules_store.hpp"
#include "util/group_store.hpp"
#include "util/paths.hpp"
#include "util/rules_file.hpp"
#include "util/klog.hpp"

// Outside the namespace, whose own Result hides the console's in the macro.
static constexpr Result NOT_CONFIRMED = NXM_RC_NOT_CONFIRMED;

namespace breaks_flow
{

namespace
{
break_logic::Settings settings_of(const rules_file::Rules& r)
{
    break_logic::Settings s;
    if (!r.valid || !r.active || r.breaks_interval_min == 0) return s;   // rules off: the agent gives no pause
    s.enabled = true;
    s.interval_min = r.breaks_interval_min;
    s.pause_min = r.breaks_pause_min;
    return s;
}

std::string read_rules()
{
    std::string text;
    // A file that is there and empty is a broken one: said once a run.
    static bool told = false;
    if (paths::read_file(rules_path(), text) && text.empty() && !std::exchange(told, true))
        klog::warn("rules", "rules.json is empty (0 bytes), read as no file");
    return text;
}
}   // namespace

std::string rules_path()
{
    return paths::nand_dir() + "/rules.json";
}

break_logic::Settings load(bool* file_ok)
{
    const rules_file::Rules r = rules_file::parse(read_rules());
    if (file_ok) *file_ok = r.valid;
    return settings_of(r);
}

Result set(const break_logic::Settings& s, const PtState& pt)
{
    uint16_t week[7] = {};
    const bool week_ok = pt.fw_supported && pt.valid;
    if (week_ok)
        std::ranges::copy(week_budget_flow::parent_week(pt), week);
    // Read again here: the file may have changed since the screen read it.
    const break_logic::Write w = break_logic::rules_with(read_rules(), s, week, week_ok, group_store::holds_rules());
    if (w.status == break_logic::Write::Status::Newer) {
        klog::warn("breaks", "rules.json written by a newer version: left as it is");
        return Result::Newer;
    }
    if (w.status == break_logic::Write::Status::NoWeek) {
        klog::debug("breaks", "no week of limits to follow: rules not written");
        return Result::NoWeek;
    }
    if (w.text.empty()) {
        klog::verbose("breaks", "rules already say so, nothing to write");
        return Result::Written;
    }
    // The agent carries out what the file says: a change of the console's rules.
    if (const ::Result gate = core_change_allowed(); R_FAILED(gate)) {
        klog::info("breaks", "change refused (0x{:08X}): rules.json left as it is", (unsigned)gate);
        return Result::Refused;
    }
    std::string why;
    if (!paths::ensure_dir(paths::nand_dir()) || !paths::atomic_write(rules_path(), w.text, &why)) {
        aurore::Logger::warning("breaks: rules.json not written: {}", why);
        return Result::NotWritten;
    }
    klog::info("breaks", "rules.json written ({} bytes)", w.text.size());
    rules_store::saved();
    return Result::Written;
}

break_logic::Block blocked_now(const PtState& pt)
{
    if (!pt.valid) return break_logic::Block::None;   // not read: nothing to say
    return break_logic::blocked(pt.alarm_only, !(pt.alarm_disabled_valid && pt.alarm_disabled));
}

SyncOutcome take_order(const SyncIntent& in, bool remote_timer_writes)
{
    SyncOutcome out;
    sync_outcome_init(&out);
    if (!remote_timer_writes) {
        out.reason = SyncReason_TimerWritesDisabled;
        return out;
    }
    if (app::read_only()) {
        out.reason = SyncReason_ReadOnly;
        return out;
    }
    const rules_file::Rules file = rules_file::parse(read_rules());
    if (file.newer) {
        out.reason = SyncReason_NoRules;
        return out;
    }
    break_logic::Settings s = settings_of(file);
    const break_logic::Settings before = s;
    const bool interval = in.kind == SyncIntent_BreakInterval;
    // Without a file the pauses are off: turning them off is done, a pause's
    // length needs them on, and turning them on starts the file from the week.
    const auto res = interval ? break_logic::apply_interval(s, in.minutes) : break_logic::apply_pause(s, in.minutes);
    if (res == break_logic::OrderResult::BreaksOff) {
        out.reason = SyncReason_BreaksOff;
        return out;
    }
    if (res == break_logic::OrderResult::OutOfRange) {
        out.reason = SyncReason_OutOfRange;
        return out;
    }
    const bool same = s.enabled == before.enabled && (!s.enabled || (s.interval_min == before.interval_min && s.pause_min == before.pause_min));
    out.source = "remote_breaks";
    if (!same) {
        PtState pt;
        pctl_play_timer_query(&pt);
        const Result r = set(s, pt);
        if (r != Result::Written) {
            if (r == Result::Refused) out.rc = NOT_CONFIRMED;
            out.reason = r == Result::Refused ? SyncReason_NotConfirmed : r == Result::NotWritten ? SyncReason_Busy : SyncReason_NoRules;
            return out;
        }
        out.changed = true;
    }
    out.applied = true;
    out.reason = SyncReason_None;
    return out;
}

}   // namespace breaks_flow

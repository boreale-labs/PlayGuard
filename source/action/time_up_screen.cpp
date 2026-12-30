// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/time_up_screen.hpp"

#include <aurore.hpp>
#include <chrono>
#include <string>
#include <thread>

#include "action/pin_lock.hpp"
#include "core/local_time.h"
#include "core/platform.h"
#include "ui/play_ui.hpp"
#include "util/paths.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/sync_files.hpp"

namespace time_up_screen
{

namespace
{
bool s_restricted = false;   // the console was blocked before the unlock
bool s_written = false;      // and its limits were written since
bool s_owed = false;         // the screen to close once the console is locked
bool s_waiting = false;      // the bedtime is off, its 5 s running
size_t s_delay = 0;
std::function<void()> s_refresh;

std::string record_file()
{
    return sync_files::system_dir() + "/bedtime_off.txt";
}

void load(SyncBedtime& b)
{
    std::string text;
    paths::read_file(record_file(), text);
    sync_bedtime_parse(&b, text.empty() ? nullptr : text.data(), text.size());
}

// Written at once, not queued: it must be on the card before the bedtime goes off.
bool save(void*, const SyncBedtime* b)
{
    char out[256];
    const size_t n = sync_bedtime_write(b, out, sizeof(out));
    std::string error;
    if (n && paths::ensure_dir(sync_files::system_dir()) && paths::atomic_write(record_file(), std::string(out, n), &error))
        return true;
    klog::warn("bedtime", "bedtime_off.txt not written: {}", error);
    return false;
}

// The unlock a bedtime write may need: recorded as PlayGuard's own, so a stop
// in the middle locks again.
bool save_records(void*, const SyncRecords* r)
{
    if (!sync_files::records_into(*r, config::get())) return true;
    return ui::save_config_now();
}

// sync_exec's context for the bedtime's two writes.
struct Run
{
    SyncRecords rec = sync_files::records_from(config::get());
    std::string today = ui::today_date();
    SyncBedtime bedtime{};
    SyncExecCtx ctx{};

    Run()
    {
        ctx.weekday = ui::today_weekday();
        ctx.today = today.c_str();
        ctx.rec = &rec;
        ctx.save_records = save_records;
        bind(ctx, bedtime);
    }

    void done(const SyncOutcome& out)
    {
        if (sync_files::records_into(rec, config::get())) ui::save_config();
        if (out.relock_failed) ui::error(aurore::getStr("playguard/toast/relock_err"), NXM_RC_RELOCK_FAILED);
    }
};

void set_again()
{
    pin_lock::Tightening no_pin;
    Run run;
    if (!run.bedtime.off) return;
    SyncOutcome out;
    sync_exec_restore_bedtime(&run.ctx, &out);
    run.done(out);
}

void finish()
{
    s_waiting = false;
    s_delay = 0;
    set_again();
    auto refresh = std::move(s_refresh);
    s_refresh = {};
    if (refresh) refresh();
}

void turn_off(std::function<void()> refresh)
{
    if (s_waiting) return;
    // The parent's write has just passed the PIN, and the bedtime comes back.
    pin_lock::Tightening no_pin;
    Run run;
    SyncOutcome out;
    sync_outcome_init(&out);
    const bool off = sync_exec_bedtime_off(&run.ctx, &out);
    run.done(out);
    if (!off) return;
    klog::info("bedtime", "off for {} ms to close the time's up screen", SYNC_SCREEN_WAIT_MS);
    s_waiting = true;
    s_refresh = std::move(refresh);
    s_delay = aurore::delay(SYNC_SCREEN_WAIT_MS, finish);
}
}   // namespace

bool restricted_now()
{
    PtState pt;
    pctl_play_timer_query(&pt);
    return pt.restricted_valid && pt.restricted;
}

void before_write()
{
    s_restricted = restricted_now();
    s_written = false;
}

void limits_written()
{
    s_written = true;
}

void after_write(std::function<void()> refresh)
{
    if (s_restricted && s_written) s_owed = true;
    s_restricted = s_written = false;
    settle(std::move(refresh));
}

void settle(std::function<void()> refresh)
{
    if (!s_owed) return;
    PtState pt;
    pctl_play_timer_query(&pt);
    if (!pt.temporary_unlocked_valid || pt.temporary_unlocked) return;   // after the lock
    s_owed = false;
    turn_off(std::move(refresh));
}

void close(bool restricted, const SyncOutcome& out)
{
    const bool limits = out.change == SyncChange_Limits || out.change == SyncChange_ConsoleLock;
    if (!restricted || !limits || !out.applied || !out.changed) return;
    s_owed = true;
    settle();
}

void at_exit()
{
    if (s_delay) aurore::cancelDelay(s_delay);   // the main loop is over
    s_delay = 0;
    s_refresh = {};
    if (!s_waiting && s_owed) {
        s_owed = false;
        turn_off({});
        if (s_delay) aurore::cancelDelay(s_delay);
        s_delay = 0;
    }
    if (s_waiting) std::this_thread::sleep_for(std::chrono::milliseconds(SYNC_SCREEN_WAIT_MS));
    s_waiting = false;
    set_again();
}

void forget()
{
    SyncBedtime b{};
    load(b);
    if (!b.off) return;
    b.off = false;
    save(nullptr, &b);
}

void bind(SyncExecCtx& ctx, SyncBedtime& bedtime)
{
    load(bedtime);
    ctx.bedtime = &bedtime;
    ctx.save_bedtime = save;
    u64 now = 0;
    LocalTime local{};
    ctx.local_min_ok = time_local_now(&now, &local);
    ctx.local_min = ctx.local_min_ok ? local.hour * 60 + local.minute : 0;
}

void restore()
{
    if (!s_waiting) set_again();
}

}   // namespace time_up_screen

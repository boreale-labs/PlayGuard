// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/day_plays_flow.hpp"

#include <algorithm>
#include <utility>

#include <aurore.hpp>

#include "action/play_data.hpp"
#include "core/local_time.h"
#include "core/play_journal.h"
#include "ui/play_ui.hpp"
#include "util/day_plays.hpp"
#include "util/klog.hpp"
#include "util/pctl_ops_c.hpp"

namespace day_plays_flow
{

namespace
{
constexpr int DAY = 24 * 60;

struct State
{
    std::vector<Moment>   moments;
    uint64_t              midnight = 0;   // of the day they are of
    uint64_t              read_at  = 0;   // PlayStats::now of the reading they follow
    bool                  reading  = false;
    std::function<void()> done;
};

State& state()
{
    static State s;
    return s;
}

int minute_of(uint64_t at)
{
    const TimeRule* rule = time_console_rule();
    LocalTime t;
    return rule && rule->to_local(rule->ctx, at, &t) ? t.hour * 60 + t.minute : -1;
}

// Off the UI thread.
Result read_log(uint64_t midnight, uint64_t now, std::vector<Moment>& out)
{
    int32_t index = 0, end = 0;
    bool cut  = false;
    // From the day before: a game can be played across midnight
    Result rc = play_journal_range(midnight - DAY * 60, &index, &end, &cut);
    if (R_FAILED(rc)) return rc;
    const int32_t entries = end - index;
    day_plays::Reader reader(midnight, now);
    PlayLogEvent events[PLAY_JOURNAL_CHUNK];
    while (index < end) {
        if (ui::quitting()) return 0;   // what was read is not shown
        size_t n = 0;
        rc = play_journal_read(&index, end, events, &n);
        if (R_FAILED(rc)) return rc;
        reader.feed(events, n);
    }
    for (const day_plays::Play& play : reader.finish()) {
        const int from = minute_of(play.from), to = minute_of(play.to);
        if (from < 0 || to < from) continue;   // no usable time zone, or the clocks went back during it
        out.push_back({ play.app_id, from, to });
    }
    klog::debug("day_plays", "{} play(s) today, from {} log entries{}", out.size(), entries, cut ? " (the console dropped older ones)" : "");
    return 0;
}
}   // namespace

const std::vector<Moment>& today()
{
    return state().moments;
}

void read(std::function<void()> done)
{
    State& s = state();
    s.done = std::move(done);
    const auto stats = play_data::latest("");
    if (s.reading || !stats) return;
    uint64_t now = 0;
    LocalTime local;
    if (!time_local_now(&now, &local)) {
        klog::debug("day_plays", "the time of day is unknown: nothing read");
        return;
    }
    const uint64_t midnight = local_midnight(time_console_rule(), now, 0);
    if (s.midnight == midnight && s.read_at == stats->now) return;
    if (s.midnight != midnight) s.moments.clear();
    s.midnight = midnight;
    s.read_at  = stats->now;
    s.reading  = true;
    ui::in_background("day plays", [midnight, now]() {
        std::vector<Moment> moments;
        const Result rc = read_log(midnight, now, moments);
        if (R_FAILED(rc)) klog::warn("day_plays", "play log not read (0x{:08X}), today's plays are the ones read before", (unsigned)rc);
        if (ui::quitting()) return;
        aurore::sync([rc, moments = std::move(moments)]() mutable {
            State& read = state();
            read.reading = false;
            if (R_FAILED(rc)) read.read_at = 0;   // tried again at the next look
            if (R_FAILED(rc) || read.moments == moments) return;
            read.moments = std::move(moments);
            if (read.done) read.done();
        });
    });
}

}   // namespace day_plays_flow

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/day_plays.hpp"

#include <algorithm>
#include <utility>

namespace day_plays
{

void Reader::end(uint64_t at)
{
    const uint64_t game = std::exchange(this->focused, 0);
    // The clock set back meanwhile, or a log that lost the end: no telling when
    if (!game || at < this->begun || at - this->begun > PLAYLOG_MAX_SESSION_S) return;
    const uint64_t from = std::max(this->begun, this->since), to = std::min(at, this->now);
    if (to <= from) return;
    if (!this->plays.empty()) {
        Play& last = this->plays.back();
        if (last.app_id == game && from >= last.to && from - last.to <= PLAYLOG_SESSION_GAP_S) {
            last.to = to;
            return;
        }
    }
    this->plays.push_back({ game, from, to });
}

void Reader::feed(const PlayLogEvent* events, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        const PlayLogEvent& e = events[i];
        switch (e.kind) {
            case PlayLogEv_Focus:
                if (this->focused == e.app_id) break;   // repeated: the first is kept
                this->end(e.ts_user);
                this->focused = e.app_id;
                this->begun   = e.ts_user;
                break;
            case PlayLogEv_Unfocus:
            case PlayLogEv_Exit:
                if (this->focused == e.app_id) this->end(e.ts_user);
                break;
            case PlayLogEv_Away:
            case PlayLogEv_Launch: this->end(e.ts_user); break;
            default: break;   // the accounts: everyone's play here
        }
    }
}

std::vector<Play> Reader::finish()
{
    this->end(this->now);
    std::vector<Play> out = std::exchange(this->plays, {});
    std::erase_if(out, [this](const Play& play) { return play.to - play.from < this->least_s; });
    std::ranges::stable_sort(out, {}, &Play::from);   // the clock set back between two of them
    return out;
}

}   // namespace day_plays

// child_words — what the child screen (activity/cadran_child_activity) says
// of the time left, in the child's words, whatever draws it: the ring, or the
// shore of the "horizon" appearance (view/child_shore). UI thread only.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <string>

#include "action/pt_logic.hpp"
#include "util/pctl_ops_c.hpp"

namespace child_words
{

constexpr int LAST_MINUTES = 5;    // the end calls for attention
constexpr int BED_SOON     = 30;   // the bedtime does, from then on

struct Says
{
    pt_logic::RingState ring;
    pt_logic::NextStop  next;            // what stops play first
    std::string         left    = "—";   // "40 min"
    std::string         caption;         // "of 2 h"
    bool                ending  = false;   // the time up is what comes first
    bool                to_bed  = false;   // counted down to the bedtime, which comes before
    bool                last    = false;   // the last minutes of either
    std::string         bed;               // the bedtime, "21:00"; "" with none
    bool                bed_soon = false;
};
// `pt`, just read.
Says read(const PtState& pt);

}   // namespace child_words

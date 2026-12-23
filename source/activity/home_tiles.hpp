// home_tiles — PlayGuard's main screen over a landscape, for the "mosaique"
// appearance: Today on its stage, what each tile of boreale-kit's
// view/mosaic_home says and the tab it opens (activity/tab_screen_activity). The tabs hidden in Preferences
// have no tile there either.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <memory>

#include "action/overview.hpp"
#include "view/mosaic_home.hpp"

namespace home_tiles
{

// The tiles, which say what `now` holds: read it again (overview::read), then
// MosaicHome::refresh().
mosaic_home::MosaicHome* make(std::shared_ptr<const overview::Reading> now);

// The parental controls' state, as the header's pill says it over the sidebar.
mosaic_home::Status status(const overview::Reading& now);

}   // namespace home_tiles

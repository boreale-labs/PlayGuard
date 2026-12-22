// game_icons — the games' icons for the Games screen and a game's own screen:
// read and decoded small off the main thread from the control data, their
// bytes kept as an LRU (boreale-kit's util/icon_cache.hpp), made textures once for the
// run (NVG images, up to a fixed number; past it, a cell gets its own and
// frees it). None in applet mode (opened from the album: a few MB is too
// much). A title a parent chose a picture for (action/game_cover) is drawn
// with it, else with its cover from Atlas when those are on (action/
// atlas_cover_flow); the screens that show what the HOME menu has ask for own(id).
// UI thread only, but for own_bytes().
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

#include "util/pctl_ops_c.hpp"

namespace game_icons
{

// Icons are decoded at this size at most: a cover of the Games screen's grid
// is drawn at 144 px. The control data's are 256 x 256.
constexpr int ICON_PX = 144;

// Games around the selected one whose icons are read and shown: a few rows
// behind, more ahead (a row is 6 covers). The textures kept for the run are
// sized on this window.
constexpr size_t ICONS_BEHIND = 12;
constexpr size_t ICONS_AHEAD = 30;

// The ID to give the functions below for the title's own icon, whatever
// picture was chosen for it or cover it has: `app_id` itself without either.
u64 own(u64 app_id);

// The icon the console has for it, read here and now (from any thread; a
// service call); empty when it has none.
std::vector<unsigned char> own_bytes(u64 app_id);

// False in applet mode: no icon is read at all.
bool wanted();

// The icon's bytes as the control data holds them (a game's screen shows them
// larger), or nullptr when not read (or there is none).
std::shared_ptr<const std::vector<unsigned char>> bytes(u64 app_id);

// A texture of the icon: one kept for the run (`owned` false: never free it),
// else a new one the caller owns (`owned` true); 0 when the icon is not read
// yet, or cannot be decoded.
int texture(u64 app_id, bool& owned);

// A game's icon until its own arrives, and for a game without one: the
// controller of img/emoji, greyed and faint, one texture for the run (never
// free it); 0 when it cannot be read.
int placeholder();

// The game has no icon to read, or it is read already.
bool known(u64 app_id);

// Its icon read again next time: a forwarder made again (another icon, the
// protected one's badge, a picture chosen) has a new one under the same ID. Its old texture is
// not freed (a cell of another screen may still draw it): a few in a run.
void forget(u64 app_id);

// The games whose icon was read, or that have none (own() ones left out).
std::vector<u64> known_ids();

// The icons of `ids` read again (those known: another is read when a screen
// asks for it), each kept in use until its new one replaces it, in the same
// texture: every view that draws it shows the new one. `done` runs on the UI
// thread once all are.
void renew(const std::vector<u64>& ids, std::function<void()> done);

// Reads the icons of `ids` not read yet, off the main thread (one read at a
// time: asked meanwhile, the next read takes them). `done` runs on the UI
// thread once icons arrive; only the last caller's is kept (it checks that
// its screen is still there).
void load(const std::vector<u64>& ids, std::function<void()> done);

}   // namespace game_icons

// icon_name — a forwarder's name written on its HOME menu icon, under the
// picture, as PlayGuard's own icon carries its name: Sora Bold, snow white,
// 34 px, smaller when the name is long, cut with "…" when it still does not
// fit. And the icon as the HOME menu gets it: the picture, the name when
// asked, the badge of a protected one over both, written once as a JPEG.
// Text through stb_truetype (extern/stb/pg_stb.h). Plain C++ (no UI) for the
// host tests (tests/forwarders).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>

namespace icon_name
{

// The sizes tried, the largest first (the em, in pixels of the 256 px icon).
constexpr float SIZES[] = { 34, 28, 24, 20 };
// Where the name sits: its baseline, and the room it has, the icon's whole
// width less its margins, or what the badge leaves to its left.
constexpr int BASELINE = 228;
constexpr int LEFT = 14, RIGHT = 242, RIGHT_OF_BADGED = 176;

// How a name is written in `room` pixels: the first size it fits at, else
// the smallest with its end cut ("Retro…": whole characters, no space before
// the "…"). `width(text, size)`: how wide the font draws it. An empty text
// when there is nothing to write.
struct Fit
{
    float       size = 0;
    std::string text;
};
Fit fit(const std::string& name, float room, const std::function<float(const std::string&, float)>& width);

// The fonts (.ttf, kept by the caller): the first that draws every character
// of the name is used, else the first (what it lacks is left out). Sora
// first, then the console's own for the other scripts.
using Fonts = std::vector<std::span<const uint8_t>>;

// `name` drawn on `rgba` (256 x 256): centred in its room (`badged`: what a
// badge leaves), over a shade rising from the bottom edge when `shade` (a
// picture that may be light there; not PlayGuard's own drawings, dark
// already). False when nothing was drawn (no font, an empty name).
bool draw(std::vector<uint8_t>& rgba, const std::string& name, const Fonts& fonts, bool badged, bool shade);

// `icon` (an image) as the HOME menu gets it: its middle square, `name` on
// it when not empty, `badge` (a PNG, transparent but for itself) over it
// when not empty, as a 256 x 256 JPEG. `icon` as it is when there is
// nothing to add, or when it cannot be decoded.
std::vector<uint8_t> dressed(const std::vector<uint8_t>& icon, const std::string& name, const Fonts& fonts, bool shade,
                             const std::vector<uint8_t>& badge);

}   // namespace icon_name

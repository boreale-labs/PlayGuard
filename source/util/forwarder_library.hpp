// forwarder_library — PlayGuard's own icons for NRO forwarders, one per kind
// of homebrew (emulators, save managers, file managers…), in its look
// (branding/forwarder-icons/, drawn as resources/img/forwarder/<id>.png by
// tools/forwarder_icons.py), and the badge drawn over the icon of one
// protected with the PIN. A forwarder's icon names one as "lib:<id>"
// (forwarders::Made::icon) where a screenshot of the album is a path. Plain
// C++ (no UI) for the host tests (tests/forwarders).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <span>
#include <string>
#include <string_view>

namespace forwarder_library
{

// The badge of a protected forwarder: transparent but for itself, drawn
// over the icon (icon_name::dressed). Two styles (Console › Forwarders ›
// Badge, config's forwarder_badge): a hill rising in the corner with the
// shield on it ("hill", the default), or a fine frame around the icon with
// the shield in its corner ("frame", the one before 1.5).
constexpr const char* BADGE = "img/forwarder/badge.png";
constexpr const char* BADGE_FRAME = "img/forwarder/badge-frame.png";
constexpr const char* BADGE_HILL_STYLE = "hill";
constexpr const char* BADGE_FRAME_STYLE = "frame";
// The badge's image for `style` (anything but "frame": the hill).
const char* badge_asset(const std::string& style);

// Every icon's id, in the order the icon sheet shows them.
std::span<const std::string_view> ids();

// Whether `icon` (forwarders::Made::icon) names one of the library ("lib:…").
bool is_ref(const std::string& icon);
// The id `icon` names when it is one of the library's ("lib:files" ->
// "files"), else "" (a screenshot, none, an id no longer there).
std::string id_of(const std::string& icon);
// How a forwarder's icon names `id` ("files" -> "lib:files").
std::string ref_of(const std::string& id);
// Its image among the app's resources ("img/forwarder/files.png").
std::string asset_of(const std::string& id);

// The icon for a homebrew named `name` (its forwarder's, its NACP's) at
// `nro` (its path, its file's name read too): the first kind whose words
// either holds ("JKSV" -> "saves", "/switch/retroarch_switch.nro" ->
// "emulation"), ASCII case aside; "" for none.
std::string suggest(const std::string& name, const std::string& nro);

}   // namespace forwarder_library

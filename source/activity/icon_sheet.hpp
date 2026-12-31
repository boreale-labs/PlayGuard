// icon_sheet — a picture chosen for a title, on two screens: a game's own in
// PlayGuard (action/game_cover, Activity › a game › Change the picture),
// among the SD card's pictures and the album; and a forwarder's HOME menu
// icon, as follows. That icon is chosen among the album's
// screenshots (Console › Forwarders › Change the icon): a grid of them as
// the icons they would make (its .nro's own first, then PlayGuard's library and the games' covers from Atlas once
// asked for: action/atlas_cover_flow), the one in use checked;
// beside it, what the HOME menu shows now and what it will show, the game
// the screenshot was taken in and when. The last part holds the pictures
// dropped in the SD card's icons folder (sd:/config/boreale/playguard/icons: JPEG or
// PNG, a square cropped from their middle), or says where to drop them.
// L / R move the icon's square along the picture, Y takes the .nro's own
// back, A the one in focus. The
// screenshots are read and decoded off the UI thread (their Exif thumbnail,
// then the one in focus in full), so it opens at once.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "action/forwarder_flow.hpp"
#include "action/forwarders_logic.hpp"

namespace icon_sheet
{

// What the picture is for.
struct Subject
{
    std::string name;       // under the sheet's title
    std::string title;      // the sheet's own
    std::string own_note;   // what its original icon is, beside the grid
    // The picture in use, when one was chosen, and where its square sits.
    bool        chosen = false;
    std::string picture;    // "sdmc:/…" or "lib:<id>"
    int         x = 50;
    bool        library = false;          // PlayGuard's own icons are offered too,
    std::string suggested;                // this one first ("" none)
    bool        covers = false;           // and the games' covers from Atlas
    bool        badge = false;            // drawn with the protected forwarders' badge
    bool        pictures_first = false;   // the SD card's pictures before the album
    // Read off the UI thread: its original icon, and what it shows now when
    // the sheet cannot tell it from `picture` (null: it can).
    std::function<std::vector<uint8_t>()> own, now;
};

// Opens it for `subject`; the rest as below.
void open(Subject subject, std::vector<std::string> shots, const forwarder_flow::IconFilesFound& files,
          std::function<void(const std::string& picture, int x)> done);

// Opens it for `row` over `shots` (forwarder_flow::album_shots(), may be
// empty) and `files` (forwarder_flow::icon_files(), may be empty). `done` runs once it has closed, with the screenshot chosen (""
// for the .nro's own) and where its square sits; not when closed with B, or
// with what is in use already.
void open(const forwarders_logic::Row& row, std::vector<std::string> shots,
          const forwarder_flow::IconFilesFound& files, std::function<void(const std::string& shot, int x)> done);

}   // namespace icon_sheet

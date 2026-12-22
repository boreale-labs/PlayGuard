// atlas_covers — the games' covers named by Atlas (https://github.com/
// boreale-labs/Atlas: platforms/switch/covers.json), shown in place of their
// icons when Activity › Game covers from Atlas is on. The file is read whole,
// never one game of it; each picture is IGDB's, asked once of wsrv.nl (an
// image cache and resize service) as PlayShelf does, and kept on the SD card.
// No homebrew is in the file. No UI, no console calls: host-tested
// (tests/atlas_covers); the requests are in atlas_covers_net.cpp.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace atlas_covers
{

constexpr int SCHEMA = 1;
constexpr size_t BOOK_MAX_BYTES = 1024 * 1024;     // the file is about 73 KB
constexpr size_t MAX_GAMES = 20000;
constexpr size_t PICTURE_MAX_BYTES = 256 * 1024;   // a picture is about 20 KB
constexpr int    PICTURE_PX = 256;                 // a square, as the console's icons
constexpr size_t FOLDER_MAX_BYTES = 32 * 1024 * 1024;   // all the pictures kept
constexpr long   BOOK_KEEP_S = 7 * 24 * 3600;      // Atlas makes the file once a week

struct Book
{
    std::unordered_map<uint64_t, std::string> games;   // title ID -> the cover's name at IGDB
    std::string day;                                   // "YYYY-MM-DD" it was made, "" unknown
    // A file of a newer schema: read as empty, never written over.
    bool newer = false;
};

// Damaged, or of another schema: no game.
Book parse(const std::string& text);
// The name of a game's cover, "" when Atlas has none.
std::string name_of(const Book& book, uint64_t title);

// 6 to 40 lower-case letters and digits: safe in an address and a file name.
bool plain_name(const std::string& name);
// Where wsrv.nl gives the cover `name`, a square of PICTURE_PX; "" for a name that is not plain.
std::string picture_url(const std::string& name);
// "<dir>/<name>.jpg".
std::string picture_path(const std::string& dir, const std::string& name);
// The picture at `path`; empty when it is not there, empty or too heavy.
std::vector<uint8_t> read_picture(const std::string& path);

// Whether the file kept, `age_s` seconds old (negative: none, or a clock set
// back), is asked for again.
bool stale(long age_s);

enum class Answer
{
    Ok,
    None,      // the server answered that it has no such picture
    Failed,    // no connection, or a server in trouble: worth asking again later
};
// The requests, from a worker thread. On the desktop, the files of the folder
// PLAYGUARD_SIM_ATLAS (covers.json, <name>.jpg); without it, no connection.
Answer fetch_book(std::string* body, std::string* error);
Answer fetch_picture(const std::string& name, std::string* body, std::string* error);

}   // namespace atlas_covers

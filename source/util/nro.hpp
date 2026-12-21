// nro — what a homebrew's .nro says of itself, for its forwarder (core/
// forwarder.h): its icon and control data (the asset section hbmenu reads:
// "ASET" after the program, its icon a JPEG, its NACP), and its name, author
// and version from them. And the .nro files of the SD card's /switch folder,
// the homebrew a forwarder can be made for. Plain C++ (no libnx, no UI) for
// the host tests (tests/nro).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace nro
{

constexpr size_t NACP_SIZE = 0x4000;
constexpr size_t ICON_MAX  = 0x20000;   // 128 KiB: the HOME menu's icons are far smaller
constexpr int    ICON_PX   = 256;       // the HOME menu wants a 256 x 256 JPEG

struct Info
{
    std::vector<uint8_t> icon;   // JPEG, as the .nro holds it; empty when it has none
    std::vector<uint8_t> nacp;   // NACP_SIZE bytes; empty when it has none
    std::string name, author, version;   // from the NACP's first entry with a name
    bool arch32 = false;         // a 32-bit program (see is_32bit): no forwarder can start it
    // The memory layout a Xenosphere program asks for in its MOD0 ("XEN0"
    // record, see xenosphere): 0 none, 1 Vita32, 2 Ctr32, 3 Big32 (all
    // 32-bit programs), 4 Low39 (a 64-bit program in a 39-bit address space).
    int xenosphere = 0;
};

constexpr int XEN_NONE = 0, XEN_VITA32 = 1, XEN_CTR32 = 2, XEN_BIG32 = 3, XEN_LOW39 = 4;

// The layout the .nro's MOD0 asks for (XEN_*), from its first `size` bytes
// (the MOD0 is where the second word points; its records follow its 0x1C
// header, eight at most). XEN_NONE when there is none, or the bytes do not
// reach it.
int xenosphere(const uint8_t* data, size_t size);

// Whether the .nro's first word is an A32 branch (condition "always", the
// 0xEA top byte), as a 32-bit program starts, instead of the A64 branch
// (0x14 to 0x17) of a 64-bit one. The forwarders' loader starts 64-bit
// programs only: one made for a 32-bit .nro would never open.
bool is_32bit(const uint8_t* header, size_t size);

// The .nro's assets from its bytes. False when it is not an .nro (no "NRO0",
// a size beyond the data); a .nro without an asset section is one, with
// nothing in `out`.
bool parse(const std::vector<uint8_t>& data, Info& out);

// The same from a file: only its header and its asset section are read.
bool read(const std::string& path, Info& out);

// A JPEG's size, from its frame header; false when it is not a JPEG.
bool jpeg_size(const std::vector<uint8_t>& jpeg, int& width, int& height);

// A JPEG with nothing but what any decoder reads before its image data:
// JFIF, its tables, a comment, a baseline (or extended) frame. Not one with
// EXIF data or progressive coding, which the HOME menu draws as a "?" where
// the album shows it (switch-nsp-forwarder's issue #1, GBAtemp).
bool jpeg_plain(const std::vector<uint8_t>& jpeg);

// The icon is one the HOME menu draws: a plain 256 x 256 JPEG, at most
// ICON_MAX.
bool icon_usable(const std::vector<uint8_t>& icon);

// The .nro files of `root`'s /switch folder and of its sub-folders one level
// down (/switch/x.nro, /switch/x/x.nro), as "/switch/…" paths, sorted. The
// hidden folders (.overlays …) left out.
std::vector<std::string> find(const std::string& root);

// The path hbmenu passes to a .nro ("sdmc:/switch/x.nro") for one under the
// SD card's root ("/switch/x.nro"), and back ("" when it is not one).
std::string sdmc_path(const std::string& sd_path);
std::string sd_path(const std::string& sdmc);

}   // namespace nro

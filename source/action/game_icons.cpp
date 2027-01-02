// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/game_icons.hpp"
#include "core/seedswap.h"

#include <aurore.hpp>
#include <algorithm>
#include <cstdlib>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "action/game_cover.hpp"
#include "util/icon_cache.hpp"
#include "util/icon_decode.hpp"
#include "util/paths.hpp"

namespace game_icons
{
namespace
{
using icon_decode::Pixels;
using Bytes = std::vector<unsigned char>;

// own(id): a bit no title ID has.
constexpr u64 OWN = 1ULL << 63;

// Decoded icons kept for the run, at most this many: past it, a cell decodes
// its own and frees it (about 80 KB of texture each). The Games screen's
// window of icons (ICONS_BEHIND + ICONS_AHEAD) and one more row of covers, so
// the window always fits.
constexpr size_t ROW_MARGIN = 6;
constexpr size_t TEXTURES_KEPT = ICONS_BEHIND + ICONS_AHEAD + ROW_MARGIN;

// Icons' bytes kept, for this many games at most (up to 128 KiB each): one
// pushed out is read again from the console when its cell needs it.
constexpr size_t ICON_BYTES_KEPT = 64;

struct
{
    bool checked = false;
    bool wanted = true;
    icon_cache::Lru<Bytes, u64> icons{ ICON_BYTES_KEPT };
    std::map<u64, int> textures;   // decoded once, small (NVG images), for the run
    icon_cache::Lru<Pixels, u64> pixels{ ICON_BYTES_KEPT };   // decoded off the UI thread, not a texture yet
    std::set<u64> no_icon;         // games known to have none (icons do not change)
    bool busy = false;
    std::set<u64> queued;          // asked while a read ran
    std::function<void()> done;
} s;

// An icon decoded and shrunk to ICON_PX at most (empty when it cannot be
// decoded), before it reaches the GPU. Plain CPU work, done off the UI thread
// with the read (a 256 x 256 JPEG takes a few ms on the console: 42 of them
// at once held a frame for 200 ms).
Pixels decode(const unsigned char* bytes, size_t size)
{
    Pixels out = icon_decode::decode(bytes, size, ICON_PX, ICON_PX);
    if (out.empty()) aurore::Logger::warning("icons: {} bytes cannot be decoded", size);
    else aurore::Logger::verbose("icons: {} bytes decoded to {}x{}", size, out.width, out.height);
    return out;
}

// The texture of decoded pixels (0 when there are none): UI thread only.
int upload(const Pixels& p)
{
    if (p.empty()) return 0;
    return nvgCreateImageRGBA(aurore::Application::getNVGContext(), p.width, p.height, 0, p.rgba.data());
}

// The picture SeedSwap kept of a game it installed (core/seedswap.h), empty
// when it keeps none.
Bytes seedswap_icon(u64 app_id)
{
    CoreSeedswapSheet sheet;
    std::string data;
    if (!core_seedswap_sheet("sdmc:", app_id, &sheet) || !sheet.icon_path[0] || !paths::read_file(sheet.icon_path, data)) return {};
    return Bytes(data.begin(), data.end());
}

void read_queued()
{
    if (s.busy || s.queued.empty()) return;
    auto wanted = std::make_shared<std::vector<PlayIcon>>();
    auto covers = std::make_shared<std::vector<game_cover::Source>>();
    for (u64 id : s.queued) {
        wanted->push_back(PlayIcon{ id, nullptr, 0 });
        covers->push_back(id & OWN ? game_cover::Source() : game_cover::source(id));
    }
    s.queued.clear();
    s.busy = true;
    aurore::Logger::debug("icons: reading {} icon(s) from the console", wanted->size());
    aurore::async([wanted, covers]() {
        // The pictures chosen first, each a small copy; the console is asked
        // for the others, and for those whose copy is gone or damaged.
        auto decoded = std::make_shared<std::vector<Pixels>>(wanted->size());
        std::vector<PlayIcon> asked;
        std::vector<size_t> places;
        for (size_t i = 0; i < wanted->size(); i++) {
            PlayIcon& icon = (*wanted)[i];
            if (!(*covers)[i].empty() && !playstats_cancelled()) {
                const Bytes copy = game_cover::read((*covers)[i]);
                if (!copy.empty()) (*decoded)[i] = decode(copy.data(), copy.size());
                if (!(*decoded)[i].empty()) icon.jpeg = (unsigned char*)std::malloc(copy.size());
                if (icon.jpeg) {
                    std::copy(copy.begin(), copy.end(), icon.jpeg);
                    icon.size = copy.size();
                    continue;
                }
            }
            asked.push_back(PlayIcon{ icon.app_id & ~OWN, nullptr, 0 });
            places.push_back(i);
        }
        if (!asked.empty()) playstats_icons(asked.data(), asked.size());
        for (size_t k = 0; k < asked.size(); k++) {
            PlayIcon& icon = (*wanted)[places[k]];
            icon.jpeg = asked[k].jpeg;
            icon.size = asked[k].size;
            if (!icon.jpeg && !playstats_cancelled()) {   // none from the console: the one SeedSwap kept
                const Bytes kept = seedswap_icon(icon.app_id & ~OWN);
                if (!kept.empty() && (icon.jpeg = (unsigned char*)std::malloc(kept.size()))) {
                    std::copy(kept.begin(), kept.end(), icon.jpeg);
                    icon.size = kept.size();
                }
            }
            if (icon.jpeg && icon.size && !playstats_cancelled()) (*decoded)[places[k]] = decode(icon.jpeg, icon.size);
        }
        if (playstats_cancelled()) {   // quitting: nobody to show them
            aurore::Logger::debug("icons: read cancelled, {} icon(s) dropped", wanted->size());
            for (PlayIcon& icon : *wanted) std::free(icon.jpeg);
            return;
        }
        aurore::sync([wanted, decoded]() {
            s.busy = false;
            size_t none = 0;
            for (size_t i = 0; i < wanted->size(); i++) {
                PlayIcon& icon = (*wanted)[i];
                if (icon.jpeg && icon.size) {
                    s.icons.put(icon.app_id, std::make_shared<const Bytes>(icon.jpeg, icon.jpeg + icon.size));
                    // Kept until it becomes a texture; a bound for a list
                    // scrolled past before its icons are shown (the one
                    // asked for longest ago goes first).
                    if (!(*decoded)[i].empty() && !s.textures.count(icon.app_id))
                        s.pixels.put(icon.app_id, std::make_shared<const Pixels>(std::move((*decoded)[i])));   // the least recent goes
                } else {
                    s.no_icon.insert(icon.app_id);
                    none++;
                    aurore::Logger::verbose("icons: {:016X} has none", (unsigned long long)icon.app_id);
                }
                std::free(icon.jpeg);
                icon.jpeg = nullptr;
            }
            aurore::Logger::debug("icons: {} read, {} without icon; {} texture(s), {} still queued", wanted->size(), none,
                                  s.textures.size(), s.queued.size());
            // A copy: it may call load(), which replaces s.done.
            if (const auto done = s.done) done();
            read_queued();
        });
    });
}
}   // namespace

bool wanted()
{
    if (!s.checked) {
        SysInfo si;
        sysinfo_get(&si);
        s.wanted  = !si.applet_mode;
        s.checked = true;
        aurore::Logger::debug("icons: {} ({} mode)", s.wanted ? "shown" : "not shown", s.wanted ? "title" : "applet");
    }
    return s.wanted;
}

std::shared_ptr<const std::vector<unsigned char>> bytes(u64 app_id)
{
    return s.icons.get(app_id);
}

int texture(u64 app_id, bool& owned)
{
    owned = false;
    auto tex = s.textures.find(app_id);
    if (tex != s.textures.end()) {
        s.icons.get(app_id);   // kept as recently used
        return tex->second;
    }
    const auto b = s.icons.get(app_id);
    if (!b || b->empty()) return 0;
    // Decoded with the read; else (its pixels dropped since) here.
    const auto ready = s.pixels.get(app_id);
    const int t = ready ? upload(*ready) : upload(decode(b->data(), b->size()));
    if (t && s.textures.size() < TEXTURES_KEPT) {
        s.textures.emplace(app_id, t);
        s.pixels.erase(app_id);
        aurore::Logger::verbose("icons: texture {} for {:016X} kept ({}/{})", t, (unsigned long long)app_id, s.textures.size(),
                                TEXTURES_KEPT);
        return t;
    }
    // A texture the cell frees: its pixels stay for the next one.
    owned = t != 0;
    return t;
}

int placeholder()
{
    static int tex = 0;
    static bool tried = false;
    if (tried) return tex;
    tried = true;
    std::string png;
    if (!paths::read_file(AURORE_ASSET("img/emoji/1f3ae.png"), png)) return 0;
    const Pixels icon = icon_decode::decode((const uint8_t*)png.data(), png.size());
    if (icon.empty()) return 0;
    const int w = icon.width, h = icon.height;
    // Grey, at 40 %: a shape that waits, on the cover's own grey, in either
    // theme. With a clear border: drawn centred, the image's edge pixels are
    // stretched to the cover's edges.
    constexpr int BORDER = 2;
    const int bw = w + 2 * BORDER, bh = h + 2 * BORDER;
    std::vector<unsigned char> out((size_t)bw * bh * 4, 0);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const unsigned char* p = icon.rgba.data() + ((size_t)y * w + x) * 4;
            unsigned char* q = out.data() + ((size_t)(y + BORDER) * bw + x + BORDER) * 4;
            q[0] = q[1] = q[2] = (unsigned char)((p[0] * 299 + p[1] * 587 + p[2] * 114) / 1000);
            q[3] = (unsigned char)(p[3] * 2 / 5);
        }
    tex = nvgCreateImageRGBA(aurore::Application::getNVGContext(), bw, bh, 0, out.data());
    return tex;
}

bool known(u64 app_id)
{
    return s.textures.count(app_id) || s.icons.contains(app_id) || s.no_icon.count(app_id);
}

void forget(u64 app_id)
{
    for (const u64 key : { app_id, app_id | OWN }) {
        s.textures.erase(key);
        s.pixels.erase(key);
        s.no_icon.erase(key);
        s.icons.erase(key);
    }
}

u64 own(u64 app_id)
{
    return app_id && !game_cover::source(app_id).empty() ? app_id | OWN : app_id;
}

std::vector<unsigned char> own_bytes(u64 app_id)
{
    PlayIcon icon = { app_id, nullptr, 0 };
    playstats_icons(&icon, 1);
    std::vector<unsigned char> bytes;
    if (icon.jpeg) bytes.assign(icon.jpeg, icon.jpeg + icon.size);
    std::free(icon.jpeg);
    return bytes.empty() ? seedswap_icon(app_id) : bytes;
}

void load(const std::vector<u64>& ids, std::function<void()> done)
{
    if (!wanted()) return;
    s.done = std::move(done);
    for (u64 id : ids)
        if (!known(id)) s.queued.insert(id);
    read_queued();
}

}   // namespace game_icons

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/game_icons.hpp"

#include <aurore.hpp>
#include <algorithm>
#include <cstdlib>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "action/atlas_cover_flow.hpp"
#include "action/game_cover.hpp"
#include "util/atlas_covers.hpp"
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
    std::set<u64> read;            // every game asked for in this run (own() ones left out)
    std::function<void()> done;
    std::set<u64> reading;         // the read that runs
    std::set<u64> renewing;        // renew(): known, to read again
    std::function<void()> renewed;
} s;

// Where an icon is looked for before the console: the picture a parent chose,
// then the game's cover from Atlas.
struct Pictures
{
    game_cover::Source chosen;
    std::string cover;
};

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

// The texture a renewed icon had takes its new pixels, so that every view that
// draws it follows; of another size, a new one is made as after forget().
void retexture(u64 id, const Pixels& p)
{
    const auto it = s.textures.find(id);
    if (it == s.textures.end()) return;
    NVGcontext* vg = aurore::Application::getNVGContext();
    int w = 0, h = 0;
    nvgImageSize(vg, it->second, &w, &h);
    if (!p.empty() && w == p.width && h == p.height) nvgUpdateImage(vg, it->second, p.rgba.data());
    else s.textures.erase(it);
}

void read_queued()
{
    if (s.busy || s.queued.empty()) return;
    auto wanted = std::make_shared<std::vector<PlayIcon>>();
    auto covers = std::make_shared<std::vector<Pictures>>();
    for (u64 id : s.queued) {
        wanted->push_back(PlayIcon{ id, nullptr, 0 });
        covers->push_back(id & OWN ? Pictures() : Pictures{ game_cover::source(id), atlas_cover_flow::file(id) });
    }
    // Those of this read to renew: asked for again meanwhile, one is read again.
    auto renew = std::make_shared<std::set<u64>>();
    for (const u64 id : s.queued)
        if (s.renewing.erase(id)) renew->insert(id);
    s.reading = std::move(s.queued);
    s.queued.clear();
    s.busy = true;
    aurore::Logger::debug("icons: reading {} icon(s) from the console", wanted->size());
    aurore::async([wanted, covers, renew]() {
        // The pictures chosen first, each a small copy, then the covers from
        // Atlas on the SD card; the console is asked for the others, and for
        // those whose picture is gone or damaged.
        auto decoded = std::make_shared<std::vector<Pixels>>(wanted->size());
        std::vector<PlayIcon> asked;
        std::vector<u64> coverless;   // their cover is not on the SD card yet
        std::vector<size_t> places;
        for (size_t i = 0; i < wanted->size(); i++) {
            PlayIcon& icon = (*wanted)[i];
            const Pictures& from = (*covers)[i];
            if ((!from.chosen.empty() || !from.cover.empty()) && !playstats_cancelled()) {
                Bytes copy = game_cover::read(from.chosen);
                if (!copy.empty()) (*decoded)[i] = decode(copy.data(), copy.size());
                if ((*decoded)[i].empty() && !from.cover.empty()) {
                    copy = atlas_covers::read_picture(from.cover);
                    if (!copy.empty()) (*decoded)[i] = decode(copy.data(), copy.size());
                    if ((*decoded)[i].empty()) coverless.push_back(icon.app_id);
                }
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
            if (icon.jpeg && icon.size && !playstats_cancelled()) (*decoded)[places[k]] = decode(icon.jpeg, icon.size);
        }
        if (playstats_cancelled()) {   // quitting: nobody to show them
            aurore::Logger::debug("icons: read cancelled, {} icon(s) dropped", wanted->size());
            for (PlayIcon& icon : *wanted) std::free(icon.jpeg);
            return;
        }
        aurore::sync([wanted, decoded, coverless, renew]() {
            s.busy = false;
            s.reading.clear();
            size_t none = 0;
            for (size_t i = 0; i < wanted->size(); i++) {
                PlayIcon& icon = (*wanted)[i];
                if (renew->contains(icon.app_id)) {
                    retexture(icon.app_id, (*decoded)[i]);
                    s.pixels.erase(icon.app_id);
                    s.icons.erase(icon.app_id);
                    s.no_icon.erase(icon.app_id);
                }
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
            if (s.renewing.empty() && s.renewed) std::exchange(s.renewed, nullptr)();
            atlas_cover_flow::want(coverless);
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
    return app_id && (!game_cover::source(app_id).empty() || !atlas_cover_flow::file(app_id).empty()) ? app_id | OWN : app_id;
}

std::vector<unsigned char> own_bytes(u64 app_id)
{
    PlayIcon icon = { app_id, nullptr, 0 };
    playstats_icons(&icon, 1);
    std::vector<unsigned char> bytes;
    if (icon.jpeg) bytes.assign(icon.jpeg, icon.jpeg + icon.size);
    std::free(icon.jpeg);
    return bytes;
}

std::vector<u64> known_ids()
{
    // The ones read and pushed out since are read again when they are needed.
    std::vector<u64> out;
    for (const u64 id : s.read)
        if (known(id) || s.reading.contains(id)) out.push_back(id);
    return out;
}

void renew(const std::vector<u64>& ids, std::function<void()> done)
{
    if (!wanted()) return;
    for (const u64 id : ids)
        if (known(id) || s.reading.contains(id)) {
            s.renewing.insert(id);
            s.queued.insert(id);
        }
    aurore::Logger::debug("icons: {} to renew of {}", s.renewing.size(), ids.size());
    if (s.renewing.empty()) return;
    s.renewed = std::move(done);
    read_queued();
}

void load(const std::vector<u64>& ids, std::function<void()> done)
{
    if (!wanted()) return;
    s.done = std::move(done);
    for (u64 id : ids)
        if (!known(id)) {
            s.queued.insert(id);
            if (!(id & OWN)) s.read.insert(id);
        }
    read_queued();
}

}   // namespace game_icons

// See icon_name.hpp.
#include "util/icon_name.hpp"

#include <algorithm>
#include <cmath>

#include <pg_stb.h>

#include "util/forwarder_icon.hpp"
#include "util/klog.hpp"

namespace icon_name
{

namespace
{
constexpr int   PX = 256;
constexpr float CAP = 0.70f;        // Sora Bold's capital height, of its em: sizes are ems, as the kit's icons say them
constexpr float TRACKING = -0.8f / 34;   // the kit's letter spacing at 34 px, of the em
constexpr uint8_t INK[3] = { 0xE8, 0xEE, 0xF7 };     // snow
constexpr uint8_t NIGHT[3] = { 0x0A, 0x10, 0x20 };   // the shade
constexpr int   SHADE_FROM = 168;
constexpr float SHADE_MOST = 0.78f;

// The next code point of `s` from `at` (moved past it); 0xFFFD for a byte
// that starts none.
int next_cp(const std::string& s, size_t& at)
{
    const unsigned char c = (unsigned char)s[at++];
    if (c < 0x80) return c;
    const int more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : -1;
    if (more < 0) return 0xFFFD;
    int cp = c & (0x3F >> more);
    for (int i = 0; i < more; i++) {
        if (at >= s.size() || ((unsigned char)s[at] & 0xC0) != 0x80) return 0xFFFD;
        cp = (cp << 6) | ((unsigned char)s[at++] & 0x3F);
    }
    return cp;
}

// Where the last character of `s` starts.
size_t last_start(const std::string& s)
{
    size_t at = s.size();
    while (at > 0 && ((unsigned char)s[--at] & 0xC0) == 0x80) {}
    return at;
}

// The font drawn so that its capitals are CAP of `size` high: an em of
// `size` in Sora, and the same height of letters in any other.
bool font_at(PgFont& f, std::span<const uint8_t> ttf, float size)
{
    if (ttf.empty() || !pg_font_init(&f, ttf.data(), 100)) return false;
    int w = 0, h = 0, x0 = 0, y0 = 0;
    unsigned char* g = pg_font_glyph(&f, 'H', 0, &w, &h, &x0, &y0);
    const bool     drawn = g != nullptr;
    pg_free(g);
    if (!drawn || h <= 0) return pg_font_init(&f, ttf.data(), size) != 0;
    return pg_font_init(&f, ttf.data(), size * CAP * 100 / (float)h) != 0;
}

bool covers(std::span<const uint8_t> ttf, const std::string& text)
{
    PgFont f;
    if (ttf.empty() || !pg_font_init(&f, ttf.data(), 16)) return false;
    for (size_t at = 0; at < text.size();)
        if (!pg_font_has(&f, next_cp(text, at))) return false;
    return true;
}

float width_of(const PgFont& f, const std::string& text, float size)
{
    float w = 0;
    int   prev = 0, n = 0;
    for (size_t at = 0; at < text.size(); n++) {
        const int cp = next_cp(text, at);
        if (prev) w += pg_font_kern(&f, prev, cp);
        w += pg_font_advance(&f, cp);
        prev = cp;
    }
    return n ? w + (n - 1) * TRACKING * size : 0;
}

void blend(std::vector<uint8_t>& rgba, int x, int y, const uint8_t* c, float a)
{
    if (x < 0 || y < 0 || x >= PX || y >= PX || a <= 0) return;
    uint8_t* p = &rgba[((size_t)y * PX + x) * 4];
    for (int i = 0; i < 3; i++) p[i] = (uint8_t)std::lround(p[i] + (c[i] - p[i]) * std::min(a, 1.0f));
    p[3] = 255;
}
}   // namespace

Fit fit(const std::string& name, float room, const std::function<float(const std::string&, float)>& width)
{
    Fit out;
    if (name.empty() || room <= 0) return out;
    for (const float size : SIZES) {
        out.size = size;
        if (width(name, size) <= room) {
            out.text = name;
            return out;
        }
    }
    // The smallest, its end cut: whole characters off until it fits with "…".
    std::string kept = name;
    while (!kept.empty()) {
        kept.erase(last_start(kept));
        while (!kept.empty() && kept.back() == ' ') kept.pop_back();
        if (kept.empty()) break;
        if (width(kept + "\xE2\x80\xA6", out.size) <= room) {
            out.text = kept + "\xE2\x80\xA6";
            return out;
        }
    }
    return out;   // not even one character and "…": nothing written
}

bool draw(std::vector<uint8_t>& rgba, const std::string& name, const Fonts& fonts, bool badged, bool shade)
{
    if (rgba.size() != (size_t)PX * PX * 4 || name.empty() || fonts.empty()) return false;
    std::span<const uint8_t> ttf = fonts.front();
    for (const auto& f : fonts)
        if (covers(f, name)) {
            ttf = f;
            break;
        }
    const float room = (float)((badged ? RIGHT_OF_BADGED : RIGHT) - LEFT);
    bool        usable = true;
    const Fit   how = fit(name, room, [&](const std::string& text, float size) {
        PgFont f;
        if (!font_at(f, ttf, size)) {
            usable = false;
            return 0.0f;
        }
        return width_of(f, text, size);
    });
    PgFont f;
    if (!usable || how.text.empty() || !font_at(f, ttf, how.size)) {
        klog::warn("fwicon", "name '{}' not written on the icon: {}", name, usable ? "no room for it" : "no usable font");
        return false;
    }
    if (shade)
        for (int y = SHADE_FROM; y < PX; y++) {
            const float t = std::min(1.0f, (float)(y - SHADE_FROM) / (BASELINE - 26 - SHADE_FROM));
            const float a = SHADE_MOST * t * t * (3 - 2 * t);
            for (int x = 0; x < PX; x++) blend(rgba, x, y, NIGHT, a);
        }
    const float wide = width_of(f, how.text, how.size);
    float       pen = LEFT + (room - wide) / 2;
    int         prev = 0;
    for (size_t at = 0; at < how.text.size();) {
        const int cp = next_cp(how.text, at);
        if (prev) pen += pg_font_kern(&f, prev, cp) + TRACKING * how.size;
        int            w = 0, h = 0, x0 = 0, y0 = 0;
        unsigned char* g = pg_font_has(&f, cp) ? pg_font_glyph(&f, cp, pen - std::floor(pen), &w, &h, &x0, &y0) : nullptr;
        for (int yy = 0; g && yy < h; yy++)
            for (int xx = 0; xx < w; xx++)
                blend(rgba, (int)std::floor(pen) + x0 + xx, BASELINE + y0 + yy, INK, g[yy * w + xx] / 255.0f);
        pg_free(g);
        pen += pg_font_advance(&f, cp);
        prev = cp;
    }
    klog::debug("fwicon", "name '{}' written on the icon at {} px, {:.0f} px wide of {:.0f}{}", how.text, (int)how.size, wide, room,
                how.text == name ? "" : " (cut)");
    return true;
}

std::vector<uint8_t> dressed(const std::vector<uint8_t>& icon, const std::string& name, const Fonts& fonts, bool shade,
                             const std::vector<uint8_t>& badge)
{
    if (name.empty() && badge.empty()) return icon;
    std::vector<uint8_t> base = forwarder_icon::square_of(icon, 50, PX);
    if (base.empty()) {
        klog::warn("fwicon", "icon not dressed: its {} bytes cannot be decoded, left as it is", icon.size());
        return icon;
    }
    int                        w = 0, h = 0;
    const std::vector<uint8_t> over = badge.empty() ? std::vector<uint8_t>() : forwarder_icon::rgba_of(badge, w, h);
    if (!badge.empty() && over.empty()) klog::warn("fwicon", "badge not drawn: its {} bytes are not a readable PNG", badge.size());
    bool changed = false;
    if (!name.empty()) changed = draw(base, name, fonts, !over.empty(), shade);
    if (!over.empty()) {
        forwarder_icon::draw_over(base, PX, over.data(), w, h);
        changed = true;
    }
    if (!changed) return icon;
    std::vector<uint8_t> out = forwarder_icon::jpeg_from_rgba(base.data(), PX, PX);
    return out.empty() ? icon : out;
}

}   // namespace icon_name

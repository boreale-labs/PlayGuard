// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/atlas_cover_flow.hpp"

#include <sys/stat.h>

#include <ctime>
#include <map>
#include <memory>

#include <aurore.hpp>

#include "action/forwarder_flow_shared.hpp"
#include "action/play_data.hpp"
#include "ui/ui.hpp"
#include "util/forwarder_icon.hpp"
#include "util/icon_cache.hpp"
#include "util/klog.hpp"
#include "util/nro.hpp"
#include "util/paths.hpp"

namespace atlas_cover_flow
{

namespace
{
using atlas_covers::Answer;
using atlas_covers::Book;

std::shared_ptr<const Book> s_book;   // null: not read yet
bool s_asked = false;

std::string book_file()
{
    return paths::cache_dir() + "/atlas_covers.json";
}

std::string pictures_dir()
{
    return paths::cache_dir() + "/atlas_covers";
}

// Where the copy a forwarder names is on this SD card.
std::string kept_path(const std::string& icon)
{
    return forwarder_flow::detail::on_sd(nro::sd_path(icon));
}

long age_of(const std::string& path)
{
    struct stat st;
    return stat(path.c_str(), &st) == 0 ? (long)(std::time(nullptr) - st.st_mtime) : -1;
}

Book kept_book()
{
    std::string text;
    return paths::read_file(book_file(), text) ? atlas_covers::parse(text) : Book();
}

// On a worker: the list kept, or a new one when it is over a week old.
Book read_list()
{
    const size_t gone = icon_cache::prune_dir(pictures_dir(), atlas_covers::FOLDER_MAX_BYTES);
    if (gone) klog::info("atlas", "{} old cover(s) removed, over {} MB", gone, atlas_covers::FOLDER_MAX_BYTES / (1024 * 1024));
    Book kept = kept_book();
    const long age = age_of(book_file());
    klog::debug("atlas", "list kept: {} game(s), {} s old", kept.games.size(), age);
    if (!kept.games.empty() && !atlas_covers::stale(age)) return kept;
    std::string body, why;
    if (atlas_covers::fetch_book(&body, &why) != Answer::Ok) {
        klog::warn("atlas", "list of covers not read: {}", why);
        return kept;
    }
    Book fresh = atlas_covers::parse(body);
    if (fresh.games.empty()) return kept;   // damaged or newer: said by parse()
    klog::info("atlas", "list of covers read: {} game(s), made {}", fresh.games.size(), fresh.day);
    if (!kept.newer) ui::keep_copy("Atlas covers", book_file(), body);
    return fresh;
}
}   // namespace

std::vector<Cover> offered()
{
    if (!s_book) s_book = std::make_shared<const Book>(kept_book());
    const auto stats = play_data::latest();
    if (!stats || s_book->games.empty()) {
        klog::debug("atlas", "no cover offered ({})", stats ? "no list yet" : "no play data yet");
        return {};
    }
    std::vector<std::pair<uint64_t, uint64_t>> played;
    std::map<uint64_t, const GameStat*> games;
    for (u32 i = 0; i < stats->count; i++) {
        played.emplace_back(stats->games[i].app_id, stats->games[i].total_s);
        games[stats->games[i].app_id] = &stats->games[i];
    }
    std::vector<Cover> out;
    for (const uint64_t title : atlas_covers::offered(*s_book, std::move(played))) {
        const std::string name = atlas_covers::name_of(*s_book, title), icon = atlas_covers::ref_of(name);
        if (s_asked || paths::file_exists(atlas_covers::picture_path(pictures_dir(), name)) || paths::file_exists(kept_path(icon)))
            out.push_back({ icon, play_data::game_name(*games[title]) });
    }
    klog::debug("atlas", "{} cover(s) offered for {} game(s) played{}", out.size(), games.size(), s_asked ? "" : ", those on the SD card");
    return out;
}

bool asked()
{
    return s_asked;
}

void ask(std::function<void(bool)> done)
{
    klog::info("atlas", "covers asked for");
    ui::in_background("Atlas list", [done = std::move(done)]() {
        auto book = std::make_shared<const Book>(read_list());
        if (ui::quitting()) return;
        aurore::sync([book, done]() {
            const bool ok = !book->games.empty();
            if (ok) {
                s_book = book;
                s_asked = true;
            }
            done(ok);
        });
    });
}

std::vector<uint8_t> read(const std::string& icon)
{
    const std::string name = atlas_covers::name_of_ref(icon);
    if (name.empty()) return {};
    std::vector<uint8_t> bytes = atlas_covers::read_picture(atlas_covers::picture_path(pictures_dir(), name));
    return bytes.empty() ? atlas_covers::read_picture(kept_path(icon)) : bytes;
}

Answer get(const std::string& icon, std::vector<uint8_t>* picture)
{
    *picture = read(icon);
    if (!picture->empty()) return Answer::Ok;
    const std::string name = atlas_covers::name_of_ref(icon);
    std::string body, why;
    const Answer answer = atlas_covers::fetch_picture(name, &body, &why);
    if (answer != Answer::Ok) {
        klog::warn("atlas", "cover {} not downloaded: {}", name, why);
        return answer;
    }
    picture->assign(body.begin(), body.end());
    int w = 0, h = 0;
    if (forwarder_icon::rgba_of(*picture, w, h).empty()) {
        klog::warn("atlas", "cover {}: {} bytes are no picture", name, body.size());
        picture->clear();
        return Answer::None;
    }
    ui::keep_copy("Atlas cover", atlas_covers::picture_path(pictures_dir(), name), body);
    klog::debug("atlas", "cover {} kept, {} bytes", name, body.size());
    return Answer::Ok;
}

bool keep(const std::string& icon)
{
    if (atlas_covers::name_of_ref(icon).empty()) return true;
    const std::string path = kept_path(icon);
    if (paths::file_exists(path)) return true;
    const std::vector<uint8_t> bytes = read(icon);
    std::string error;
    if (bytes.empty() || !paths::ensure_dir(path.substr(0, path.rfind('/'))) ||
        !paths::atomic_write(path, std::string(bytes.begin(), bytes.end()), &error)) {
        klog::error("atlas", "{} not kept ({} bytes): {}", path, bytes.size(), error);
        return false;
    }
    klog::debug("atlas", "{} kept for its forwarder, {} bytes", path, bytes.size());
    return true;
}

}   // namespace atlas_cover_flow

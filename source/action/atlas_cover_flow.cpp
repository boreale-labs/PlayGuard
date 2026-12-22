// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/atlas_cover_flow.hpp"

#include <sys/stat.h>

#include <atomic>
#include <chrono>
#include <ctime>
#include <map>
#include <memory>
#include <set>

#include <aurore.hpp>

#include "action/game_cover.hpp"
#include "action/game_icons.hpp"
#include "ui/ui.hpp"
#include "util/atlas_covers.hpp"
#include "util/config.hpp"
#include "util/icon_cache.hpp"
#include "util/icon_decode.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/title_id.hpp"

namespace atlas_cover_flow
{

namespace
{
using atlas_covers::Answer;
using atlas_covers::Book;

// After a failed request, no other before this long.
constexpr auto RETRY = std::chrono::minutes(10);
// Covers downloaded before the icons shown are renewed: they come in small groups.
constexpr size_t GROUP = 6;

std::shared_ptr<const Book> s_book;   // null: off, or not read yet
// Raised by each change of the setting: what an earlier one asked for is dropped.
std::atomic<unsigned> s_turn{ 0 };
std::map<std::string, std::set<uint64_t>> s_waiting;   // a cover's name -> the games it is for
std::set<std::string> s_none;                          // the covers that cannot be had, for the run
bool s_downloading = false;
std::chrono::steady_clock::time_point s_retry_at;

std::string book_file()
{
    return paths::cache_dir() + "/atlas_covers.json";
}

std::string pictures_dir()
{
    return paths::cache_dir() + "/atlas_covers";
}

long age_of(const std::string& path)
{
    struct stat st;
    return stat(path.c_str(), &st) == 0 ? (long)(std::time(nullptr) - st.st_mtime) : -1;
}

// The icons of `titles` read again where they are shown, then every screen told.
void renew(const std::vector<uint64_t>& titles)
{
    if (!titles.empty()) game_icons::renew({ titles.begin(), titles.end() }, []() { game_cover::redraw(); });
}

// `book` in place of the one in use (null: none): the games shown whose cover changes follow.
void adopt(std::shared_ptr<const Book> book)
{
    const std::shared_ptr<const Book> before = std::move(s_book);
    s_book = std::move(book);
    std::vector<uint64_t> changed;
    for (const u64 id : game_icons::known_ids()) {
        const std::string was = before ? atlas_covers::name_of(*before, id) : "", is = s_book ? atlas_covers::name_of(*s_book, id) : "";
        if (was != is) changed.push_back(id);
    }
    klog::debug("atlas", "covers in use: {} game(s), {} icon(s) shown change", s_book ? s_book->games.size() : 0, changed.size());
    renew(changed);
}

// On a worker: the list kept, then a new one when it is over a week old.
void read_list(unsigned turn)
{
    const size_t gone = icon_cache::prune_dir(pictures_dir(), atlas_covers::FOLDER_MAX_BYTES);
    if (gone) klog::info("atlas", "{} old cover(s) removed, over {} MB", gone, atlas_covers::FOLDER_MAX_BYTES / (1024 * 1024));
    const auto offer = [turn](Book book) {
        aurore::sync([turn, book = std::make_shared<const Book>(std::move(book))]() {
            if (turn == s_turn) adopt(book);
        });
    };
    std::string text;
    Book kept;
    if (paths::read_file(book_file(), text)) kept = atlas_covers::parse(text);
    const long age = age_of(book_file());
    const bool newer = kept.newer, usable = !kept.games.empty();
    klog::debug("atlas", "list kept: {} game(s), {} s old", kept.games.size(), age);
    if (usable) offer(std::move(kept));
    if ((usable && !atlas_covers::stale(age)) || turn != s_turn || ui::quitting()) return;
    std::string body, why;
    if (atlas_covers::fetch_book(&body, &why) != Answer::Ok) {
        klog::warn("atlas", "list of covers not read: {}", why);
        return;
    }
    Book fresh = atlas_covers::parse(body);
    if (fresh.games.empty()) return;   // damaged or newer: said by parse(), the one kept stays
    klog::info("atlas", "list of covers read: {} game(s), made {}", fresh.games.size(), fresh.day);
    if (!newer) ui::keep_copy("Atlas covers", book_file(), body);
    offer(std::move(fresh));
}

// On a worker: a cover downloaded, checked and kept.
Answer download(const std::string& name)
{
    std::string body, why;
    const Answer answer = atlas_covers::fetch_picture(name, &body, &why);
    if (answer != Answer::Ok) {
        klog::warn("atlas", "cover {} not downloaded: {}", name, why);
        return answer;
    }
    if (icon_decode::decode((const uint8_t*)body.data(), body.size(), game_icons::ICON_PX, game_icons::ICON_PX).empty()) {
        klog::warn("atlas", "cover {}: {} bytes are no picture", name, body.size());
        return Answer::None;
    }
    ui::keep_copy("Atlas cover", atlas_covers::picture_path(pictures_dir(), name), body);
    klog::debug("atlas", "cover {} kept, {} bytes", name, body.size());
    return Answer::Ok;
}

void download_next()
{
    if (s_downloading || s_waiting.empty() || std::chrono::steady_clock::now() < s_retry_at) return;
    std::vector<std::string> names;
    for (const auto& one : s_waiting) {
        names.push_back(one.first);
        if (names.size() == GROUP) break;
    }
    s_downloading = true;
    klog::debug("atlas", "{} cover(s) to download, {} now", s_waiting.size(), names.size());
    ui::in_background("Atlas covers", [names, turn = s_turn.load()]() {
        std::vector<std::pair<std::string, Answer>> answers;
        for (const std::string& name : names) {
            if (turn != s_turn || ui::quitting()) break;
            answers.emplace_back(name, download(name));
            if (answers.back().second == Answer::Failed) break;   // the others would wait as long
        }
        if (ui::quitting()) return;
        aurore::sync([answers, turn]() {
            s_downloading = false;
            if (turn == s_turn) {
                std::vector<uint64_t> come;
                for (const auto& [name, answer] : answers) {
                    if (answer == Answer::Failed) {
                        s_retry_at = std::chrono::steady_clock::now() + RETRY;
                        continue;
                    }
                    if (answer == Answer::None) s_none.insert(name);
                    else come.insert(come.end(), s_waiting[name].begin(), s_waiting[name].end());
                    s_waiting.erase(name);
                }
                renew(come);
            }
            download_next();
        });
    });
}
}   // namespace

void start()
{
    if (!config::get().atlas_covers || !game_icons::wanted()) {
        klog::debug("atlas", "covers not used ({})", config::get().atlas_covers ? "applet mode" : "off");
        return;
    }
    ui::in_background("Atlas list", [turn = s_turn.load()]() { read_list(turn); });
}

void set_on(bool on)
{
    klog::info("atlas", "covers turned {}", on ? "on" : "off");
    config::get().atlas_covers = on;
    ui::save_config();
    s_turn++;
    s_waiting.clear();
    s_none.clear();
    s_retry_at = {};
    if (on) start();
    else adopt(nullptr);
}

std::string file(uint64_t title)
{
    const std::string name = s_book ? atlas_covers::name_of(*s_book, title) : "";
    return name.empty() ? "" : atlas_covers::picture_path(pictures_dir(), name);
}

void want(const std::vector<uint64_t>& titles)
{
    if (!s_book) return;
    for (const uint64_t title : titles) {
        const std::string name = atlas_covers::name_of(*s_book, title);
        if (name.empty() || s_none.contains(name)) continue;
        klog::verbose("atlas", "{}: cover {} wanted", title_id::text(title), name);
        s_waiting[name].insert(title);
    }
    download_next();
}

}   // namespace atlas_cover_flow

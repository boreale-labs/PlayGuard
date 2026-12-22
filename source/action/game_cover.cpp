// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/game_cover.hpp"

#include <aurore.hpp>
#include <cstdio>
#include <map>
#include <set>

#include "action/atlas_cover_flow.hpp"
#include "action/forwarder_flow.hpp"
#include "action/game_icons.hpp"
#include "action/game_rename.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/title_names.hpp"
#include "activity/icon_sheet.hpp"
#include "ui/play_ui.hpp"
#include "util/atlas_covers.hpp"
#include "util/forwarder_icon.hpp"
#include "util/game_covers.hpp"
#include "util/homebrew_view.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/title_id.hpp"

using namespace aurore::literals;

namespace game_cover
{

namespace
{
game_covers::Covers s_covers;
bool s_loaded = false;
unsigned s_version = 0;
// The copies chosen in this run and not on the SD card yet.
std::map<uint64_t, std::shared_ptr<const Bytes>> s_fresh;

std::string covers_file()
{
    return paths::nand_dir() + "/game_covers.json";
}

game_covers::Covers& covers()
{
    if (!s_loaded) {
        s_loaded = true;
        std::string text;
        if (paths::read_file(covers_file(), text)) s_covers = game_covers::parse(text);
    }
    return s_covers;
}

// The title whose copy `id` shows, 0 none.
uint64_t shown_for(uint64_t id)
{
    const game_covers::Covers& c = covers();
    if (c.by_title.empty()) return 0;
    return game_covers::find(c, id, game_rename::is_homebrew(id) ? title_names::recorded(id) : "");
}

// Every title `game` is shown for, with its own name; a homebrew's
// forwarders gone from the play log too, or one of them would give the old
// picture to the next one made.
std::map<uint64_t, std::string> titles_of(const GameStat& game)
{
    std::map<uint64_t, std::string> out = game_rename::titles_of(game);
    if (!game_rename::is_homebrew(game.app_id)) return out;
    std::set<std::string> owns;
    for (const auto& [id, own] : out)
        if (!own.empty()) owns.insert(homebrew_view::same_name(own));
    for (const uint64_t id : game_covers::titles_of(covers(), owns)) out.emplace(id, covers().by_title.at(id).original);
    return out;
}

// The title's own icon, or the controller that stands in for a game without
// one (deleted since).
Bytes own_icon(uint64_t id)
{
    Bytes own = game_icons::own_bytes(id);
    std::string stand_in;
    if (own.empty() && paths::read_file(AURORE_ASSET("img/emoji/1f3ae.png"), stand_in))
        own = forwarder_icon::placeholder(Bytes(stand_in.begin(), stand_in.end()));
    return own;
}

// Whether it may change now: the file is this version's, the PIN was given.
bool allowed(uint64_t id)
{
    if (covers().newer) {
        klog::warn("covers", "{}: picture not changed, the file is a newer version's", title_id::text(id));
        ui::notify("playguard/activity/homebrew/err_newer"_i18n);
        return false;
    }
    if (!pin_lock::confirm()) {
        klog::info("covers", "{}: picture not changed, no PIN", title_id::text(id));
        ui::refuse(pin_lock::refusal_text());
        return false;
    }
    return true;
}

// The icons drawn from now on; the screens told once the title's is read, so
// that each finds it ready.
void changed(uint64_t shown, const std::map<uint64_t, std::string>& titles, std::function<void()> done)
{
    s_version++;
    for (const auto& title : titles) game_icons::forget(title.first);
    game_icons::load({ shown }, [shown, done = std::move(done), told = std::make_shared<bool>(false)]() {
        // Another read's end calls it too: not ready, or said already.
        if (*told || !game_icons::known(shown)) return;
        *told = true;
        play_data::notify();
        if (done) done();
    });
}

// The file as it is now, after the copy of each of `titles` is written; with
// no `copy`, theirs go once the file no longer names them. One save after the
// other, in the order asked.
void save(const std::map<uint64_t, std::string>& titles, std::shared_ptr<const Bytes> copy)
{
    std::vector<std::pair<uint64_t, std::string>> copies;
    for (const auto& title : titles) copies.emplace_back(title.first, game_covers::copy_path(paths::nand_dir(), title.first));
    ui::write_later("game pictures", [dir = paths::nand_dir() + "/covers", file = covers_file(), text = game_covers::text(covers()), copies, copy]() {
        std::string error;
        bool written = true;
        if (copy) {
            written = paths::ensure_dir(dir);
            for (const auto& one : copies)
                if (!paths::atomic_write(one.second, std::string(copy->begin(), copy->end()), &error)) written = false;
        }
        if (!paths::atomic_write(file, text, &error)) written = false;
        if (written && !copy)
            for (const auto& one : copies) (void)std::remove(one.second.c_str());
        if (!written) {
            klog::error("covers", "chosen pictures not saved: {}", error);
            aurore::sync([]() { ui::error("playguard/activity/picture/save_err"_i18n); });
            return;
        }
        klog::debug("covers", "{} cop{} {}", copies.size(), copies.size() == 1 ? "y" : "ies", copy ? "written" : "removed");
        aurore::sync([copies, copy]() {
            for (const auto& one : copies)
                if (const auto it = s_fresh.find(one.first); it != s_fresh.end() && it->second == copy) s_fresh.erase(it);
        });
    });
}

void choose(const GameStat& game, const std::string& picture, int x, std::function<void()> done)
{
    if (!allowed(game.app_id)) return;
    klog::debug("covers", "{}: copy made of {} (square at {})", title_id::text(game.app_id), picture, x);
    ui::in_background("game picture", [game, picture, x, done]() {
        auto copy = std::make_shared<const Bytes>(forwarder_icon::from_screenshot(forwarder_flow::shot_bytes(picture), x));
        if (ui::quitting()) return;
        aurore::sync([game, picture, x, done, copy]() {
            if (copy->empty() || copy->size() > game_covers::COPY_MAX_BYTES) {
                klog::warn("covers", "{}: {} cannot be used ({} bytes made)", title_id::text(game.app_id), picture, copy->size());
                ui::error("playguard/forwarders/icon_file_bad"_i18n);
                return;
            }
            const auto titles = titles_of(game);
            for (const auto& [id, own] : titles) {
                game_covers::set(covers(), id, { picture, x, own });
                s_fresh[id] = copy;
            }
            klog::info("covers", "{}: its own picture from {} ({} title(s), {} bytes)", title_id::text(game.app_id), picture,
                       titles.size(), copy->size());
            save(titles, copy);
            changed(game.app_id, titles, done);
        });
    });
}
}   // namespace

Source source(uint64_t id)
{
    const uint64_t from = shown_for(id);
    if (!from) return {};
    const auto it = s_fresh.find(from);
    return it != s_fresh.end() ? Source{ it->second, "" } : Source{ nullptr, game_covers::copy_path(paths::nand_dir(), from) };
}

Bytes read(const Source& from)
{
    if (from.fresh) return *from.fresh;
    return from.path.empty() ? Bytes() : game_covers::read_copy(from.path);
}

unsigned version()
{
    return s_version;
}

void reload()
{
    klog::debug("covers", "chosen pictures to be read again");
    std::set<uint64_t> titles;
    for (const auto& [id, cover] : covers().by_title) titles.insert(id);
    s_covers = {};
    s_fresh.clear();
    s_loaded = false;
    s_version++;
    for (const auto& [id, cover] : covers().by_title) titles.insert(id);
    for (const uint64_t id : titles) game_icons::forget(id);
}

void redraw()
{
    s_version++;
    play_data::notify();
}

bool can_choose(uint64_t id)
{
    return game_rename::can_rename(id) && game_icons::wanted();
}

void ask(const GameStat& game, std::function<void()> done)
{
    const uint64_t id = game.app_id, from = shown_for(id);
    icon_sheet::Subject subject;
    subject.name = play_data::game_name(game);
    subject.title = "playguard/activity/picture/title"_i18n;
    // What it shows without a chosen picture: its cover from Atlas once that is
    // on the SD card, else the console's icon.
    const std::string cover = atlas_cover_flow::file(id);
    const bool covered = !cover.empty() && paths::file_exists(cover);
    subject.own_note = covered ? "playguard/activity/atlas/own_note"_i18n : "playguard/activity/picture/own_note"_i18n;
    subject.pictures_first = true;
    if (from) {
        subject.chosen = true;
        subject.picture = covers().by_title.at(from).picture;
        subject.x = covers().by_title.at(from).x;
        // The copy itself: the picture may be gone, or another by now.
        subject.now = [now = source(id)]() { return read(now); };
    }
    subject.own = [id, cover = covered ? cover : ""]() {
        const Bytes bytes = atlas_covers::read_picture(cover);
        return bytes.empty() ? own_icon(id) : bytes;
    };
    klog::debug("covers", "{}: pictures offered, {} in use", title_id::text(id), from ? "one" : "none");
    // Those named after the game first: a card can hold more than are offered.
    const auto files = forwarder_flow::icon_files({ title_id::text(id), play_data::own_name(game), subject.name });
    icon_sheet::open(std::move(subject), forwarder_flow::album_shots(), files, [game, done](const std::string& picture, int x) {
        if (picture.empty()) restore(game, done);
        else choose(game, picture, x, done);
    });
}

void restore(const GameStat& game, std::function<void()> done)
{
    if (!allowed(game.app_id)) return;
    const auto titles = titles_of(game);
    bool any = false;
    for (const auto& title : titles) {
        any |= game_covers::clear(covers(), title.first);
        s_fresh.erase(title.first);
    }
    if (!any) {
        klog::debug("covers", "{}: its own icon already", title_id::text(game.app_id));
        return;
    }
    klog::info("covers", "{}: back to its own icon ({} title(s))", title_id::text(game.app_id), titles.size());
    save(titles, nullptr);
    changed(game.app_id, titles, done);
}

}   // namespace game_cover

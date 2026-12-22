// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/game_rename.hpp"

#include <algorithm>
#include <aurore.hpp>
#include <map>
#include <set>
#include <vector>

#include "action/homebrews.hpp"
#include "action/pin_lock.hpp"
#include "action/play_data.hpp"
#include "action/title_names.hpp"
#include "sync/sync_titles.h"
#include "ui/play_ui.hpp"
#include "util/game_names.hpp"
#include "util/homebrew_view.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/title_id.hpp"

using namespace aurore::literals;

namespace game_rename
{

namespace
{
game_names::Names s_names;
bool s_loaded = false;
unsigned s_version = 0;

std::string names_file()
{
    return paths::nand_dir() + "/game_names.json";
}

game_names::Names& names()
{
    if (!s_loaded) {
        s_loaded = true;
        std::string text;
        if (paths::read_file(names_file(), text)) s_names = game_names::parse(text);
    }
    return s_names;
}

// The titles' own names, each once whatever its case and spaces.
std::map<std::string, std::string> own_names(const std::map<uint64_t, std::string>& titles)
{
    std::map<std::string, std::string> out;
    for (const auto& [id, own] : titles)
        if (!own.empty()) out.emplace(homebrew_view::same_name(own), own);
    return out;
}

// Whose homebrews `titles` are: the accounts whose figures a change of the
// groups may move.
void add_owners(const std::map<uint64_t, std::string>& titles, std::set<play_data::Key>& out)
{
    for (const auto& [id, own] : titles) out.insert(homebrews::owner(id));
}

// `name` "": back to their own.
bool change(const GameStat& game, const std::string& name)
{
    game_names::Names& n = names();
    if (n.newer) {
        klog::warn("names", "{} not renamed: the file is a newer version's", title_id::text(game.app_id));
        ui::notify("playguard/activity/homebrew/err_newer"_i18n);
        return false;
    }
    if (!pin_lock::confirm()) {
        klog::info("names", "{} not renamed: no PIN", title_id::text(game.app_id));
        ui::refuse(pin_lock::refusal_text());
        return false;
    }
    std::map<uint64_t, std::string> titles = titles_of(game);
    if (is_homebrew(game.app_id)) {
        // Its forwarders gone from the play log too: one of them would
        // otherwise still give the old choice to the next one made.
        std::set<std::string> owns;
        for (const auto& known : own_names(titles)) owns.insert(known.first);
        for (const uint64_t id : game_names::titles_of(n, owns)) titles.emplace(id, n.by_title.at(id).original);
    }
    std::set<play_data::Key> accounts;
    add_owners(titles, accounts);
    bool changed = false;
    for (const auto& [id, own] : titles) changed |= name.empty() ? game_names::clear(n, id) : game_names::set(n, id, name, own);
    if (!changed) {
        klog::debug("names", "{}: the same name, nothing to save", title_id::text(game.app_id));
        return true;
    }
    s_version++;
    klog::info("names", "{} {} ({} title(s))", title_id::text(game.app_id), name.empty() ? "back to its own name" : "renamed", titles.size());
    ui::write_later("game names", [file = names_file(), text = game_names::text(n)]() {
        std::string error;
        if (!paths::atomic_write(file, text, &error)) klog::error("names", "chosen names not saved: {}", error);
    }, "game_names.json");
    add_owners(titles, accounts);
    play_data::owners_changed(std::vector<play_data::Key>(accounts.begin(), accounts.end()));
    return true;
}
}   // namespace

bool is_homebrew(uint64_t id)
{
    const SyncTitleKind kind = title_names::kind(id);
    return kind == SyncTitle_Homebrew || kind == SyncTitle_PlayGuard;
}

std::map<uint64_t, std::string> titles_of(const GameStat& game)
{
    std::map<uint64_t, std::string> out;
    for (const uint64_t id : homebrews::groups().members(game.app_id)) out[id] = "";
    out[game.app_id] = play_data::known_name(game);
    const auto all = play_data::latest("");
    for (uint32_t i = 0; all && i < all->count; i++)
        if (const auto it = out.find(all->games[i].app_id); it != out.end()) it->second = play_data::known_name(all->games[i]);
    return out;
}

std::string chosen(uint64_t id, const std::string& own)
{
    const game_names::Names& n = names();
    if (n.by_title.empty()) return "";
    const std::string name = game_names::of(n, id);
    if (!name.empty() || own.empty() || !is_homebrew(id)) return name;
    return game_names::of_original(n, own);
}

unsigned version()
{
    return s_version;
}

void reload()
{
    klog::debug("names", "chosen names to be read again");
    s_names = {};
    s_loaded = false;
    s_version++;
}

bool can_rename(uint64_t id)
{
    return id && play_data::system_name(id).empty();
}

std::string original(const GameStat& game)
{
    std::string out;
    for (const auto& [same, own] : own_names(titles_of(game))) out += (out.empty() ? "" : " · ") + own;
    return out.empty() ? play_data::own_name(game) : out;
}

void ask(const GameStat& game, std::function<void()> done)
{
    const std::string now = play_data::game_name(game);
    ui::prompt_text("playguard/activity/rename/prompt"_i18n, now, (int)game_names::MAX_NAME, [game, now, done](const std::string& typed) {
        const std::string name = game_names::clean(typed);
        if (name.empty() || name == now) {
            klog::debug("names", "{}: {}", title_id::text(game.app_id), name.empty() ? "nothing typed" : "the name it has");
            return;
        }
        // Its own name typed back is no choice, unless it gathers homebrews of other names.
        const bool own = name == play_data::own_name(game) && own_names(titles_of(game)).size() < 2;
        if (change(game, own ? "" : name) && done) done();
    });
}

void restore(const GameStat& game, std::function<void()> done)
{
    if (change(game, "") && done) done();
}

}   // namespace game_rename

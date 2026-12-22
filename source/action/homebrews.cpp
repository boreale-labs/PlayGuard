// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/homebrews.hpp"

#include <algorithm>
#include <aurore.hpp>

#include "action/game_rename.hpp"
#include "action/pin_lock.hpp"
#include "action/title_names.hpp"
#include "sync/sync_titles.h"
#include "ui/play_ui.hpp"
#include "util/activity_summary.hpp"
#include "util/klog.hpp"
#include "util/number.hpp"
#include "util/paths.hpp"
#include "util/play_owners.hpp"
#include "util/title_id.hpp"

using namespace aurore::literals;

namespace homebrews
{

namespace
{
play_owners::Owners s_owners;
bool s_loaded = false;
unsigned s_version = 1;

std::string owners_file()
{
    return paths::nand_dir() + "/homebrew_owners.json";
}

play_owners::Owners& owners()
{
    if (!s_loaded) {
        s_loaded = true;
        std::string text;
        if (paths::read_file(owners_file(), text)) s_owners = play_owners::parse(text);
    }
    return s_owners;
}

void save_owners(const play_owners::Owners& o)
{
    ui::write_later("homebrew owners", [file = owners_file(), text = play_owners::text(o)]() {
        std::string error;
        if (!paths::atomic_write(file, text, &error)) klog::error("homebrew", "owners not saved: {}", error);
    }, "homebrew_owners.json");
}

bool is_homebrew(const GameStat& g)
{
    const SyncTitleKind kind = title_names::kind(g.app_id);
    return kind == SyncTitle_Homebrew || kind == SyncTitle_PlayGuard;
}

std::string lower(std::string s)
{
    for (char& c : s)
        if (c >= 'A' && c <= 'F') c = (char)(c - 'A' + 'a');
    return s;
}

// The titles shown with `id`: its group, and the one of `name` for a
// forwarder the console has not logged yet. Never 0.
std::vector<uint64_t> titles_of(uint64_t id, const std::string& name)
{
    const homebrew_view::Groups& known = groups();
    std::vector<uint64_t> out;
    if (id) out = known.members(id);
    const auto it = name.empty() || known.into.count(id) ? known.by_name.end() : known.by_name.find(homebrew_view::same_name(name));
    if (it != known.by_name.end())
        for (const uint64_t title : known.members(it->second)) out.push_back(title);
    return out;
}
}   // namespace

namespace
{
// The titles an account has figures for already, in the reads at hand.
std::set<uint64_t> titles_with_account()
{
    std::set<uint64_t> out;
    for (const PlayAccount& a : play_data::accounts()) {
        const auto theirs = play_data::latest(play_data::key_of(&a));
        for (uint32_t i = 0; theirs && i < theirs->count; i++) out.insert(groups().shown_as(theirs->games[i].app_id));
    }
    return out;
}
}   // namespace

bool can_give(uint64_t id)
{
    if (play_data::accounts().size() < 2) return false;
    return !owner(id).empty() || !titles_with_account().count(groups().shown_as(id));
}

const homebrew_view::Groups& groups()
{
    static std::shared_ptr<const PlayStats> from;
    static homebrew_view::Groups made;
    static unsigned names = 0;
    const auto all = play_data::latest("");
    if (all != from || names != game_rename::version()) {
        from  = all;
        names = game_rename::version();
        made = all ? homebrew_view::group(*all, is_homebrew, [](const GameStat& g) { return play_data::known_name(g); },
                                          [](const GameStat& g) { return game_rename::chosen(g.app_id, play_data::known_name(g)); })
                   : homebrew_view::Groups();
        klog::debug("homebrew", "{} homebrew title(s), {} name(s)", made.into.size(), made.by_name.size());
    }
    return made;
}

play_data::Key owner(uint64_t id, const std::string& name)
{
    for (const uint64_t title : titles_of(id, name)) {
        const std::string account = play_owners::of(owners(), title);
        if (account.empty()) continue;
        for (const PlayAccount& a : play_data::accounts())
            if (play_data::key_of(&a) == account) return account;
        klog::verbose("homebrew", "{}: its account is gone from the console", title_id::text(title));
    }
    return "";
}

void settle()
{
    play_owners::Owners& o = owners();
    if (o.by_title.empty()) return;
    std::set<std::string> accounts;
    for (const PlayAccount& a : play_data::accounts()) accounts.insert(play_data::key_of(&a));
    const size_t gone = play_owners::keep_accounts(o, accounts);
    std::set<uint64_t> shown;
    for (const auto& [title, account] : o.by_title) shown.insert(groups().shown_as(title));
    size_t alike = 0;
    for (const uint64_t id : shown) alike += play_owners::give_alike(o, groups().members(id));
    if (!gone && !alike) return;
    klog::info("homebrew", "{} homebrew title(s) of a deleted account given to nobody, {} given with the others of their name", gone, alike);
    save_owners(o);
}

std::string owners_text(const std::string& today)
{
    settle();
    play_owners::Owners& o = owners();
    if (o.by_title.empty()) return "";
    if (play_owners::note_since(o, today)) {
        klog::info("homebrew", "homebrews count in their account's published days from {}", today);
        save_owners(o);
    }
    return play_owners::text(o);
}

std::string published_since()
{
    return play_owners::since(owners());
}

const std::map<uint64_t, play_data::Key>& given()
{
    return owners().by_title;
}

std::set<uint64_t> owned(const play_data::Key& account)
{
    std::set<uint64_t> out;
    if (account.empty() || owners().by_title.empty()) return out;
    const auto all = play_data::latest("");
    for (uint32_t i = 0; all && i < all->count; i++)
        if (owner(all->games[i].app_id) == account) out.insert(all->games[i].app_id);
    return out;
}

activity_history::Homebrews for_history(const play_data::Key& account)
{
    activity_history::Homebrews h;
    for (const uint64_t id : owned(account)) h.owned.insert(lower(title_id::text(id)));
    // A title the console forgot is in the archive alone: given by its ID, or
    // by the name of a homebrew it was one of.
    if (!account.empty())
        for (const auto& [id, who] : owners().by_title)
            if (who == account && owner(id) == account) h.owned.insert(lower(title_id::text(id)));
    h.shown_as = [known = groups()](const std::string& text, const std::string& name) {
        const uint64_t id = number::parse<uint64_t>(text, 16).value_or(0);
        if (known.into.count(id)) return lower(title_id::text(known.shown_as(id)));
        if (sync_title_kind_of_id(id) == SyncTitle_Homebrew) {
            const auto it = known.by_name.find(homebrew_view::same_name(name));
            if (it != known.by_name.end()) return lower(title_id::text(it->second));
        }
        return text;
    };
    return h;
}

unsigned version()
{
    return s_version + game_rename::version();
}

void reload()
{
    klog::debug("homebrew", "owners to be read again");
    s_owners = {};
    s_loaded = false;
    s_version++;
}

std::vector<Item> list()
{
    std::vector<Item> out;
    if (play_data::accounts().size() < 2) return out;
    const auto all = play_data::shown("");
    if (!all) return out;
    const std::set<uint64_t> with_account = titles_with_account();
    for (uint32_t i = 0; i < all->count; i++) {
        const GameStat& g = all->games[i];
        const play_data::Key who = owner(g.app_id);
        if (who.empty() && (!is_homebrew(g) || with_account.count(g.app_id))) continue;
        if (!g.total_s && !g.month_s && who.empty()) continue;
        out.push_back({ g, who });
    }
    std::stable_sort(out.begin(), out.end(), [](const Item& a, const Item& b) { return a.stat.total_s > b.stat.total_s; });
    klog::verbose("homebrew", "{} homebrew(s) listed", out.size());
    return out;
}

size_t without_account()
{
    const auto all = list();
    return (size_t)std::count_if(all.begin(), all.end(), [](const Item& i) { return i.account.empty(); });
}

bool give(uint64_t id, const play_data::Key& account, const std::string& name)
{
    play_owners::Owners& o = owners();
    if (o.newer) {
        klog::warn("homebrew", "{} not given: the file is a newer version's", title_id::text(id));
        ui::notify("playguard/activity/homebrew/err_newer"_i18n);
        return false;
    }
    const play_data::Key before = owner(id, name);
    bool changed = false;
    for (const uint64_t title : titles_of(id, name)) changed |= play_owners::set(o, title, account);
    if (!changed) return true;
    s_version++;
    klog::info("homebrew", "{} given to {} (was {})", title_id::text(id), account.empty() ? "nobody" : "an account",
               before.empty() ? "nobody" : "an account");
    save_owners(o);
    play_data::owners_changed({ before, account });
    return true;
}

namespace
{
// "Nobody in particular", then each account; `now` has the focus.
void pick_account(const std::string& name, const play_data::Key& now, bool with_launch, std::function<void(const play_data::Key&, bool)> on)
{
    std::vector<std::string> labels = { account_name("") };
    std::vector<play_data::Key> keys = { "" };
    int selected = 0;
    for (const PlayAccount& a : play_data::accounts()) {
        keys.push_back(play_data::key_of(&a));
        labels.push_back(account_name(keys.back()));
        if (keys.back() == now) selected = (int)keys.size() - 1;
    }
    if (with_launch) labels.push_back("playguard/forwarders/action_ask_user"_i18n);
    ui::pick(aurore::getStr("playguard/activity/homebrew/who", name), labels, selected, [keys, on](int index) {
        const bool launch = (size_t)index >= keys.size();
        on(launch ? "" : keys[(size_t)index], launch);
    }, !with_launch);
}
}   // namespace

void choose(uint64_t id, const std::string& name, std::function<void()> done)
{
    const play_data::Key now = owner(id, name);
    pick_account(name, now, false, [id, name, now, done](const play_data::Key& account, bool) {
        if (account == now) return;
        if (!pin_lock::confirm()) {
            klog::info("homebrew", "{} not given: no PIN", title_id::text(id));
            ui::refuse(pin_lock::refusal_text());
            return;
        }
        if (give(id, account, name) && done) done();
    });
}

void ask_for_new(const std::string& name, std::function<void(const play_data::Key&, bool)> on)
{
    const play_data::Key known = owner(0, name);
    if (play_data::accounts().size() < 2 || !known.empty() || owners().newer) {
        klog::debug("homebrew", "who plays the new forwarder: not asked ({})", known.empty() ? "nobody" : "known by its name");
        on(known, false);
        return;
    }
    pick_account(name, "", true, std::move(on));
}

std::string account_name(const play_data::Key& account)
{
    if (account.empty()) return "playguard/activity/homebrew/nobody"_i18n;
    for (const PlayAccount& a : play_data::accounts())
        if (play_data::key_of(&a) == account && a.nickname[0]) return a.nickname;
    return "?";
}

}   // namespace homebrews

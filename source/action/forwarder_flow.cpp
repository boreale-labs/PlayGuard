// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/forwarder_flow.hpp"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <ctime>
#include <sys/stat.h>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <aurore.hpp>

#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/cadran_modal.hpp>
#include <aurore/cadran/util/text.hpp>

#include "action/hbmenu_lock.hpp"
#include "action/history_flow.hpp"
#include "action/homebrews.hpp"
#include "action/pin_lock.hpp"
#include "action/sigpatch_flow.hpp"
#include "action/forwarders_logic.hpp"
#include "app.hpp"
#include "kit_text.hpp"
#include "core/forwarder.h"
#include "core/forwarder_pack.h"
#include "core/pctl_ops.h"
#include "ui/play_ui.hpp"
#include "core/gate.h"
#include "util/forwarder_gate.hpp"
#include "util/forwarder_icon.hpp"
#include "util/forwarder_library.hpp"
#include "util/forwarders.hpp"
#include "util/config.hpp"
#include "action/game_icons.hpp"
#include "util/nro.hpp"
#include "util/patches.hpp"
#include "util/paths.hpp"
#include "util/sha256.hpp"
#ifndef __SWITCH__
#include "core/sim_env.h"
#include "sim/sim_homebrew.hpp"
#endif

#include "action/forwarder_flow_shared.hpp"

using namespace aurore::literals;

namespace forwarder_flow
{

using namespace detail;

namespace
{
// The reading made at start-up (main thread only), until released.
struct Prefetched
{
    std::vector<ForwarderRecord> records;
    Result rc = 0;
    forwarders_logic::Build build;
    std::map<std::string, bool> on_card;   // the .nro files of the forwarders made: there or not
    std::string pause;                     // the gate's pause file
};
std::shared_ptr<Prefetched> s_prefetched;

// What this build makes a forwarder with, for the forwarders `made`: nothing
// read when there is none, nor the gate when none is protected.
forwarders_logic::Build build_for(const std::vector<forwarders::Made>& made)
{
    forwarders_logic::Build b;
    if (made.empty()) return b;
    b.loader = loader_id();
    if (b.loader.empty()) return b;
    // PlayGuard's drawings the forwarders made use: the library's, its own icon.
    const std::string own = self_nro();
    b.self = own;
    for (const forwarders::Made& m : made) {
        const std::string key = forwarders_logic::art_key(m.icon, m.nro == own);
        if (!key.empty() && !b.art.contains(key)) b.art[key] = art_id(key);
    }
    if (std::ranges::none_of(made, &forwarders::Made::pin)) return b;
    const Gate gate = gate_nro();
    b.gate = gate.path;
    b.pinned = gate.pinned;
    b.badge = badge_id();
    return b;
}
}   // namespace

void prefetch_home_menu(std::function<void()> done)
{
#ifndef __SWITCH__
    sim_homebrew::seed(paths::sd_root());   // the simulated HOME menu is made there, as rows() does
#endif
    ui::in_background("HOME menu", [done]() {
        auto read = std::make_shared<Prefetched>();
        read->records.resize(FORWARDER_MAX);
        u32 count = 0;
        read->rc = forwarder_list(read->records.data(), FORWARDER_MAX, &count);
        read->records.resize(count);
        if (ui::quitting()) return;
        // Here and not on the main thread, which would wait for the gate: over
        // half a second on a console's SD card.
        const auto start = std::chrono::steady_clock::now();
        const std::vector<forwarders::Made> made = forwarders::list();
        read->build = build_for(made);
        aurore::Logger::debug("forwarders: loader, gate and badge known in {:.1f} ms, off the main thread",
                              std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
        for (const forwarders::Made& m : made) read->on_card.try_emplace(m.nro, nro_exists(m.nro));
        read->pause = read_pause();
        const std::shared_ptr<GateLog> log = read_gate_log();
        if (ui::quitting()) return;
        aurore::sync([read, log, done]() {
            s_prefetched = read;
            keep_gate_log(log);
            done();
        });
    });
}

void release_home_menu()
{
    s_prefetched.reset();
    keep_gate_log(nullptr);
}

std::vector<forwarders_logic::Row> rows()
{
#ifndef __SWITCH__
    sim_homebrew::seed(paths::sd_root());   // PlayGuard's own .nro among them
#endif
    std::vector<ForwarderRecord> records(FORWARDER_MAX);
    u32 count = 0;
    Result rc = 0;
    if (s_prefetched) {
        records = s_prefetched->records;
        count   = (u32)records.size();
        rc      = s_prefetched->rc;
        records.resize(FORWARDER_MAX);
    } else {
        rc = forwarder_list(records.data(), FORWARDER_MAX, &count);
    }
    if (R_FAILED(rc)) aurore::Logger::warning("forwarders: HOME menu not read ({})", ui::rc_text(rc, false));
    std::vector<forwarders_logic::Installed> installed;
    for (u32 i = 0; i < count; i++)
        installed.push_back({ records[i].id, records[i].name, records[i].author, records[i].version });
    std::vector<forwarders_logic::Row> out = forwarders_logic::merge(forwarders::list(), installed, [](const std::string& nro) {
        if (s_prefetched)
            if (const auto it = s_prefetched->on_card.find(nro); it != s_prefetched->on_card.end()) return it->second;
        return nro_exists(nro);
    }, self_nro());
    // Paused after refusals (the gate's file), until a time still to come.
    const std::string pause = s_prefetched ? s_prefetched->pause : read_pause();
    const uint64_t now = (uint64_t)std::time(nullptr);
    for (auto& r : out) {
        uint64_t until = 0;
        if (r.pin && gate_pause_find(pause.data(), pause.size(), r.nro.c_str(), nullptr, &until) && until > now)
            r.paused_until = until;
    }
    return out;
}

std::vector<std::string> homebrew()
{
#ifndef __SWITCH__
    sim_homebrew::seed(paths::sd_root());
#endif
    return nro::find(paths::sd_root());
}

std::string self_nro()
{
    const std::string self = app::self_path();
#ifdef __SWITCH__
    return nro::sdmc_path(self);
#else
    return nro::sdmc_path(self.empty() ? std::string("/switch/boreale/playguard.nro") : self);
#endif
}

bool loader_present()
{
#ifdef __SWITCH__
    return paths::file_exists(AURORE_ASSET("forwarder/main")) && paths::file_exists(AURORE_ASSET("forwarder/main.npdm"));
#else
    return true;
#endif
}

// Both read once per run, by whichever thread asks first (start-up's task, or
// a screen opened before it is over).
std::string loader_id()
{
#ifdef __SWITCH__
    static const std::string id = []() -> std::string {
        std::string main, npdm;
        if (!paths::read_file(AURORE_ASSET("forwarder/main"), main) || !paths::read_file(AURORE_ASSET("forwarder/main.npdm"), npdm))
            return "";
        Sha256 hash;
        hash.update(main);
        hash.update(npdm);
        // How forwarder_pack patches the NPDM, which the files above do
        // not show: raised when that changes, so the forwarders made
        // before are offered to be made again. 2: ForceDebug in the
        // ACID too, without which Atmosphère 1.8.0+ refused to start them.
        constexpr std::string_view PACK_REVISION = "pack 2";
        hash.update(PACK_REVISION);
        return hash.hex().substr(0, 16);
    }();
    return id;
#else
    // PLAYGUARD_SIM_GATE_MS: a build that carries its loader, as a console's does.
    return sim_env("PLAYGUARD_SIM_GATE_MS") ? "51a10adeb51a10ad" : "";
#endif
}

namespace
{
// 16 hex digits of the SHA-256 of one of the app's pictures ("img/…"), read
// once for the run; "" when it cannot be read.
std::string asset_id(const std::string& asset)
{
    static std::map<std::string, std::string> known;
    static std::mutex                         lock;   // start-up's task asks too
    const std::lock_guard<std::mutex>         held(lock);
    const auto                                it = known.find(asset);
    if (it != known.end()) return it->second;
    std::string bytes, id;
    if (paths::read_file(std::string(AURORE_ASSET("")) + asset, bytes)) {
        Sha256 hash;
        hash.update(bytes);
        id = hash.hex().substr(0, 16);
    } else
        aurore::Logger::warning("forwarders: {} unreadable, what is made from it is not told apart", asset);
    return known[asset] = id;
}
}   // namespace

std::string badge_style()
{
    return config::get().forwarder_badge;
}

std::string badge_id()
{
    return asset_id(forwarder_library::badge_asset(badge_style()));
}

std::string badge_label(const std::string& style)
{
    return style == forwarder_library::BADGE_FRAME_STYLE ? "playguard/forwarders/badge_frame"_i18n
                                                         : "playguard/forwarders/badge_hill"_i18n;
}

void set_badge_style(const std::string& style, std::function<void(bool)> done)
{
    // How it looks, not who may start what: no PIN asked, nothing made again here.
    if (ui::refuse_read_only() || style == badge_style()) {
        if (done) done(false);
        return;
    }
    aurore::Logger::info("forwarders: badge style '{}' -> '{}'", badge_style(), style);
    config::get().forwarder_badge = style == forwarder_library::BADGE_FRAME_STYLE ? forwarder_library::BADGE_FRAME_STYLE
                                                                                  : forwarder_library::BADGE_HILL_STYLE;
    ui::save_config();
    // What start-up worked out was for the other style.
    if (s_prefetched && !s_prefetched->build.badge.empty()) s_prefetched->build.badge = badge_id();
    const size_t stale = to_refresh().size();
    aurore::Logger::debug("forwarders: {} protected forwarder(s) carry the other badge", stale);
    ui::notify(stale ? aurore::getStr("playguard/forwarders/badge_set_stale", badge_label(badge_style()), (int)stale)
                     : aurore::getStr("playguard/forwarders/badge_set", badge_label(badge_style())),
               ui::Toast::Done);
    hbmenu_lock::forwarder_notices();   // the bell offers to make them again
    if (done) done(true);
}

std::string art_id(const std::string& key)
{
    if (key.empty()) return "";
    if (key == forwarders_logic::ART_SELF) return asset_id("img/home_icon.jpg");
    const std::string id = forwarder_library::id_of(key);
    return id.empty() ? "" : asset_id(forwarder_library::asset_of(id));
}

namespace
{
// The question before a forwarder is made, with what the HOME menu will
// show: its icon, its name, its publisher.
void confirm_preview(const std::vector<uint8_t>& icon, const std::string& name, const std::string& author,
                     const std::string& body, std::function<void()> yes, std::function<void()> no)
{
    namespace kit = cadran::kit;
    auto* box = new aurore::Box(aurore::Axis::COLUMN);
    box->setAlignItems(aurore::AlignItems::STRETCH);
    box->setPadding(28, 36, 22, 36);
    auto* tile = new aurore::Box(aurore::Axis::ROW);
    tile->setAlignItems(aurore::AlignItems::CENTER);
    tile->setThemeColor("backgroundColor", "cadran/surf2");
    tile->setCornerRadius(18);
    tile->setPadding(14, 18, 14, 14);
    if (!icon.empty()) {
        auto* image = new aurore::Image();
        image->setWidth(96);
        image->setHeight(96);
        image->setCornerRadius(14);
        image->setScalingType(aurore::ImageScalingType::FIT);
        image->setImageFromMem(const_cast<unsigned char*>(icon.data()), (int)icon.size());
        image->setMarginRight(18);
        image->setShrink(0);
        tile->addView(image);
    }
    auto* words = new aurore::Box(aurore::Axis::COLUMN);
    words->setGrow(1.0f);
    words->setWidth(0);
    words->addView(kit::label(name, 22, "cadran/text"));
    if (!author.empty()) words->addView(kit::label(author, 16, "cadran/text3"));
    aurore::Label* as = kit::label("playguard/forwarders/preview_note"_i18n, 14, "cadran/text3");
    as->setMarginTop(6);
    words->addView(as);
    tile->addView(words);
    box->addView(tile);
    aurore::Label* text = kit::label(body, 18, "cadran/text2");
    text->setMarginTop(16);
    box->addView(text);
    auto* dialog = ui::box_dialog(box);
    dialog->addButton("hints/cancel"_i18n, [no]() { if (no) no(); });
    dialog->addButton("playguard/forwarders/add"_i18n, [yes]() { if (yes) yes(); });
    ui::on_cancel(dialog, no);
    cadran::style_dialog(dialog, cadran::Emphasis::PRIMARY);
    dialog->open();
}
}   // namespace

std::string patches_problem()
{
    const patches::Report& report = ui::patch_report();
    switch (forwarders_logic::patches_state(report)) {
        case forwarders_logic::Patches::Ready:
            // sigpatch files beside sys-patch: a cause GBAtemp gives of
            // forwarders that do not start (patches::mixed).
            return patches::mixed(report) ? aurore::getStr("playguard/forwarders/patches_mixed", text::join(report.files, ", "))
                                          : "";
        case forwarders_logic::Patches::Unknown: return "playguard/forwarders/patches_unknown"_i18n;
        case forwarders_logic::Patches::Incomplete:
            return aurore::getStr("playguard/forwarders/patches_incomplete",
                                report.log_version.empty() ? std::string("?") : report.log_version,
                                forwarders_logic::patch_gaps(report));
        case forwarders_logic::Patches::Missing: break;
    }
    return "playguard/forwarders/patches_missing"_i18n;
}

void create_checked(const std::string& sd_path, std::function<void(bool)> done, bool pin);
void create_self_checked(std::function<void(bool)> done);

namespace
{
// Before a forwarder is made: said when it would not start (its patches),
// with the choice to make it anyway (it starts once they are in place).
// `go` makes it; `done(false)` when the user stops there.
void patches_first(std::function<void()> go, std::function<void(bool)> done)
{
    const std::string problem = patches_problem();
    if (problem.empty()) return go();
    std::vector<ui::Choice> choices;
    if (sigpatch_flow::offered())
        // Set aside first: the forwarder is made after the restart, not now.
        choices.emplace_back("playguard/sigpatch/set_aside"_i18n, [done]() {
            sigpatch_flow::set_aside([done](bool) {
                if (done) done(false);
            });
        }, "folder");
    choices.emplace_back("playguard/forwarders/patches_anyway"_i18n, go, "plus");
    choices.emplace_back("hints/cancel"_i18n, [done]() {
        if (done) done(false);
    });
    ui::pick_actions("playguard/forwarders/patches_title"_i18n, choices, problem);
}
}   // namespace

void create(const std::string& sd_path, std::function<void(bool)> done, bool pin)
{
    // A 32-bit .nro is refused first: the patches' warning, the name and the
    // confirmation would only lead to it.
    {
        const std::string sdmc = nro::sd_path(sd_path).empty() ? nro::sdmc_path(sd_path) : sd_path;
        const std::string shown = nro::sd_path(sdmc);
        nro::Info probe;
        if (!shown.empty() && nro::read(on_sd(shown), probe) && probe.arch32) {
            aurore::Logger::warning("forwarders: {} is a 32-bit program: refused before anything is asked", shown);
            ui::error("playguard/forwarders/add_err"_i18n, aurore::getStr("playguard/forwarders/nro_32bit", shown));
            if (done) done(false);
            return;
        }
    }
    patches_first([sd_path, done, pin]() { create_checked(sd_path, done, pin); }, done);
}

void create_checked(const std::string& sd_path, std::function<void(bool)> done, bool pin)
{
    nro::Info info;
    std::string error;
    const std::string sdmc = nro::sd_path(sd_path).empty() ? nro::sdmc_path(sd_path) : sd_path;
    if (!assets_of(sdmc, false, info, error)) {
        ui::error("playguard/forwarders/add_err"_i18n, error);
        if (done) done(false);
        return;
    }
    // Protected: a PIN on the console to ask for.
    u32 pin_length = 0;
    if (pin && R_SUCCEEDED(pctl_lock_state(&pin_length, nullptr)) && pin_length == 0) {
        ui::info("playguard/forwarders/pin_no_pin"_i18n);
        if (done) done(false);
        return;
    }
    const std::string shown = nro::sd_path(sdmc);
    const std::string initial = forwarders_logic::default_name(info.name, shown);
    const std::string author = forwarders::clean_text(info.author, forwarders::MAX_AUTHOR);
    const std::vector<uint8_t> icon = info.icon;
    ui::prompt_text("playguard/forwarders/name"_i18n, initial, (int)forwarders::MAX_NAME,
                    [sdmc, shown, author, icon, pin, done](std::string typed) {
        const std::string name = forwarders::clean_text(typed, forwarders::MAX_NAME);
        if (name.empty()) {
            if (done) done(false);
            return;
        }
        const auto confirm = [icon, name, author, shown, sdmc, pin, done](const play_data::Key& account, bool at_launch) {
            std::string body = aurore::getStr("playguard/forwarders/confirm_add", name, shown);
            if (pin) body += "\n\n" + aurore::getStr("playguard/forwarders/pin_confirm", name);
            // Whose play time it is, in the Activity.
            const std::string who = at_launch ? "playguard/forwarders/option_ask_user"_i18n
                                  : account.empty() ? std::string() : homebrews::account_name(account);
            if (!who.empty()) body += "\n\n" + "playguard/activity/homebrew/played_by"_i18n + " · " + who;
            confirm_preview(icon, name, author, body,
                            [sdmc, name, author, pin, account, at_launch, done]() {
                                forwarders::Made m;
                                m.nro = sdmc;
                                m.argv = argv_of(sdmc);
                                m.name = name;
                                m.author = author;
                                m.pin = pin;
                                m.ask_user = at_launch;
                                How how;
                                if (pin) how = { .kind = "protect_forwarder",
                                                 .done_text = aurore::getStr("playguard/forwarders/pin_added", name) };
                                install(m, false, how, [m, account, name, done](bool ok) {
                                    if (ok && !account.empty())
                                        homebrews::give(forwarder_id(m.nro.c_str(), m.argv.c_str()), account, name);
                                    if (done) done(ok);
                                });
                            },
                            [done]() {
                                if (done) done(false);
                            });
        };
        // A menu made protected (protect_a_menu) is a step on the way to a
        // lock: nothing more is asked there.
        aurore::sync([name, pin, confirm]() {
            if (pin) confirm("", false);
            else homebrews::ask_for_new(name, confirm);
        });
    });
}

std::string menu_nro()
{
    std::string sphaira, hbmenu;
    for (const std::string& p : homebrew()) {
        const std::string sdmc = nro::sdmc_path(p);
        const std::string name = text::lower_ascii(forwarders_logic::file_title(sdmc));
        if (name == "sphaira" && sphaira.empty()) sphaira = p;
        if (name == "hbmenu" && hbmenu.empty()) hbmenu = p;
    }
    if (hbmenu.empty() && paths::file_exists(on_sd("/hbmenu.nro"))) hbmenu = "/hbmenu.nro";
    return sphaira.empty() ? hbmenu : sphaira;
}

void protect_a_menu(std::function<void(bool)> done)
{
    // One made here already: its PIN.
    for (const auto& r : rows())
        if (forwarders_logic::is_menu(r.nro) && !r.pin && r.state == forwarders_logic::State::Ready) return set_pin(r, true, done);
    const std::string path = menu_nro();
    if (path.empty()) {
        ui::notice("home", ui::Check::Warn, "playguard/hbmenu/step_menu"_i18n, "playguard/forwarders/no_menu"_i18n);
        if (done) done(false);
        return;
    }
    create(path, done, true);
}

void put_back(const forwarders::Made& m, bool reinstall, std::function<void(bool)> done)
{
    if (reinstall)
        return install(m, m.nro == self_nro(),
                       { .kind = m.pin ? "protect_forwarder" : "add_forwarder",
                         .done_text = aurore::getStr("playguard/forwarders/put_back", m.name) },
                       done);
    std::string err;
    const bool ok = forwarders::save(m, &err);
    write_rules();
    if (ok) ui::notify(aurore::getStr("playguard/forwarders/put_back", m.name), ui::Toast::Done);
    else ui::error("playguard/forwarders/delete_err"_i18n, err);
    if (done) done(ok);
}

void create_self(std::function<void(bool)> done)
{
    patches_first([done]() { create_self_checked(done); }, done);
}

void create_self_checked(std::function<void(bool)> done)
{
    const std::string sdmc = self_nro();
    if (sdmc.empty()) {
        ui::error("playguard/forwarders/add_err"_i18n, "playguard/forwarders/self_unknown"_i18n);
        if (done) done(false);
        return;
    }
    ui::confirm(aurore::getStr("playguard/forwarders/confirm_self", nro::sd_path(sdmc)), "playguard/forwarders/add"_i18n,
                [sdmc, done]() {
                    forwarders::Made m;
                    m.nro = sdmc;
                    m.argv = argv_of(sdmc);
                    m.name = "PlayGuard";
                    m.author = "JigSawFr";
                    install(m, true, {}, done);
                },
                [done]() {
                    if (done) done(false);
                });
}

void rebuild(const forwarders_logic::Row& row, const std::string& name, const std::string& author,
             std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    m.name = name.empty() ? row.name : name;
    m.author = author.empty() ? row.author : author;
    if (m.nro.empty()) {
        if (done) done(false);
        return;
    }
    install(m, row.self || m.nro == self_nro(), {}, std::move(done));
}

void set_version(const forwarders_logic::Row& row, const std::string& version, std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    if (m.nro.empty()) {
        if (done) done(false);
        return;
    }
    if (m.name.empty()) m.name = row.name;
    if (m.author.empty()) m.author = row.author;
    aurore::Logger::verbose("forwarders: version asked '{}' for {} (HOME menu '{}', remembered '{}')", version, m.nro,
                            row.version, m.version);
    m.version = forwarders::clean_version(version);
    if (m.version != version)
        aurore::Logger::debug("forwarders: version '{}' cleaned to '{}' (printable ASCII, {} at most)", version, m.version,
                              forwarders::MAX_VERSION);
    aurore::Logger::info("forwarders: {} shows version '{}' (the .nro's own when empty)", m.nro, m.version);
    aurore::Logger::debug("forwarders: {} version on the HOME menu was '{}'", m.nro, row.version);
    install(m, row.self || m.nro == self_nro(), {}, std::move(done));
}

void use_own_texts(const forwarders_logic::Row& row, std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    if (m.nro.empty()) {
        if (done) done(false);
        return;
    }
    nro::Info info;
    std::string error;
    if (!assets_of(m.nro, row.self || m.nro == self_nro(), info, error)) {
        aurore::Logger::error("forwarders: {} not read for its own texts ({})", m.nro, error);
        ui::error("playguard/forwarders/add_err"_i18n, error);
        if (done) done(false);
        return;
    }
    const std::string name = forwarders::clean_text(info.name, forwarders::MAX_NAME);
    const std::string author = forwarders::clean_text(info.author, forwarders::MAX_AUTHOR);
    aurore::Logger::debug("forwarders: {} own texts: '{}' by '{}'; now '{}' by '{}', version '{}'", m.nro, name, author,
                          row.name, row.author, m.version);
    if (name.empty() || author.empty())
        aurore::Logger::verbose("forwarders: {} gives no {} of its own: the one shown is kept", m.nro,
                                name.empty() ? "name" : "publisher");
    if (!name.empty()) m.name = name;
    if (!author.empty()) m.author = author;
    m.version.clear();
    aurore::Logger::info("forwarders: {} back to its .nro's own name, publisher and version", m.nro);
    install(m, row.self || m.nro == self_nro(), {}, std::move(done));
}

namespace
{
constexpr const char* NSP_DIR = "/config/boreale/playguard/nsp";

// A file name from a forwarder's name: letters and digits kept, the rest "_".
std::string file_stem(const std::string& name)
{
    std::string out;
    for (const unsigned char c : name) out += (std::isalnum(c) || c == '-' || c == '.') ? (char)c : (c < 0x80 ? '_' : (char)c);
    while (!out.empty() && (out.back() == '.' || out.back() == ' ')) out.pop_back();
    return out.empty() ? "forwarder" : out;
}
}   // namespace

std::string nsp_folder()
{
    return std::string(NSP_DIR).substr(1);
}

void export_nsp(const forwarders_logic::Row& row, std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    if (m.nro.empty()) {
        aurore::Logger::warning("forwarders: {} has no .nro known: no NSP to write", row.name);
        if (done) done(false);
        return;
    }
    if (m.name.empty()) m.name = row.name;
    if (!paths::ensure_dir(on_sd(NSP_DIR))) {
        aurore::Logger::error("forwarders: {} could not be created", on_sd(NSP_DIR));
        ui::error("playguard/forwarders/nsp_err"_i18n, nsp_folder());
        if (done) done(false);
        return;
    }
    const std::string file = std::string(NSP_DIR) + "/" + file_stem(m.name) + " [" + forwarders::hex_id(row.id) + "].nsp";
    aurore::Logger::verbose("forwarders: NSP of {} goes to {}", m.nro, file);
    install(m, row.self || m.nro == self_nro(),
            { .kind = nullptr, .done_text = aurore::getStr("playguard/forwarders/nsp_done", m.name, file.substr(1)),
              .nsp_to = file },
            std::move(done));
}

std::string options_label(const Options& o)
{
    std::string out;
    const auto add = [&out](const std::string& s) { out += (out.empty() ? "" : " · ") + s; };
    if (o.ask_user) add("playguard/forwarders/option_ask_user"_i18n);
    if (!o.screenshots) add("playguard/forwarders/option_no_screenshots"_i18n);
    if (!o.video) add("playguard/forwarders/option_no_video"_i18n);
    return out;
}

void set_options(const forwarders_logic::Row& row, const Options& o, std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    if (m.nro.empty() || ui::refuse_read_only() || !pin_lock::confirm()) {
        if (done) done(false);
        return;
    }
    if (m.name.empty()) m.name = row.name;
    m.ask_user = o.ask_user;
    m.screenshots = o.screenshots;
    m.video = o.video;
    const How how{ .kind = nullptr, .done_text = aurore::getStr("playguard/forwarders/options_set", m.name) };
    install(m, row.self || m.nro == self_nro(), how, [row, o, m, done](bool ok) {
    if (ok) {
        const std::string what = options_label(o);
        // The console logs the user picked from now on: given to nobody, or
        // that play would count twice.
        if (o.ask_user && !homebrews::owner(row.id, m.name).empty()) homebrews::give(row.id, "", m.name);
        history_flow::record_event("forwarder_options", "",
                                   history_label(m.name, m.id) + " · " +
                                       (what.empty() ? "playguard/forwarders/options_default"_i18n : what));
    }
    if (done) done(ok);
    });
}

void set_pin(const forwarders_logic::Row& row, bool on, std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    if (m.nro.empty() || row.self) {
        if (done) done(false);
        return;
    }
    if (!on) {
        const std::string name = row.name;
        guard_way_back(row, "playguard/forwarders/action_pin_off"_i18n, [m, name, done]() mutable {
            // The PIN first, whatever PlayGuard's own lock says: the
            // protection is the parent's to lift.
            if (!pin_lock::confirm()) {
                if (done) done(false);
                return;
            }
            m.pin = false;
            install(m, false,
                    { .kind = "unprotect_forwarder", .done_text = aurore::getStr("playguard/forwarders/pin_removed", name) },
                    done);
        }, [done]() {
            if (done) done(false);
        });
        return;
    }
    // Without a PIN on the console, there is nothing to ask for.
    u32 pin_length = 0;
    if (R_SUCCEEDED(pctl_lock_state(&pin_length, nullptr)) && pin_length == 0) {
        ui::info("playguard/forwarders/pin_no_pin"_i18n);
        if (done) done(false);
        return;
    }
    const std::string name = row.name;
    ui::confirm(aurore::getStr("playguard/forwarders/pin_confirm", name), "playguard/forwarders/action_pin_on"_i18n,
                [m, name, done]() mutable {
                    m.pin = true;
                    install(m, false,
                            { .kind = "protect_forwarder", .done_text = aurore::getStr("playguard/forwarders/pin_added", name) },
                            done);
                },
                [done]() {
                    if (done) done(false);
                });
}

void remove(const forwarders_logic::Row& row, std::function<void(bool)> done)
{
    const forwarders_logic::Row r = row;
    const auto go = [r, done]() {
        // Protected: the PIN first, whatever "Protect PlayGuard with the
        // PIN" says, as lifting its protection asks (set_pin).
        if (r.pin && !pin_lock::confirm()) {
            ui::refuse(pin_lock::refusal_text());
            if (done) done(false);
            return;
        }
        const Result rc = forwarder_remove(r.id);
        if (R_SUCCEEDED(rc)) {
            std::string err;
            if (!forwarders::forget(r.id, &err)) aurore::Logger::warning("forwarders: not forgotten ({})", err);
            history_flow::record_event("remove_forwarder", "", history_label(r.name, r.id));
        }
        ui::notify_result(rc, aurore::getStr("playguard/forwarders/deleted", r.name), "playguard/forwarders/delete_err"_i18n);
        if (done) done(R_SUCCEEDED(rc));
    };
    const auto stop = []() {};   // left as it was: the list too
    // One of the ways back while locked: its own warning stands for the
    // usual question.
    if (forwarders_logic::way_back_guard(rows(), r, hbmenu_lock::locked()) != forwarders_logic::Guard::Allowed) {
        guard_way_back(r, kit_text::str("common/delete"), go, stop);
        return;
    }
    ui::confirm(aurore::getStr("playguard/forwarders/delete_body", r.name), kit_text::str("common/delete"), go, stop, true);
}

void forget(const forwarders_logic::Row& row, std::function<void(bool)> done)
{
    std::string err;
    const bool ok = forwarders::forget(row.id, &err);
    if (ok) ui::notify(aurore::getStr("playguard/forwarders/forgotten", row.name), ui::Toast::Done);
    else ui::error("playguard/forwarders/delete_err"_i18n, err);
    if (done) done(ok);
}

std::vector<forwarders_logic::Row> unprotected()
{
    std::vector<forwarders_logic::Row> out;
    for (const auto& r : made_rows(false))
        if (!r.pin && r.state != forwarders_logic::State::NotInstalled) out.push_back(r);
    return out;
}

void protect_all(std::function<void(bool)> done)
{
    const std::vector<forwarders_logic::Row> todo = unprotected();
    if (todo.empty()) {
        ui::info("playguard/forwarders/all_protected"_i18n);
        if (done) done(false);
        return;
    }
    u32 pin_length = 0;
    if (R_SUCCEEDED(pctl_lock_state(&pin_length, nullptr)) && pin_length == 0) {
        ui::info("playguard/forwarders/pin_no_pin"_i18n);
        if (done) done(false);
        return;
    }
    std::string names;
    for (const auto& r : todo) names += (names.empty() ? "" : ", ") + r.name;
    ui::confirm(aurore::getStr("playguard/forwarders/protect_all_confirm", names), "playguard/forwarders/protect_all"_i18n,
                [todo, done]() {
                    install_many(todo, true, "protect_forwarder", "playguard/forwarders/protected_n", done);
                },
                [done]() {
                    if (done) done(false);
                });
}

std::vector<forwarders_logic::Row> to_refresh()
{
    return to_refresh(rows());
}

namespace
{
// Before forwarders are made again: each one's icon as the HOME menu has it
// and as it will be, with what changes in it; a picture the parent chose
// said kept, and one no longer there said so. The first PREVIEW_ROWS are
// drawn (each reads its .nro), the others counted.
constexpr size_t PREVIEW_ROWS = 4;

aurore::Image* preview_icon(const std::vector<uint8_t>& bytes)
{
    auto* image = new aurore::Image();
    image->setWidth(72);
    image->setHeight(72);
    image->setCornerRadius(12);
    image->setScalingType(aurore::ImageScalingType::FIT);
    image->setShrink(0);
    if (!bytes.empty()) image->setImageFromMem(const_cast<unsigned char*>(bytes.data()), (int)bytes.size());
    return image;
}

void refresh_preview(const std::vector<forwarders_logic::Row>& todo, std::function<void()> yes, std::function<void()> no)
{
    namespace kit = cadran::kit;
    const std::vector<forwarders::Made> all = forwarders::list();
    const forwarders_logic::Build now = s_prefetched ? s_prefetched->build : build_for(all);
    auto* box = new aurore::Box(aurore::Axis::COLUMN);
    box->setAlignItems(aurore::AlignItems::STRETCH);
    box->setPadding(26, 36, 20, 36);
    box->addView(kit::label(aurore::getStr("playguard/forwarders/refresh_title_n", (int)todo.size()), 22, "cadran/text"));
    size_t shown = 0;
    for (const forwarders_logic::Row& r : todo) {
        if (shown == PREVIEW_ROWS) break;
        forwarders::Made m = made_of(r);
        if (m.name.empty()) m.name = r.name;
        const bool self = r.self || m.nro == self_nro();
        nro::Info info;
        std::string error;
        if (!assets_of(m.nro, self, info, error)) continue;   // install says why, when its turn comes
        const Icon after = icon_of(m, info.icon);
        const forwarders_logic::Changes what = forwarders_logic::changes(m, self, now);
        const bool chosen = !m.icon.empty() && !forwarder_library::is_ref(m.icon);
        aurore::Logger::debug("forwarders: preview of {}: loader {}, gate {}, badge {}, drawing {}, picture chosen {}, lost {}", m.nro,
                              what.loader, what.gate, what.badge, what.art, chosen, after.lost);
        auto* tile = new aurore::Box(aurore::Axis::ROW);
        tile->setAlignItems(aurore::AlignItems::CENTER);
        tile->setThemeColor("backgroundColor", "cadran/surf2");
        tile->setCornerRadius(16);
        tile->setPadding(10, 16, 10, 10);
        tile->setMarginTop(10);
        tile->addView(preview_icon(game_icons::own_bytes(r.id)));
        aurore::Label* arrow = kit::label("→", 24, "cadran/text3");
        arrow->setMargins(0, 10, 0, 10);
        arrow->setShrink(0);
        tile->addView(arrow);
        aurore::Image* next = preview_icon(after.jpeg);
        next->setMarginRight(16);
        tile->addView(next);
        auto* words = new aurore::Box(aurore::Axis::COLUMN);
        words->setGrow(1.0f);
        words->setWidth(0);
        words->addView(kit::label(r.name, 20, "cadran/text"));
        const std::string note = after.lost     ? "playguard/forwarders/refresh_lost"_i18n
                                 : what.art     ? (what.badge ? "playguard/forwarders/refresh_art_badge"_i18n
                                                              : "playguard/forwarders/refresh_art"_i18n)
                                 : what.badge   ? (chosen ? "playguard/forwarders/refresh_badge_kept"_i18n
                                                          : "playguard/forwarders/refresh_badge"_i18n)
                                 : chosen       ? "playguard/forwarders/refresh_kept"_i18n
                                                : "playguard/forwarders/refresh_same"_i18n;
        words->addView(kit::label(note, 15, after.lost ? "cadran/amber" : "cadran/text3"));
        tile->addView(words);
        box->addView(tile);
        shown++;
    }
    if (todo.size() > shown) {
        std::string names;
        for (size_t i = shown; i < todo.size(); i++) names += (names.empty() ? "" : ", ") + todo[i].name;
        aurore::Label* more = kit::label(aurore::getStr("playguard/forwarders/refresh_more", names), 15, "cadran/text3");
        more->setMarginTop(10);
        box->addView(more);
    }
    aurore::Label* text = kit::label("playguard/forwarders/refresh_keeps"_i18n, 17, "cadran/text2");
    text->setMarginTop(14);
    box->addView(text);
    auto* dialog = ui::box_dialog(box);
    dialog->addButton("hints/cancel"_i18n, [no]() { if (no) no(); });
    dialog->addButton("playguard/forwarders/remake"_i18n, [yes]() { if (yes) yes(); });
    ui::on_cancel(dialog, no);
    cadran::style_dialog(dialog, cadran::Emphasis::PRIMARY);
    dialog->open();
}
}   // namespace

std::vector<forwarders_logic::Row> to_refresh(const std::vector<forwarders_logic::Row>& rows)
{
    const std::vector<forwarders::Made> made = forwarders::list();
    return forwarders_logic::to_refresh(rows, made, s_prefetched ? s_prefetched->build : build_for(made));
}

void refresh(std::function<void(bool)> done)
{
    const std::vector<forwarders_logic::Row> todo = to_refresh();
    if (todo.empty()) {
        if (done) done(false);
        return;
    }
    patches_first([todo, done]() {
        refresh_preview(todo,
                        [todo, done]() { install_many(todo, false, "add_forwarder", "playguard/forwarders/reinstalled_n", done); },
                        [done]() {
                            if (done) done(false);
                        });
    }, done);
}

void set_label(const forwarders_logic::Row& row, bool on, std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    if (m.nro.empty() || row.self) {
        if (done) done(false);
        return;
    }
    if (m.name.empty()) m.name = row.name;
    aurore::Logger::info("forwarders: name on the icon of {} {}", m.nro, on ? "on" : "off");
    m.label = on;
    install(m, false,
            { .done_text = aurore::getStr(on ? "playguard/forwarders/label_on" : "playguard/forwarders/label_off", row.name) },
            std::move(done));
}

void reinstall_all(std::function<void(bool)> done)
{
    const std::vector<forwarders_logic::Row> todo = made_rows(true);
    if (todo.empty()) {
        if (done) done(false);
        return;
    }
    patches_first([todo, done]() {
        ui::confirm(aurore::getStr("playguard/forwarders/reinstall_all_confirm", (int)todo.size()),
                    "playguard/forwarders/reinstall_all"_i18n,
                    [todo, done]() { install_many(todo, false, "add_forwarder", "playguard/forwarders/reinstalled_n", done); },
                    [done]() {
                        if (done) done(false);
                    });
    }, done);
}

void set_icon(const forwarders_logic::Row& row, const std::string& shot, int x, std::function<void(bool)> done)
{
    forwarders::Made m = made_of(row);
    if (m.nro.empty()) {
        if (done) done(false);
        return;
    }
    aurore::Logger::info("forwarders: icon of {} set to '{}' (square at {})", m.nro, shot.empty() ? "the .nro's own" : shot, x);
    m.icon = shot;
    m.icon_x = shot.empty() ? forwarders::ICON_X_MIDDLE : std::clamp(x, 0, 100);
    install(m, row.self || m.nro == self_nro(), { .done_text = aurore::getStr("playguard/forwarders/icon_set", row.name) },
            std::move(done));
}

std::vector<forwarders::Made> missing_from(const std::vector<forwarders::Made>& made)
{
    std::vector<forwarders::Made> out;
    const std::vector<forwarders_logic::Row> now = rows();
    for (const forwarders::Made& m : made) {
        bool there = false;
        for (const auto& r : now) there = there || (r.id == m.id && r.state != forwarders_logic::State::NotInstalled);
        if (!there && !m.nro.empty()) out.push_back(m);
    }
    return out;
}

void put_back_all(const std::vector<forwarders::Made>& made, std::function<void(bool)> done)
{
    if (ui::refuse_read_only()) {
        if (done) done(false);
        return;
    }
    std::vector<Job> jobs;
    for (const forwarders::Made& m : made)
        jobs.push_back({ m, m.nro == self_nro(), m.pin ? "protect_forwarder" : "add_forwarder" });
    install_batch(std::move(jobs), [done](int ok, int) {
        if (ok > 0) ui::notify(aurore::getStr("playguard/forwarders/reinstalled_n", ok), ui::Toast::Done);
        if (done) done(ok > 0);
    });
}

std::vector<std::string> album_shots()
{
    std::vector<std::string> found;
    // The album's folders: year, month, day; a JPEG per screenshot.
    std::function<void(const std::string&, int)> walk = [&found, &walk](const std::string& dir, int depth) {
        for (const std::string& name : paths::list_dirs(dir)) {
            if (depth < 3) walk(dir + "/" + name, depth + 1);
        }
        if (depth == 3)
            for (const std::string& f : paths::list_files(dir, ".jpg")) found.push_back(dir + "/" + f);
    };
    walk(on_sd("/Nintendo/Album"), 0);
    // As "sdmc:/…", the newest first.
    std::vector<std::string> out;
    for (const std::string& p : forwarders_logic::newest_shots(found, 30)) {
        const std::string root = paths::sd_root() == "/" ? "" : paths::sd_root();
        out.push_back(nro::sdmc_path(root.empty() ? p : p.substr(root.size())));
    }
    return out;
}

namespace
{
constexpr const char* ICONS_DIR = "/config/boreale/playguard/icons";
}   // namespace

std::string icon_files_folder()
{
    return std::string(ICONS_DIR).substr(1);
}

IconFilesFound icon_files(const std::vector<std::string>& first)
{
    IconFilesFound out;
    const std::string dir = on_sd(ICONS_DIR);
    if (!paths::ensure_dir(dir)) {
        aurore::Logger::warning("forwarders: icons folder {} cannot be made (errno {})", dir, errno);
        return out;
    }
    std::vector<forwarders_logic::IconFile> files;
    // "" lists everything the folder holds: the logic keeps the pictures and
    // counts the rest; folders and the dot entries are left out here.
    for (const std::string& name : paths::list_files(dir, "")) {
        struct stat st;
        if (name == "." || name == ".." || stat((dir + "/" + name).c_str(), &st) != 0 || !S_ISREG(st.st_mode)) continue;
        files.push_back({ name, (uint64_t)st.st_size });
        aurore::Logger::verbose("forwarders: icons folder: {} ({} bytes)", name, (uint64_t)st.st_size);
    }
    out.counted = forwarders_logic::usable_icon_files(files, first);
    for (const std::string& name : out.counted.usable) out.paths.push_back(nro::sdmc_path(std::string(ICONS_DIR) + "/" + name));
    aurore::Logger::debug("forwarders: icons folder {}: {} files, {} usable, {} left out (kind {}, big {}, empty {}, beyond {})",
                          dir, files.size(), out.paths.size(), out.counted.skipped(), out.counted.wrong_kind, out.counted.too_big,
                          out.counted.empty, out.counted.beyond);
    if (out.counted.skipped() > 0)
        aurore::Logger::info("forwarders: icons folder: {} file(s) not used (JPEG or PNG up to {} MB only, {} at most)",
                             out.counted.skipped(), forwarders_logic::ICON_FILE_MAX_BYTES >> 20, forwarders_logic::ICON_FILES_MAX);
    return out;
}

std::vector<uint8_t> shot_bytes(const std::string& shot)
{
    std::string bytes;
    const std::string p = nro::sd_path(shot);
    if (p.empty() || !paths::read_file(on_sd(p), bytes)) return {};
    return std::vector<uint8_t>(bytes.begin(), bytes.end());
}

std::vector<uint8_t> own_icon(const forwarders_logic::Row& row)
{
    nro::Info info;
    std::string error;
    if (!assets_of(row.nro, row.self, info, error)) return {};
    return info.icon;
}

}   // namespace forwarder_flow

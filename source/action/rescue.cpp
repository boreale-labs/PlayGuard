// rescue — app side (see rescue.hpp).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/rescue.hpp"

#include <aurore.hpp>
#include <cstdio>
#include <cstring>
#include <sys/stat.h>

#include "action/data_notice.hpp"
#include "action/history_flow.hpp"
#include "action/component_logic.hpp"
#include "action/bundled_modules.hpp"
#include "core/led.h"
#include "core/platform.h"
#include "util/modules.hpp"
#include "util/pctl_ops_c.hpp"
#include "util/paths.hpp"

using namespace aurore::literals;

namespace rescue
{

namespace
{
std::string report_path()
{
    return paths::data_dir() + "/" + RESCUE_REPORT_NAME;
}

std::string nonce_path()
{
    return paths::data_dir() + "/" + RESCUE_NONCE_NAME;
}

// The challenge on the card, when there is one that reads well.
bool read_nonce(uint8_t out[RESCUE_NONCE_SIZE])
{
    std::string text;
    return paths::read_file(nonce_path(), text) && rescue_nonce_parse(text.c_str(), text.size(), out);
}

// A new challenge for the sysmodule's next report. Should it not be
// written, a report answers the old one, or none (logged).
void new_nonce()
{
    uint8_t nonce[RESCUE_NONCE_SIZE];
    char text[2 * RESCUE_NONCE_SIZE + 2];
    std::string error = "no random bytes";
    if (platform_random(nonce, sizeof(nonce)) && rescue_nonce_format(nonce, text, sizeof(text)) &&
        paths::ensure_dir(paths::data_dir()) && paths::atomic_write(nonce_path(), text, &error))
        return;
    aurore::Logger::warning("rescue: {} could not be written: {}", RESCUE_NONCE_NAME, error);
}

// Whether `proof` is the sysmodule's for `report`: its MAC made again with
// the stored PIN and the console's secret (rescue_proof_mac).
bool proven(const RescueReport& report, const RescueProof& proof)
{
    if (!proof.present) return false;
    char msg[256];
    const size_t n = rescue_mac_message(&report, proof.nonce, msg, sizeof(msg));
    uint8_t mac[RESCUE_MAC_SIZE];
    const Result rc = n ? pctl_pin_hmac(msg, n, mac) : NXM_RC_INVALID_ARGUMENT;
    const bool ok = R_SUCCEEDED(rc) && rescue_mac_equal(mac, proof.mac);
    if (R_FAILED(rc)) aurore::Logger::warning("rescue: the proof could not be checked (rc=0x{:08X})", (unsigned)rc);
    return ok;
}

const modules::Module& module()
{
    return modules::get(modules::Id::Rescue);
}

std::string restart_path()
{
    std::string path = paths::sd_root();
    if (path.empty() || path.back() != '/') path += '/';
    return path + RESCUE_RESTART_PATH;
}

// The value of `key` in a version.txt's lines, "" without one.
std::string note_value(const std::string& text, const std::string& key)
{
    const std::string lines = "\n" + text, head = "\n" + key + "=";
    const size_t      at = lines.find(head);
    if (at == std::string::npos) return "";
    const size_t from = at + head.size();
    return lines.substr(from, lines.find_first_of("\r\n", from) - from);
}
}   // namespace

component::Component component()
{
    component::Component c;
    c.id = "rescue";
    c.repo = "boreale-labs/PlayGuard";
    c.workflow = "build.yml";
    c.artifact_head = "playguard";
    c.artifact_tail = "rescue";
    c.file = "playguard-rescue.nsp";
    c.manifest = "playguard-rescue.json";
    c.format = component::Format::Nsp;
    c.max_size = 4 * 1024 * 1024;
    c.contract = RESCUE_PROOF_FORMAT;   // another format's proof is never believed (confirmed())
    // Numbered on its own (sysmodule/rescue/version.json): a new PlayGuard with
    // the same module asks for no update. Copies from before carry PlayGuard's
    // numbers, which it takes over from.
    c.source = "playguard-rescue";
    c.takes_over = "playguard";
    c.place = component::Place::Module;
    c.module = module();
    c.at_boot = true;
    // Builds of main and of pull requests stay closed until it is known, on a
    // console, that a module crashing at boot leaves the way back open.
    c.test_builds = false;
    return c;
}

bool outdated()
{
    return modules::offer(modules::state(paths::sd_root(), module()), modules::bundled(bundled_modules::dir(), module())) ==
           modules::Offer::Update;
}

std::string installed_version()
{
    return modules::state(paths::sd_root(), module()).version;
}

bool restart_pending(std::string* active)
{
    if (active) active->clear();
    if (!installed() || !paths::exists_or_pending(restart_path())) return false;
    std::string text;
    if (active && paths::read_file(restart_path(), text))
        *active = component_logic::version_label(note_value(text, "version"), note_value(text, "channel"), note_value(text, "commit"));
    return true;
}

component_logic::Shown active_build()
{
    component_logic::Shown b;
    std::string            text;
    if (installed() && paths::read_file(restart_path(), text)) {
        b.sha256 = note_value(text, "sha256");
        b.commit = note_value(text, "commit");
    }
    return b;
}

void changed(const std::string& what)
{
    if (what == "removed") {
        aurore::Logger::info("rescue: module removed, no restart to wait for");
        led_set_restart(false);
        return;
    }
    if (what != "installed" && what != "updated") return;
    std::string running;
    const bool  waiting = paths::read_file(restart_path(), running);
    const modules::State now = modules::state(paths::sd_root(), module());
    if (waiting && !now.sha256.empty() && note_value(running, "sha256") == now.sha256) {
        aurore::Logger::info("rescue: back to the module the console runs, no restart needed");
        std::remove(restart_path().c_str());
        led_set_restart(false);
        return;
    }
    // Until the module removes it at the next boot (sysmodule/rescue/source/main.c).
    // What the console runs until then is in it, as its version.txt said; a second
    // change before the restart leaves it.
    if (!waiting) {
        const modules::Bundle before = sysmodule::previous(paths::sd_root(), module());
        std::string error;
        if (!paths::atomic_write(restart_path(), what == "updated" && before.present ? sysmodule::version_txt(before) : "", &error))
            aurore::Logger::warning("rescue: {} could not be written: {}", RESCUE_RESTART_PATH, error);
    }
    aurore::Logger::info("rescue: module {} ({}), used from the next start of the console", what, now.version);
    led_set_restart(true);
}

bool scan_restart()
{
    // What PlayGuard 1.4.0 and earlier wrote beside the module to tell its
    // version, version.txt's since. To go with util/migrations' oldest steps,
    // after April 2027.
    if (std::remove((modules::dir(paths::sd_root(), module()) + "/playguard-rescue.txt").c_str()) == 0)
        aurore::Logger::info("rescue: playguard-rescue.txt removed, version.txt says the version now");
    return restart_pending();
}

void at_start(bool restart_needed)
{
    // The controller's HOME light stays on (steady) while the console must restart.
    aurore::Logger::debug("rescue: restart pending {}", restart_needed);
    led_set_restart(restart_needed);
}

bool installed()
{
    std::string path = paths::sd_root();
    if (path.empty() || path.back() != '/') path += '/';   // "/" on the console
    path += RESCUE_SYSMODULE_PATH;
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

std::optional<RescueReport> take(RescueProof* proof)
{
    if (proof) *proof = RescueProof{};
    // The challenge a report left since the last start answers, then a new
    // one at every start: a report is believed at the first start after the
    // boot that wrote it, or never (a copy kept for later answers nothing).
    uint8_t expected[RESCUE_NONCE_SIZE];
    const bool challenged = read_nonce(expected);
    new_nonce();
    const std::string path = report_path();
    std::string text;
    if (!paths::read_file(path, text)) return std::nullopt;
    std::remove(path.c_str());
    std::remove((path + ".tmp").c_str());

    RescueReport r;
    if (!rescue_report_parse(text.c_str(), text.size(), &r)) {
        // The sysmodule may or may not have acted: the parent is told (once,
        // on the main screen) rather than left guessing.
        aurore::Logger::warning("rescue report present but unreadable");
        data_notice::rescue_unreadable();
        return std::nullopt;
    }
    RescueProof p;
    rescue_proof_parse(text.c_str(), text.size(), &p);
    const bool answers = p.present && challenged && std::memcmp(p.nonce, expected, sizeof(expected)) == 0;
    aurore::Logger::info("rescue report: mode={} result={} rc=0x{:08X} proof={}", rescue_mode_name(r.mode),
                       rescue_result_name(r.result), (unsigned)r.rc,
                       answers ? "present" : p.present ? "for another challenge" : "none");
    if (!answers) p = RescueProof{};
    if (proof) *proof = p;
    // A plain event so a parent sees recovery was used; the specifics are on
    // the recovery screen and in the log. The delete / PIN actions the parent
    // then takes record their own entries.
    history_flow::record_event("rescue");
    return r;
}

bool confirmed(const RescueReport& report, const RescueProof& proof, bool* old_module)
{
    if (old_module) *old_module = false;
    u32 pin_length = 0;
    bool unlocked = false;
    const Result rc = pctl_lock_state(&pin_length, &unlocked);
    const bool state = R_SUCCEEDED(rc) && rescue_report_confirmed(&report, pin_length, unlocked);
    // The proof only once the state agrees: it reads the PIN.
    const bool needs_proof = rescue_report_needs_proof(&report);
    const bool made_by_module = needs_proof ? state && proven(report, proof) : installed();
    const bool ok = state && made_by_module;
    // The console agrees but no proof that checks came with the unlock, and
    // the module installed is not this PlayGuard's: one from before the
    // proof writes none, one from before the console's secret (core/rescue.h)
    // one that never checks, and doing RESCUE again gives the same.
    if (old_module) *old_module = !ok && state && needs_proof && !made_by_module && outdated();
    aurore::Logger::info("rescue report {} by the console ({} {}, rc=0x{:08X}, PIN {}, unlocked={})",
                       ok ? "confirmed" : "not confirmed", needs_proof ? "proof" : "sysmodule",
                       needs_proof ? (made_by_module ? "valid" : proof.present ? "invalid" : "missing")
                                   : (made_by_module ? "installed" : "missing"),
                       (unsigned)rc, pin_length ? "set" : "none", unlocked);
    return ok;
}

}   // namespace rescue

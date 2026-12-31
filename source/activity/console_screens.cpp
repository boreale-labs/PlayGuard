// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "action/settings_facts.hpp"
#include "activity/console_screens.hpp"

#include <functional>
#include <utility>
#include <vector>

#include <aurore.hpp>

#include "app.hpp"
#include "action/switch2_agent.hpp"
#include "action/fw_gate.hpp"
#include "util/validated_fw.hpp"
#include "action/sigpatch_flow.hpp"
#include "action/sys_notes_flow.hpp"
#include "action/sys_update_flow.hpp"
#include "activity/firmware_gate_activity.hpp"
#include "activity/settings_activity.hpp"
#include "core/sysinfo.h"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/patches.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using settings_lines::Lines;

namespace console_screens
{

namespace
{
using After = std::function<void()>;

SysInfo system_info()
{
    SysInfo si;
    sysinfo_get(&si);
    return si;
}

// The names of the lines with something to look at.
std::vector<std::string> to_look_at(const Lines& lines)
{
    std::vector<std::string> names;
    for (const Line& line : lines)
        if (settings_lines::applies(line) && line.todo && line.todo()) names.push_back(line.title);
    return names;
}

// A line of Console: those names in amber, else `calm`.
Line menu_line(const char* id, const char* icon, const std::string& title, std::function<Lines()> lines, std::function<std::string()> calm)
{
    Line line = settings_lines::opens(id, icon, title, [lines, calm]() {
        const std::vector<std::string> names = to_look_at(lines());
        return names.empty() ? calm() : settings_lines::summary(names);
    }, [=]() { SettingsActivity::open({ .id = id, .title = title, .lines = lines() }); });
    line.todo = [lines]() { return !to_look_at(lines()).empty(); };
    return line;
}

// ------------------------------------------------------------ System versions

std::string version_text(sys_notes::Which which)
{
    const sys_notes_flow::Status s = sys_notes_flow::status(which);
    std::string text = s.installed.empty() ? "cadran/common/unavailable"_i18n : s.installed;
    if (s.newer) text += " · " + aurore::getStr("playguard/tools/tile_newer", s.latest);
    if (s.newer && s.behind > 1) text += " · " + aurore::getStr("playguard/tools/tile_behind", (int)s.behind);
    return text;
}

// The version installed and the newer one out, in amber; A: the release notes.
Line version(const char* id, const char* icon, const std::string& title, sys_notes::Which which)
{
    Line line = settings_lines::opens(id, icon, title, [which]() { return version_text(which); }, [which]() {
        klog::debug("tab", "console: release notes opened (item {})", (int)which);
        sys_notes_flow::open(which);
    });
    line.todo = [which]() { return sys_notes_flow::status(which).newer; };
    return line;
}

Lines versions()
{
    Line hekate   = version("cn_hekate", "flag", "hekate", sys_notes::Which::Hekate);
    Line syspatch = version("cn_syspatch", "shield", "sys-patch", sys_notes::Which::SysPatch);
    // hekate: only when its bootloader/update.bin is on the SD card.
    hekate.applies   = []() { return !sys_update_flow::installed_hekate().empty(); };
    syspatch.applies = []() { return ui::patch_report().syspatch_installed; };
    // A Switch 2 has none of these, and no release to offer: its firmware, as it is.
    if (app::switch2())
        return { settings_lines::value("cn_fw", "chip", "playguard/tools/firmware"_i18n,
                                       []() { return sys_notes_flow::status(sys_notes::Which::Firmware).installed; }, [](After) {
                     ui::info(ui::fw_text(system_info()));
                 }),
                 settings_lines::value("cn_hen", "bolt", "kaiHEN", switch2_agent::hen_release, [](After after) { after(); }) };
    return { version("cn_fw", "chip", "playguard/tools/firmware"_i18n, sys_notes::Which::Firmware),
             version("cn_ams", "bolt", "playguard/tools/atmosphere"_i18n, sys_notes::Which::Atmosphere), hekate, syspatch };
}

// ---------------------------------------------------------------- Information

std::string patches_note(bool* warn)
{
    return ui::patches_note(ui::patch_report(), system_info(), warn);
}

Lines info()
{
    // On a firmware newer than the checked one, the firmware screen again.
    Line compat = settings_lines::value("cn_compat", "check", "playguard/tools/compat"_i18n, []() { return ui::compat_text(system_info()); }, [](After) {
        const SysInfo si = system_info();
        klog::debug("tab", "console: compatibility pressed (firmware gate needed {})", fw_gate::needed());
        if (fw_gate::needed()) aurore::Application::pushActivity(new FirmwareGateActivity());
        else if (validated_fw::in_effect()) ui::info("playguard/tools/compat_validated_info"_i18n);
        else ui::info(sysinfo_compat(&si) == SysCompat_Ok ? "playguard/tools/compat_ok_info"_i18n : ui::fw_text(si) + " · " + ui::compat_text(si));
    });
    compat.todo = []() {
        const SysInfo si = system_info();
        return sysinfo_compat(&si) != SysCompat_Ok && !validated_fw::in_effect();
    };

    // The other system's parental controls, when there is one.
    Line storage = settings_lines::value("cn_storage", "folder", "playguard/tools/storage"_i18n, []() { return ui::storage_text(system_info()); }, [](After) {
        const SysInfo     si   = system_info();
        const std::string note = ui::other_storage_note(si);
        ui::info(note.empty() ? ui::storage_text(si) : note);
    });

    // The real serial number, whole, and where it comes from (the line masks
    // its middle). When emuMMC does not blank it, that first.
    Line serial = settings_lines::value("cn_serial", "tag", "playguard/tools/serial"_i18n, []() { return ui::serial_text(system_info()); }, [](After) {
        const SysInfo si   = system_info();
        std::string   text = ui::real_serial(si).note;
        klog::debug("tab", "console: serial note opened (emuMMC warning {})", ui::serial_warning(si));
        if (ui::serial_warning(si)) text = "playguard/tools/serial_note_emummc"_i18n + (text.empty() ? "" : "\n\n" + text);
        ui::info(text.empty() ? ui::serial_text(si) : text);
    });
    serial.todo = []() { return ui::serial_warning(system_info()); };

    // What the game patches found. Sigpatch files beside sys-patch: that and,
    // in the same question, whether to set them aside (action/sigpatch_flow).
    Line patched = settings_lines::value("cn_patches", "shield", "playguard/tools/patches"_i18n, []() { return ui::patches_text(ui::patch_report()); }, [](After after) {
        bool              warn = false;
        const std::string note = patches_note(&warn);
        klog::debug("tab", "console: game patches pressed (sigpatch offer {})", sigpatch_flow::offered());
        if (sigpatch_flow::offered()) sigpatch_flow::set_aside([after](bool) { after(); }, note);
        else ui::info(note.empty() ? ui::patches_text(ui::patch_report()) : note);
    });
    patched.todo = []() {
        bool warn = false;
        patches_note(&warn);
        return warn;
    };
    // emuMMC and game patches are Atmosphère's.
    storage.applies = []() { return settings_facts::on_this_model(settings_rules::Setting::ConsoleStorage); };
    patched.applies = []() { return settings_facts::on_this_model(settings_rules::Setting::GamePatches); };
    return { compat, storage, serial, patched };
}
}   // namespace

Line versions_line()
{
    return menu_line(ID_VERSIONS, "chip", "playguard/console/versions"_i18n, versions,
                     []() { return sys_notes_flow::status(sys_notes::Which::Firmware).installed; });
}

Line info_line()
{
    return menu_line(ID_INFO, "info", "playguard/console/info"_i18n, info, []() { return ui::storage_text(system_info()); });
}

void open_info(const std::string& row)
{
    SettingsActivity::open({ .id = ID_INFO, .title = "playguard/console/info"_i18n, .lines = info(), .focus = row });
}

}   // namespace console_screens

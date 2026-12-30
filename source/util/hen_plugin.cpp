// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/hen_plugin.hpp"

#include <filesystem>
#include <system_error>

#include "util/paths.hpp"
#include "util/sha256.hpp"
#include "util/sysmodule.hpp"

namespace hen_plugin
{

namespace
{
bool fail(std::string* error, const std::string& why)
{
    if (error) *error = why;
    return false;
}

std::string hex_of(const std::string& content)
{
    Sha256 h;
    h.update(content);
    return h.hex();
}

std::string nso(const std::string& folder, const std::string& name)
{
    return folder + "/" + name + ".nso";
}
}   // namespace

std::string dir(const std::string& sd_root, const std::string& name)
{
    return sd_root + (sd_root.empty() || sd_root.ends_with('/') ? "" : "/") + "kaihen/plugins/" + name;
}

Bundle bundled(const std::string& bundle_dir, const std::string& name)
{
    Bundle b;
    b.dir = bundle_dir;
    std::string content;
    if (!paths::read_file(nso(bundle_dir, name), content) || content.empty()) return b;
    b.sha256 = hex_of(content);
    sysmodule::State note;
    note.sha256 = b.sha256;
    sysmodule::read_note(bundle_dir + "/version.txt", &note);
    b.version = note.version;
    b.present = true;
    return b;
}

State state(const std::string& sd_root, const std::string& name)
{
    State s;
    const std::string folder = dir(sd_root, name);
    if (!paths::file_exists(nso(folder, name)) || !sysmodule::file_sha256(nso(folder, name), &s.sha256)) return s;
    s.installed = true;
    sysmodule::State note;
    note.sha256 = s.sha256;
    sysmodule::read_note(folder + "/version.txt", &note);
    s.version = note.version;
    return s;
}

bool differs(const State& s, const Bundle& b)
{
    return s.installed && b.present && s.sha256 != b.sha256;
}

bool install(const std::string& sd_root, const std::string& name, const Bundle& b, std::string* error)
{
    if (!b.present) return fail(error, "not carried");
    std::string program, toolbox, note;
    if (!paths::read_file(nso(b.dir, name), program) || hex_of(program) != b.sha256)
        return fail(error, "the carried copy does not read back");
    if (!paths::read_file(b.dir + "/toolbox.json", toolbox)) return fail(error, "toolbox.json is not carried");
    paths::read_file(b.dir + "/version.txt", note);
    const std::string folder = dir(sd_root, name);
    if (!paths::ensure_dir(folder + "/flags")) return fail(error, "the plugin's folder cannot be made");
    // The flags and toolbox.json first: a .nso never sits there without them.
    sysmodule::forget_files();
    // What the plugin's cards are made of keeps its licences beside it (absent in a copy built without them).
    std::string licenses;
    if (paths::read_file(b.dir + "/" + LICENSES, licenses) && !paths::atomic_write(folder + "/" + LICENSES, licenses, error)) return false;
    const bool ok = paths::atomic_write(folder + "/flags/manual.flag", "", error) &&
                    paths::atomic_write(folder + "/toolbox.json", toolbox, error) &&
                    paths::atomic_write(nso(folder, name), program, error) &&
                    paths::atomic_write(folder + "/version.txt", note, error);
    sysmodule::forget_files();
    return ok;
}

bool remove(const std::string& sd_root, const std::string& name, std::string* error)
{
    std::error_code ec;
    sysmodule::forget_files();
    std::filesystem::remove_all(dir(sd_root, name), ec);
    sysmodule::forget_files();
    return ec ? fail(error, ec.message()) : true;
}

}   // namespace hen_plugin

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/link_conf_logic.hpp"
#include "util/sync_files.hpp"
#include "util/klog.hpp"

#include <aurore/extern/nlohmann/json.hpp>
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/stat.h>

#include "bl_agent_conf.h"
#include "bl_console_id.h"
#include "bl_log.h"
#include "bl_kv.h"
#include "sync/sync_cards.h"
#include "sync/sync_discovery.h"
#include "util/json_util.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/unreadable.hpp"
#include "util/title_id.hpp"

namespace sync_files
{

namespace
{
Writer s_writer = nullptr;
Failed s_failed = nullptr;

// `text` to `dir`/`name`: at once, or through the writer.
void write(const std::string& dir, const char* name, std::string text)
{
    const std::string file = dir + "/" + name;
    auto job = [dir, file, text]() {
        // Written again at the next change; a refusal is said meanwhile.
        std::string why = "cannot make its folder";
        if (paths::ensure_dir(dir) && paths::atomic_write(file, text, &why)) {
            klog::verbose("link", "{} written ({} bytes)", file, text.size());
            return;
        }
        klog::error("link", "{} not written: {}", file, why);
        if (s_failed) s_failed(file, why);
    };
    if (s_writer) s_writer(file, job);
    else job();
}
}   // namespace

void set_writer(Writer writer)
{
    s_writer = writer;
}

void set_on_failure(Failed failed)
{
    s_failed = failed;
}

std::string conf_file()
{
    return paths::data_dir() + "/sync.conf";
}

std::string link_file()
{
    std::string root = paths::sd_root();
    if (root.empty() || root.back() != '/') root += '/';
    return root + BL_LINK_CONF_FILE;
}

std::string agent_file()
{
    std::string root = paths::sd_root();
    if (root.empty() || root.back() != '/') root += '/';
    return root + BL_AGENT_CONF_FILE;
}

std::string dir()
{
    return paths::data_dir() + "/sync";
}

std::string system_dir()
{
    return paths::nand_dir() + "/sync";
}

bool exists()
{
    struct stat st;
    return stat(conf_file().c_str(), &st) == 0;
}

namespace
{
// A file that is there but could not be read is never written over (its
// defaults would replace what it holds): the save is refused and says so.
bool refuse_unreadable(const std::string& path, const char* name, std::string* error)
{
    if (!unreadable::file(path)) return false;
    klog::warn("link", "settings not saved: {}", std::string(name) + " could not be read, left as it is");
    if (error) *error = std::string(name) + " could not be read, left as it is";
    return true;
}

// link.conf as it is on the SD card (its defaults when there is none):
// `found` says whether it was read.
BlLinkConf read_link(bool& found)
{
    BlLinkConf l;
    bl_link_conf_defaults(&l);
    std::string text;
    found = paths::read_file(link_file(), text);
    if (found) bl_link_conf_parse(&l, text.data(), text.size());
    bl_link_conf_unlock(&l, link_conf_logic::key());   // the password, when it is sealed for this console
    return l;
}

// The broker's part of `c` into link.conf, its unknown keys kept; left as it
// is when a newer version wrote it.
bool save_link(const SyncConf& c, std::string* error)
{
    if (refuse_unreadable(link_file(), "link.conf", error)) return false;
    bool found = false;
    BlLinkConf l = read_link(found);
    if (!bl_link_conf_may_write(&l)) {
        klog::warn("link", "settings not saved: {}", "link.conf left as it is: written by a newer version");
        if (error) *error = "link.conf left as it is: written by a newer version";
        return false;
    }
    const std::string password = l.password;
    sync_conf_to_link(&c, &l);
    // A new password, or none, takes the place of the sealed one; an unchanged
    // one keeps its box, and so does one this console cannot open.
    if (password != c.password) bl_link_conf_set_password(&l, c.password);
    std::string text(4096, '\0');
    const size_t n = bl_link_conf_write(&l, &text[0], text.size());
    if (n == 0) {
        klog::warn("link", "settings not saved: {}", "the settings do not fit");
        if (error) *error = "the settings do not fit";
        return false;
    }
    text.resize(n);
    const std::string file = link_file();
    paths::ensure_dir(file.substr(0, file.rfind('/')));
    const bool written = paths::atomic_write(file, text, error);
    if (written) klog::info("link", "{} written ({} bytes)", file, text.size());
    else klog::error("link", "{} not written{}", file, error ? ": " + *error : std::string());
    return written;
}
// sync.conf, PlayGuard's own keys.
bool save_conf(const SyncConf& c, std::string* error)
{
    if (refuse_unreadable(conf_file(), "sync.conf", error)) return false;
    if (const char* why = sync_conf_unwritable(&c)) {
        klog::warn("link", "settings not saved: {}", std::string("sync.conf left as it is: ") + why);
        if (error) *error = std::string("sync.conf left as it is: ") + why;
        return false;
    }
    std::string text(8192, '\0');
    const size_t n = sync_conf_write(&c, &text[0], text.size());
    if (n == 0) {
        klog::warn("link", "settings not saved: {}", "the settings do not fit");
        if (error) *error = "the settings do not fit";
        return false;
    }
    text.resize(n);
    paths::ensure_dir(paths::data_dir());
    const bool written = paths::atomic_write(conf_file(), text, error);
    if (written) klog::info("link", "{} written ({} bytes)", conf_file(), text.size());
    else klog::error("link", "{} not written{}", conf_file(), error ? ": " + *error : std::string());
    return written;
}

// The broker's keys a sync.conf from before link.conf (schema 1 or 2) still
// holds: dropped from the lines kept, so the next save leaves nothing of them.
// Goes with the release that follows 1.4.0 (workbench's plans/playguard/suivi.md).
void drop_broker_keys(SyncConf& c)
{
    static const char* const keys[] = {"enabled", "host", "port", "tls", "ca_file", "mqtt_version", "username", "password",
                                       "allow_anonymous", "console_id", "console_name", "topic_prefix", "discovery_prefix"};
    std::string kept(c.file.kept, c.file.len), out;
    size_t at = 0;
    while (at < kept.size()) {
        size_t end = kept.find('\n', at);
        end = end == std::string::npos ? kept.size() : end + 1;
        const size_t eq = kept.find('=', at);
        const std::string key = eq != std::string::npos && eq < end ? kept.substr(at, eq - at) : std::string();
        bool broker = false;
        for (const char* k : keys) broker = broker || key == k;
        if (!broker) out.append(kept, at, end - at);
        at = end;
    }
    std::memcpy(c.file.kept, out.data(), out.size());
    c.file.kept[out.size()] = '\0';
    c.file.len = out.size();
}
}   // namespace

std::string agent_log_file()
{
    std::string root = paths::sd_root();
    if (root.empty() || root.back() != '/') root += '/';
    return root + BL_AGENT_LOG_FILE;
}

AgentSettings load_agent()
{
    BlAgentConf a;
    bl_agent_conf_defaults(&a);
    std::string text;
    if (paths::read_file(agent_file(), text)) bl_agent_conf_parse(&a, text.data(), text.size());
    return {a.check_versions, a.check_clock, a.ntp_server, a.notify};
}

bool agent_written_by_newer()
{
    BlAgentConf a;
    bl_agent_conf_defaults(&a);
    std::string text;
    if (!paths::read_file(agent_file(), text)) return false;
    bl_agent_conf_parse(&a, text.data(), text.size());
    return !bl_agent_conf_may_write(&a);
}

bool save_agent(const AgentSettings& s, std::string* error)
{
    if (refuse_unreadable(agent_file(), "agent.conf", error)) return false;
    BlAgentConf a;
    bl_agent_conf_defaults(&a);
    std::string text;
    if (paths::read_file(agent_file(), text)) bl_agent_conf_parse(&a, text.data(), text.size());
    if (!bl_agent_conf_may_write(&a)) {
        klog::warn("link", "settings not saved: {}", "agent.conf left as it is: written by a newer version");
        if (error) *error = "agent.conf left as it is: written by a newer version";
        return false;
    }
    bl_agent_conf_set_check_versions(&a, s.check_versions);
    bl_agent_conf_set_check_clock(&a, s.check_clock);
    bl_agent_conf_set_notify(&a, s.notify);
    if (!bl_agent_conf_set_ntp_server(&a, s.ntp_server.c_str())) {
        klog::warn("link", "settings not saved: {}", "not a valid server name");
        if (error) *error = "not a valid server name";
        return false;
    }
    text.assign(1024, '\0');
    const size_t n = bl_agent_conf_write(&a, &text[0], text.size());
    if (n == 0) {
        klog::warn("link", "settings not saved: {}", "the settings do not fit");
        if (error) *error = "the settings do not fit";
        return false;
    }
    text.resize(n);
    const std::string file = agent_file();
    paths::ensure_dir(file.substr(0, file.rfind('/')));
    const bool written = paths::atomic_write(file, text, error);
    if (written) klog::info("link", "{} written ({} bytes)", file, text.size());
    else klog::error("link", "{} not written{}", file, error ? ": " + *error : std::string());
    return written;
}

std::string cards_file()
{
    std::string root = paths::sd_root();
    if (root.empty() || root.back() != '/') root += '/';
    return root + SYNC_CARDS_FILE;
}

bool save_cards_words(const CardWords& w, std::string* error)
{
    const std::string file = cards_file();
    if (refuse_unreadable(file, "agent-cards.txt", error)) return false;
    std::string old;
    paths::read_file(file, old);

    const std::pair<const char*, const std::string*> words[] = {
        { "warning_title", &w.warning_title }, { "warning", &w.warning }, { "added_title", &w.added_title },
        { "added", &w.added }, { "blocked_title", &w.blocked_title }, { "limit", &w.limit }, { "bedtime", &w.bedtime },
    };
    // The keys this version writes are dropped from what is kept.
    struct Read
    {
        BlKvFile file;
        const std::pair<const char*, const std::string*>* words;
        size_t count;
    } read;
    char kept[2048];
    bl_kv_file_init(&read.file, kept, sizeof(kept));
    read.words = words;
    read.count = std::size(words);
    bl_kv_read(&read.file, old.data(), old.size(), [](void* ctx, const char* key, const char* value) {
        Read& r = *static_cast<Read*>(ctx);
        for (size_t i = 0; i < r.count; i++)
            if (std::strcmp(key, r.words[i].first) == 0) return;
        bl_kv_keep(&r.file, key, value);
    }, &read);
    if (!bl_kv_may_rewrite(&read.file, SYNC_CARDS_SCHEMA)) {
        klog::warn("link", "{} left as it is: written by a newer version", file);
        if (error) *error = "agent-cards.txt left as it is: written by a newer version";
        return false;
    }

    std::string text = "schema=" + std::to_string(SYNC_CARDS_SCHEMA) + "\n";
    for (const auto& [key, value] : words) text += std::string(key) + "=" + *value + "\n";
    text += read.file.kept;
    if (text == old) {
        klog::verbose("link", "{} already says this", file);
        return true;
    }
    paths::ensure_dir(file.substr(0, file.rfind('/')));
    if (!paths::atomic_write(file, text, error)) {
        klog::error("link", "{} not written{}", file, error ? ": " + *error : std::string());
        return false;
    }
    klog::info("link", "{} written ({} bytes)", file, text.size());
    return true;
}

bool save_agent_log(const std::string& level, int max_kb, int keep_files, bool* changed, std::string* error)
{
    if (changed) *changed = false;
    if (refuse_unreadable(agent_file(), "agent.conf", error)) return false;
    BlAgentConf a;
    bl_agent_conf_defaults(&a);
    std::string text;
    if (paths::read_file(agent_file(), text)) bl_agent_conf_parse(&a, text.data(), text.size());
    if (!bl_agent_conf_may_write(&a)) {
        klog::warn("link", "settings not saved: {}", "agent.conf left as it is: written by a newer version");
        if (error) *error = "agent.conf left as it is: written by a newer version";
        return false;
    }
    BlLogLevel lv = a.log_level;
    if (!bl_log_level_parse(level.c_str(), &lv)) lv = BL_LOG_INFO;
    const uint32_t kb = bl_log_clamp_kb((uint32_t)std::max(0, max_kb));
    const uint32_t keep = bl_log_clamp_keep((uint32_t)std::max(0, keep_files));
    if (lv == a.log_level && kb == a.log_max_kb && keep == a.log_keep_files) return true;
    bl_agent_conf_set_log_level(&a, lv);
    bl_agent_conf_set_log_rotation(&a, kb, keep);
    text.assign(1024, '\0');
    const size_t n = bl_agent_conf_write(&a, &text[0], text.size());
    if (n == 0) {
        klog::warn("link", "settings not saved: {}", "the settings do not fit");
        if (error) *error = "the settings do not fit";
        return false;
    }
    text.resize(n);
    const std::string file = agent_file();
    paths::ensure_dir(file.substr(0, file.rfind('/')));
    if (!paths::atomic_write(file, text, error)) {
        klog::error("link", "{} not written{}", file, error ? ": " + *error : std::string());
        return false;
    }
    klog::info("link", "{} written ({} bytes)", file, text.size());
    if (changed) *changed = true;
    return true;
}

bool save_agent_ntp(const std::string& host, bool* changed, std::string* error)
{
    if (changed) *changed = false;
    if (refuse_unreadable(agent_file(), "agent.conf", error)) return false;
    BlAgentConf a;
    bl_agent_conf_defaults(&a);
    std::string text;
    if (paths::read_file(agent_file(), text)) bl_agent_conf_parse(&a, text.data(), text.size());
    if (!bl_agent_conf_may_write(&a)) {
        klog::warn("link", "settings not saved: {}", "agent.conf left as it is: written by a newer version");
        if (error) *error = "agent.conf left as it is: written by a newer version";
        return false;
    }
    if (host == a.ntp_server) return true;
    if (!bl_agent_conf_set_ntp_server(&a, host.c_str())) {
        klog::warn("link", "settings not saved: {}", "not a valid server name");
        if (error) *error = "not a valid server name";
        return false;
    }
    text.assign(1024, '\0');
    const size_t n = bl_agent_conf_write(&a, &text[0], text.size());
    if (n == 0) {
        klog::warn("link", "settings not saved: {}", "the settings do not fit");
        if (error) *error = "the settings do not fit";
        return false;
    }
    text.resize(n);
    const std::string file = agent_file();
    paths::ensure_dir(file.substr(0, file.rfind('/')));
    if (!paths::atomic_write(file, text, error)) {
        klog::error("link", "{} not written{}", file, error ? ": " + *error : std::string());
        return false;
    }
    klog::info("link", "{} written ({} bytes)", file, text.size());
    if (changed) *changed = true;
    return true;
}

bool written_by_newer()
{
    std::string text;
    if (paths::read_file(conf_file(), text)) {
        SyncConf c;
        sync_conf_defaults(&c);
        sync_conf_parse(&c, text.data(), text.size());
        if (c.file.schema > SYNC_CONF_SCHEMA) return true;
    }
    bool found = false;
    const BlLinkConf l = read_link(found);
    return found && !bl_link_conf_may_write(&l);
}

SyncConf load()
{
    SyncConf c;
    sync_conf_defaults(&c);
    std::string text;
    const bool conf = paths::read_file(conf_file(), text);
    if (conf && sync_conf_parse(&c, text.data(), text.size())) drop_broker_keys(c);
    // The broker's settings are link.conf's alone, shared with every Boréale
    // homebrew: a broker key left in sync.conf is an unknown one, kept.
    bool found = false;
    const BlLinkConf l = read_link(found);
    if (found) sync_conf_from_link(&c, &l);
    c.emummc = paths::nand_key() == "emummc";
    return c;
}

bool save(const SyncConf& c, std::string* error)
{
    // Both before either: one that cannot be read must not leave the other half-saved.
    if (refuse_unreadable(link_file(), "link.conf", error) || refuse_unreadable(conf_file(), "sync.conf", error))
        return false;
    return save_conf(c, error) && save_link(c, error);
}

bool ensure_id(SyncConf& c, const uint8_t random[4])
{
    if (sync_conf_id_valid(c.console_id)) return false;
    std::snprintf(c.console_id, sizeof(c.console_id), "%02x%02x%02x%02x", random[0], random[1], random[2], random[3]);
    return true;
}

const char* apply_console_id(SyncConf& c, const uint8_t* author)
{
    BlConsoleId id;
    bl_console_id_resolve(c.console_id, author, &id);
    if (id.source != BlConsoleIdSource_None) std::snprintf(c.console_id, sizeof(c.console_id), "%s", id.id);
    std::snprintf(c.former_console_id, sizeof(c.former_console_id), "%s", id.former);
    return bl_console_id_source_name(id.source);
}

bool follow_agent_id(SyncConf& c, const char* device)
{
    char own[SYNC_ID_LEN + 1], id[SYNC_ID_LEN + 1];
    sync_conf_device_id(&c, own);
    if (!sync_conf_id_valid(device) || !std::strcmp(own, device)) return false;
    sync_conf_id_to_device(device, c.emummc, id);   // the emuMMC's digit, flipped back
    std::memcpy(c.console_id, id, sizeof(id));
    c.former_console_id[0] = '\0';
    return true;
}

SyncRecords records_from(const config::Config& c)
{
    SyncRecords r;
    sync_records_clear(&r);
    if (c.extra_weekday >= 0 && c.extra_weekday <= 6 && c.extra_date.size() == 10) {
        r.extra_weekday = (int8_t)c.extra_weekday;
        std::snprintf(r.extra_date, sizeof(r.extra_date), "%s", c.extra_date.c_str());
        r.extra_base = (uint16_t)c.extra_base;
        r.extra_value = (uint16_t)c.extra_value;
    }
    r.console_lock = c.console_lock;
    r.console_lock_prev_ok = c.console_lock_prev.size() == 7;
    for (size_t i = 0; r.console_lock_prev_ok && i < 7; i++) r.console_lock_prev[i] = (uint16_t)c.console_lock_prev[i];
    r.relock_pending = c.relock_pending;
    return r;
}

bool records_into(const SyncRecords& r, config::Config& c)
{
    const config::Config before = c;
    if (r.extra_weekday >= 0 && r.extra_weekday <= 6) {
        c.extra_weekday = r.extra_weekday;
        c.extra_date = r.extra_date;
        c.extra_base = r.extra_base;
        c.extra_value = r.extra_value;
    } else {
        c.extra_weekday = -1;
        c.extra_date.clear();
    }
    c.console_lock = r.console_lock;
    c.console_lock_prev.clear();
    if (r.console_lock_prev_ok) c.console_lock_prev.assign(r.console_lock_prev, r.console_lock_prev + 7);
    c.relock_pending = r.relock_pending;
    return before.extra_weekday != c.extra_weekday || before.extra_date != c.extra_date ||
           before.extra_base != c.extra_base || before.extra_value != c.extra_value ||
           before.console_lock != c.console_lock || before.console_lock_prev != c.console_lock_prev ||
           before.relock_pending != c.relock_pending;
}

// A value on one line: line breaks would start another key.
static std::string one_line(const std::string& s)
{
    std::string out;
    for (char ch : s) out += (ch == '\n' || ch == '\r') ? ' ' : ch;
    return out;
}

namespace
{
std::string s_firmware;
bool s_read_only = true;   // until set_console() says otherwise
std::string s_serial;      // set_serial()

// The number of the save nro_state.txt holds, and the one agent_state.txt follows.
uint32_t nro_save()
{
    std::string text;
    paths::read_file(system_dir() + "/nro_state.txt", text);
    return sync_records_save(text.data(), text.size());
}

bool read_agent_state(SyncRecordsFile& f, SyncRecords& r)
{
    std::string text;
    const bool read = paths::read_file(system_dir() + "/agent_state.txt", text);
    sync_records_file_parse(&f, &r, text.data(), text.size());
    return read && bl_kv_may_rewrite(&f.file, SYNC_RECORDS_SCHEMA);
}
}   // namespace

void set_serial(const std::string& serial)
{
    s_serial = one_line(serial);
}

void set_console(const std::string& firmware, bool read_only)
{
    s_firmware = firmware;
    s_read_only = read_only;
}

std::string nro_state_text(const config::Config& c)
{
    const SyncRecords r = records_from(c);
    char buf[512];
    const size_t n = sync_records_write(&r, buf, sizeof(buf));
    std::string out = "# Written by PlayGuard for the agent sysmodule (docs/sync-protocol.md).\n";
    out.append(buf, n);
    out += "extra_auto_restore=" + std::string(c.extra_auto_restore ? "1" : "0") + "\n";
    out += "fw_gate_fw=" + one_line(c.fw_gate_fw) + "\n";
    out += "fw_gate_app=" + one_line(c.fw_gate_app) + "\n";
    out += "fw_gate_choice=" + one_line(c.fw_gate_choice) + "\n";
    out += "pin_lock=" + one_line(c.pin_lock) + "\n";
    out += "read_only=" + std::string(s_read_only || s_firmware.empty() ? "1" : "0") + "\n";
    out += "firmware=" + one_line(s_firmware) + "\n";
    if (!s_serial.empty()) out += "serial=" + s_serial + "\n";
    return out;
}

void export_nro_state()
{
    // Not while the settings cannot be saved either (a damaged config.json
    // that could not be put aside): the agent keeps what it last read.
    if (!exists() || config::loaded() == config::Loaded::Stuck) return;
    static std::string s_dir;   // the folder `s_save` was read for
    static uint32_t s_save = 0;
    if (s_dir != system_dir()) {
        SyncRecordsFile f;
        SyncRecords r;
        read_agent_state(f, r);
        s_dir = system_dir();
        s_save = std::max(nro_save(), f.nro_save);
    }
    if (++s_save == 0) s_save = 1;   // 0: no number
    write(system_dir(), "nro_state.txt", nro_state_text(config::get()) + "save=" + std::to_string(s_save) + "\n");
}

std::string profiles_text(const std::vector<profiles::Profile>& list)
{
    std::string out = "# Written by PlayGuard: the saved profiles, minutes Sunday first (65535: no limit).\n";
    for (const auto& p : list) {
        const std::string name = one_line(p.name);
        if (name.empty()) continue;
        for (size_t i = 0; i < 7; i++) out += (i ? "," : "") + std::to_string(p.days[i]);
        out += "=" + name + "\n";
    }
    return out;
}

std::string profiles_file()
{
    return dir() + "/profiles.txt";
}

void write_profiles(const std::vector<profiles::Profile>& list)
{
    write(dir(), "profiles.txt", profiles_text(list));
}

ProfilesChange profiles_change(const std::vector<profiles::Profile>& was, const std::vector<profiles::Profile>& now)
{
    ProfilesChange c;
    c.names = !std::ranges::equal(was, now, {}, &profiles::Profile::name, &profiles::Profile::name);
    c.file = c.names || profiles_text(was) != profiles_text(now);
    return c;
}

std::string names_text(const std::vector<std::pair<uint64_t, std::string>>& names)
{
    std::string out = "# Written by PlayGuard: game names for the agent's \"now playing\".\n";
    for (const auto& n : names) {
        const std::string name = one_line(n.second);
        if (name.empty()) continue;
        out += title_id::text(n.first) + "=" + name + "\n";
    }
    return out;
}

void write_names(const std::vector<std::pair<uint64_t, std::string>>& names)
{
    write(system_dir(), "names.txt", names_text(names));
}

std::string icons_file()
{
    return system_dir() + "/icons.txt";
}

void write_icons(const std::string& text)
{
    write(system_dir(), "icons.txt", text);
}

std::string integration_file()
{
    return system_dir() + "/integration.json";
}

namespace
{
std::string version_of(const nlohmann::json& j, const char* key)
{
    const auto it = j.find(key);
    if (it == j.end() || !it->is_string()) return "";
    const std::string v = it->get<std::string>();
    if (v.empty() || v.size() > 24 || v[0] < '0' || v[0] > '9') return "";
    for (const char c : v)
        if (!std::isalnum((unsigned char)c) && c != '.' && c != '+' && c != '-') return "";
    return v;
}
}   // namespace

Integration parse_integration(const std::string& doc)
{
    Integration out;
    const nlohmann::json j = nlohmann::json::parse(doc, nullptr, false);
    if (!j.is_object() || json_util::newer_schema(j, INTEGRATION_SCHEMA)) return out;
    out.version = version_of(j, "version");
    out.homeassistant = version_of(j, "homeassistant");
    return out;
}

void write_integration(const std::string& doc)
{
    if (!doc.empty()) {
        write(system_dir(), "integration.json", doc);
        return;
    }
    const std::string file = integration_file();
    auto job = [file]() { std::remove(file.c_str()); };
    if (s_writer) s_writer(file, job);
    else job();
}

namespace
{
std::vector<std::string> split(const std::string& s, char sep)
{
    std::vector<std::string> out;
    size_t at = 0;
    for (;;) {
        const size_t end = s.find(sep, at);
        out.push_back(s.substr(at, end == std::string::npos ? std::string::npos : end - at));
        if (end == std::string::npos) return out;
        at = end + 1;
    }
}

bool parse_int(const std::string& s, long long lo, long long hi, long long* out)
{
    if (s.empty() || s.size() > 20) return false;
    long long  v = 0;
    const auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), v);
    if (ec != std::errc{} || end != s.data() + s.size() || v < lo || v > hi) return false;
    *out = v;
    return true;
}

bool parse_values(const std::string& s, size_t n, std::vector<int>* out)
{
    out->clear();
    if (!n) return s.empty();
    for (const std::string& part : split(s, ',')) {
        long long v = 0;
        if (!parse_int(part, -1, 65535, &v)) return false;
        out->push_back((int)v);
    }
    return out->size() == n;
}
}   // namespace

bool agent_records_newer()
{
    struct stat agent, nro;
    if (stat((system_dir() + "/agent_state.txt").c_str(), &agent) != 0) return false;
    if (stat((system_dir() + "/nro_state.txt").c_str(), &nro) != 0) return true;
    // Strictly newer: the SD card's (FAT) times are 2 s apart at best, so two
    // saves close together read as equal, and a tie goes to PlayGuard's own
    // file (the agent reads it at its next reload) rather than to a silent
    // overwrite of what was just saved here.
    // Only for files without the numbers: a clock set back turns them round.
    const bool by_time = agent.st_mtime > nro.st_mtime;
    SyncRecordsFile f;
    SyncRecords r;
    read_agent_state(f, r);
    const uint32_t save = nro_save();
    const bool newer = sync_records_agent_newer(save, f.nro_save, by_time);
    klog::debug("sync", "the last records are {} (save {}, the agent follows {}, by time {})", newer ? "the agent's" : "PlayGuard's", save,
                f.nro_save, by_time ? "the agent's" : "PlayGuard's");
    return newer;
}

bool take_agent_records(config::Config& c)
{
    if (!exists() || !agent_records_newer()) return false;
    SyncRecordsFile f;
    SyncRecords r;
    if (!read_agent_state(f, r) || !records_into(r, c)) return false;
    klog::info("sync", "the agent's records taken from agent_state.txt");
    return true;
}

std::vector<AgentEvent> parse_agent_events(const std::string& text, std::string* rejected)
{
    std::vector<AgentEvent> out;
    for (std::string line : split(text, '\n')) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        const auto reject = [&] {
            if (rejected) *rejected += line + "\n";
        };
        const std::vector<std::string> f = split(line, '\t');
        // The console lock's field came last; a line without it is older,
        // one with more fields newer (what this version knows is read).
        if (f.size() < 10) {
            reject();
            continue;
        }
        AgentEvent e;
        long long ts = 0, applied = 0, change = 0, n = 0, lock = -1;
        if (!parse_int(f[0], 1, 0x7FFFFFFFFFFFLL, &ts) || !parse_int(f[3], 0, 1, &applied) ||
            !parse_int(f[5], 0, 64, &change) || !parse_int(f[6], 0, 7, &n)) {
            reject();
            continue;
        }
        if (f[1].empty() || !parse_values(f[8], (size_t)n, &e.before) || !parse_values(f[9], (size_t)n, &e.after) ||
            (f.size() >= 11 && !parse_int(f[10], -1, 1, &lock))) {
            reject();
            continue;
        }
        e.ts = (uint64_t)ts;
        e.entity = f[1];
        e.payload = f[2];
        e.applied = applied != 0;
        e.reason = f[4];
        e.change = (int)change;
        e.source = f[7].empty() ? "remote" : f[7];
        e.console_lock_after = (int)lock;
        out.push_back(std::move(e));
    }
    return out;
}

std::string take_agent_icons()
{
    const std::string file = system_dir() + "/agent_icons.txt", taken = file + ".read";
    struct stat st;
    if (stat(taken.c_str(), &st) != 0 && std::rename(file.c_str(), taken.c_str()) != 0) return "";
    std::string text;
    paths::read_file(taken, text);
    std::remove(taken.c_str());
    return text;
}

namespace {
// Set when the taken file holds nothing but what is in the history's queue now:
// finish_agent_events() may remove it.
bool g_events_taken = false;
}   // namespace

std::vector<AgentEvent> take_agent_events()
{
    const std::string file = system_dir() + "/agent_events.log", taken = file + ".read";
    struct stat st;
    g_events_taken = false;
    // A file left by a run that stopped before removing it comes first.
    if (stat(taken.c_str(), &st) != 0 && std::rename(file.c_str(), taken.c_str()) != 0) return {};
    std::string text, rejected;
    paths::read_file(taken, text);
    std::vector<AgentEvent> out = parse_agent_events(text, &rejected);
    klog::debug("sync", "agent events: {} line(s) read, {} refused", out.size(), rejected.empty() ? 0 : split(rejected, '\n').size() - 1);
    // The lines this version cannot read are kept for a later one, in
    // agent_events.log.rejected; when that fails, the taken file keeps them
    // (and only them: the others are in the history now).
    if (!rejected.empty()) {
        const std::string aside = file + ".rejected";
        std::string kept;
        paths::read_file(aside, kept);
        // The same lines again (the taken file given back after a stop): kept once.
        const bool again = kept.find(rejected) != std::string::npos;
        if (!again && !paths::atomic_write(aside, kept + rejected)) {
            klog::warn("sync", "agent events: the refused lines could not be kept aside");
            if (!paths::atomic_write(taken, rejected)) return {};   // nothing lost: all of it again next time
            return out;
        }
    }
    // Not removed yet: the history writes the events later (a queue), and a
    // stop before that would lose them. The caller removes it once they are
    // queued behind them (finish_agent_events): at least once.
    g_events_taken = true;
    return out;
}

void finish_agent_events()
{
    if (!g_events_taken) return;
    g_events_taken = false;
    const std::string taken = system_dir() + "/agent_events.log.read";
    if (std::remove(taken.c_str()) != 0 && errno != ENOENT) klog::warn("sync", "agent events: {} not removed", taken);
    else klog::verbose("sync", "agent events: taken file removed");
}

}   // namespace sync_files

// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "sim/sim_lantern.hpp"

#include <chrono>
#include <thread>
#include <sys/stat.h>

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <utility>

#include <aurore/extern/nlohmann/json.hpp>
#include <lantern/lantern.hpp>

#include "core/sim_env.h"
#include "lantern_kit/platform.hpp"
#include "sim/sim_lantern_messages.hpp"
#include "sim/sim_lantern_telemetry.hpp"
#include "util/json_util.hpp"
#include "util/paths.hpp"
#include "util/sha256.hpp"

namespace sim_lantern
{

namespace
{
constexpr const char*      ORIGIN = "https://192.168.1.20:8443";
constexpr const char*      NAME = "Living room shelf";
constexpr const char*      UID = "d0e0d0e0-0000-4000-8000-00000000d0e0";
constexpr const char*      BACKUPS = "/v1/app-backups";
constexpr const char*      JSON = "application/json";
// What stands for its public key: only its SHA-256 is looked at.
constexpr std::string_view KEY = "the simulated server's key";
// An access given before the server had more than the account to give.
constexpr std::string_view BEFORE = "-before";

std::mutex s_lock;
int        s_asked = 0;     // about the code shown
nlohmann::json s_pairing;   // what was said to get it: the console's name, the app's

// "" it takes backups; "closed" no new ones; "off" it does not offer them;
// "old" its first sign-in gives no right to them, as before it had them;
// "down" no answer; "messages" it has messages too, and "messages-old" as
// "old"; "messages-sharing" it has messages and asks what the console may share.
// Read at each request; "down" too while <data folder>/sim_lantern/down is there.
std::string mode()
{
    if (paths::exists_or_pending(paths::data_dir() + "/sim_lantern/down")) return "down";
    const char* m = sim_env("PLAYGUARD_SIM_LANTERN");
#ifdef __EMSCRIPTEN__
    return m ? m : "messages";
#else
    return m ? m : "";
#endif
}
// What it asks to be told of a backup (SPEC.md § 9.5), as <data folder>/sim_lantern/asks says:
// "optional", "proposed" or "required"; nothing without the file. What an upload told is written
// beside, in sim_lantern/told.
std::string asked_of_backups()
{
    std::string text;
    if (!paths::read_file(paths::data_dir() + "/sim_lantern/asks", text)) return "";
    text.erase(text.find_last_not_of(" \r\n") + 1);
    return text == "optional" || text == "proposed" || text == "required" ? text : "";
}
// What it asks of the services it offers (SPEC.md § 5.12), as <data folder>/sim_lantern/services
// says: "proposed" or "required" for the encrypted backups; nothing without the file.
std::string asked_of_services()
{
    std::string text;
    if (!paths::read_file(paths::data_dir() + "/sim_lantern/services", text)) return "";
    text.erase(text.find_last_not_of(" \r\n") + 1);
    return text == "proposed" || text == "required" ? text : "";
}
nlohmann::json services_asked()
{
    nlohmann::json s = { { "required", nlohmann::json::array() }, { "proposed", nlohmann::json::array() } };
    s[asked_of_services()].push_back("app_backups");
    return s;
}
// Its maintenance, while <data folder>/sim_lantern/maintenance is there: "planned" begins ten minutes
// after the file was written, anything else as it was; an hour and a half long.
struct Maintenance
{
    bool        active = false;
    std::time_t start = 0;
};
std::optional<Maintenance> maintenance()
{
    const std::string path = paths::data_dir() + "/sim_lantern/maintenance";
    std::string       what;
    struct stat       st{};
    if (stat(path.c_str(), &st) != 0 || !paths::read_file(path, what)) return std::nullopt;
    const std::time_t start = st.st_mtime + (what.starts_with("planned") ? 600 : 0);
    return Maintenance{ std::time(nullptr) >= start, start };
}
constexpr int RETRY = 5;   // seconds

bool with_messages(const std::string& m) { return m.starts_with("messages"); }
bool with_sharing(const std::string& m) { return m.starts_with("messages-sharing"); }
// "messages-sharing-requires": its owner requires the system and the view, and proposes the time played and
// the statistics; "…-requires-soon": the same from a day two weeks away. The pairing then goes as
// <data folder>/sim_lantern/pairing says ("waiting", "seen", "refused", "expired"), and is approved without it.
bool requires_some(const std::string& m) { return m.starts_with("messages-sharing-requires"); }
nlohmann::json asks(const std::string& m)
{
    nlohmann::json t = telemetry::offer();
    t["required"]     = { "system", "view" };
    t["proposed"]     = { "play", "statistics" };
    t["history_days"] = 365;
    if (m.ends_with("-soon")) {
        const std::time_t day = std::time(nullptr) + 14 * 86400;
        char              text[32];
        std::strftime(text, sizeof text, "%Y-%m-%dT00:00:00Z", std::gmtime(&day));
        t["held_from"] = text;
    }
    return { { "telemetry", t } };
}
std::string pairing_said()
{
    std::string what;
    if (!paths::read_file(paths::data_dir() + "/sim_lantern/pairing", what)) return "";
    while (!what.empty() && (what.back() == '\n' || what.back() == ' ')) what.pop_back();
    return what;
}

std::string dir() { return paths::data_dir() + "/sim_lantern"; }

std::string stamp(std::time_t t)
{
    char text[32] = "";
    std::tm tm{};
    if (gmtime_r(&t, &tm)) std::strftime(text, sizeof text, "%Y-%m-%dT%H:%M:%SZ", &tm);
    return text;
}

// Why and until when is for its accounts (the specification, L-4.4-6).
nlohmann::json told(const Maintenance& m, bool signed_in)
{
    nlohmann::json out = { { "active", m.active } };
    if (m.active) out["retry"] = RETRY;
    if (signed_in) out.update({ { "start", stamp(m.start) }, { "end", stamp(m.start + 90 * 60) }, { "text", "A new disk goes in. Nothing of yours moves." } });
    return out;
}

// One kept: <id>.<key id>, the encrypted bytes.
struct Kept
{
    std::string file, id, key_id;
};

std::vector<Kept> kept()
{
    std::vector<Kept> out;
    for (const std::string& name : paths::list_files(dir(), ".bak")) {
        const size_t dot = name.find('.');
        if (dot == std::string::npos) continue;
        out.push_back({ dir() + "/" + name, name.substr(0, dot), name.substr(dot + 1, name.size() - dot - 5) });
    }
    return out;
}

nlohmann::json entry(const Kept& k)
{
    std::string bytes;
    paths::read_file(k.file, bytes);
    struct stat st{};
    stat(k.file.c_str(), &st);
    Sha256 sum;
    sum.update(bytes);
    return { { "platform", "switch" }, { "homebrew", "dev.boreale.playguard" }, { "backup_id", k.id }, { "created", stamp(st.st_mtime) },
             { "size", bytes.size() }, { "sha256", sum.hex() }, { "device", "PlayGuard" }, { "device_id", "d_here" },
             { "encryption", { { "scheme", "lantern-app-e2e-1" }, { "key_id", k.key_id } } } };
}

std::string header_of(const lantern::Request& r, std::string_view name)
{
    for (const lantern::Header& h : r.headers)
        if (h.name == name) return std::string(h.value);
    return "";
}

class Shelf final : public lantern::Transport
{
  public:
    explicit Shelf(lantern::ServerTrust& trust) : trust_(trust) {}

    [[nodiscard]] bool streams_bodies() const noexcept override { return true; }
    [[nodiscard]] bool checks_addresses() const noexcept override { return true; }   // a server in http:// gets its client

    lantern::Result<void> send(const lantern::Request& r, lantern::ResponseHandler& h) override
    {
        const std::string url(r.url), m = mode();
        if (m == "down" || !url.starts_with(ORIGIN)) return lantern::fail(lantern::Category::transport, "simulated: no connection");
        if (!trust_.accept({ reinterpret_cast<const std::uint8_t*>(KEY.data()), KEY.size() }, true))
            return lantern::fail(lantern::Category::refused, "simulated: the server's key is not the one pinned");
        const std::lock_guard hold(s_lock);
        const std::string     path = url.substr(std::string(ORIGIN).size()), token = header_of(r, "Authorization");
        const std::string     access = token.substr(token.find(' ') + 1);
        const bool            signed_in = !token.empty(), right = signed_in && !token.ends_with(BEFORE), may = right && m != "off";
        const auto            has = [&](const char* s) { return path.find(s) != std::string::npos; };
        if (signed_in && withdrawn(access)) return refuse(h, 401, "unauthorized");
        const auto closed = maintenance();
        // A file `suspended`: the person who runs the server suspended this access. A JSON object in it is what
        // the server says of that ({"reason", "language", "until", "messages"}), else it says nothing, as before
        // it could; the messages stay open unless "messages" is false.
        const bool     frozen = signed_in && paths::exists_or_pending(dir() + "/suspended");
        nlohmann::json why    = frozen ? suspension_said() : nlohmann::json();
        const bool     talks  = why.is_object() && why.value("messages", true) && with_messages(m);
        if (has("/.well-known/lantern")) {
            nlohmann::json doc = handshake(signed_in, right, m);
            if (frozen) suspend(doc, std::move(why), talks);
            if (closed && (closed->active || signed_in)) doc["maintenance"] = told(*closed, signed_in);
            return answer(h, 200, doc.dump());
        }
        if (closed && closed->active)
            return answer(h, 503, nlohmann::json{ { "schema", 1 }, { "type", "about:blank" }, { "title", "In maintenance" }, { "status", 503 },
                                                  { "code", "maintenance" }, { "maintenance", told(*closed, signed_in) } }.dump(), "application/problem+json", RETRY);
        if (has("/v1/pairing") && r.method == lantern::Method::post && requires_some(m) && !m.ends_with("-soon")) {
            nlohmann::json said;
            if (!json_util::parse(body_of(r), &said) || !said.contains("agreed"))
                return answer(h, 403, nlohmann::json{ { "schema", 1 }, { "status", 403 }, { "code", "agreement_required" }, { "asks", asks(m) } }.dump(),
                              "application/problem+json");
        }
        if (has("/v1/pairing") && r.method == lantern::Method::post && asked_of_services() == "required") {
            nlohmann::json said;
            if (!json_util::parse(body_of(r), &said) || !said.contains("agreed_services"))
                return answer(h, 403, nlohmann::json{ { "schema", 1 }, { "status", 403 }, { "code", "agreement_required" },
                                                      { "asks", { { "services", services_asked() } } } }.dump(), "application/problem+json");
        }
        if (has("/v1/pairing")) return r.method == lantern::Method::post ? pair(r, h) : poll(h, m);
        if (!signed_in) return refuse(h, 401, "unauthorized");
        if (frozen && !(talks && has("/v1/messages"))) return refuse(h, 403, "account_frozen");
        // What it requires not met (nothing it keeps of this console): its messages and backups wait.
        if (requires_some(m) && !m.ends_with("-soon") && (has("/v1/messages") || has(BACKUPS))
            && !messages::state().value("telemetry", nlohmann::json::object()).contains("document"))
            return answer(h, 403, nlohmann::json{ { "schema", 1 }, { "status", 403 }, { "code", "agreement_required" }, { "asks", asks(m) } }.dump(),
                          "application/problem+json");
        if (has("/v1/account/devices/current") && r.method == lantern::Method::delete_) return sign_out(h, access);
        if (has("/v1/messages") && with_messages(m)) {
            if (!right) return refuse(h, 403, "forbidden");
            const std::string what = path.substr(path.find("/v1/messages") + std::string_view("/v1/messages").size());
            const auto        said = messages::handle(r.method == lantern::Method::post ? "POST" : r.method == lantern::Method::delete_ ? "DELETE" : "GET",
                                                      what.substr(0, what.find('?')), body_of(r));
            return said.status >= 400 ? refuse(h, said.status, "not_found") : answer(h, said.status, said.body, said.type);
        }
        if (has("/v1/telemetry") && with_sharing(m)) {
            const std::string what = path.substr(path.find("/v1/telemetry") + std::string_view("/v1/telemetry").size());
            const auto        said = telemetry::handle(r.method == lantern::Method::put ? "PUT" : r.method == lantern::Method::delete_ ? "DELETE" : "GET",
                                                       what.substr(0, what.find('?')), body_of(r));
            return answer(h, said.status, said.body, said.status < 400 ? JSON : "application/problem+json");
        }
        if (has("/v1/account")) {
            nlohmann::json views = nlohmann::json::object();
            if (with_messages(m)) {
                nlohmann::json kept = messages::state(), asked;
                if (r.method == lantern::Method::patch && json_util::parse(body_of(r), &asked) && asked.contains("views")) {
                    kept["views"] = asked["views"];
                    if (!kept.value("views", false)) kept.erase("seen");
                    messages::keep(kept);
                }
                views["views"] = kept.value("views", false);
            }
            nlohmann::json doc = { { "schema", 1 }, { "name", "Alex" }, { "state", "active" }, { "created", "2026-10-01T08:00:00Z" },
                                   { "scopes", scopes(true, m) },
                                   { "device", { { "id", "d_here" }, { "device", "PlayGuard" }, { "created", "2026-10-01T08:00:00Z" },
                                                 { "bound", false }, { "scopes", scopes(right, m) }, { "current", true } } },
                                   { "totals", { { "devices", 1 } } } };
            doc.update(views);
            return answer(h, 200, doc.dump());
        }
        if (has(BACKUPS)) return may ? backups(r, h, path.substr(path.find(BACKUPS) + std::string(BACKUPS).size()), m) : refuse(h, 403, "forbidden");
        return refuse(h, 404, "not_found");
    }

  private:
    lantern::ServerTrust& trust_;

    static nlohmann::json scopes(bool all, const std::string& m)
    {
        nlohmann::json s = nlohmann::json::array({ "account" });
        if (all && m != "off") s.push_back("app_backups");
        if (all && with_messages(m)) s.push_back("messages");
        return s;
    }

    static nlohmann::json suspension_said()
    {
        std::string    text;
        nlohmann::json said;
        if (!paths::read_file(dir() + "/suspended", text) || !json_util::parse(text, &said) || !said.is_object()) return {};
        return said;
    }

    // Nothing but the messages stays of a suspended access, and only when the server leaves them open.
    static void suspend(nlohmann::json& doc, nlohmann::json why, bool talks)
    {
        doc["account"]["state"]  = "frozen";
        doc["account"]["scopes"] = talks ? nlohmann::json::array({ "messages" }) : nlohmann::json::array();
        for (const char* closed : { "library", "account", "app_backups", "telemetry" })
            if (doc["features"].contains(closed)) doc["features"][closed] = 0;
        if (!talks) doc["features"].erase("messages");
        if (!why.is_object()) return;
        why.erase("messages");
        why["of"] = "account";
        doc["account"]["suspension"] = std::move(why);
    }

    static std::string body_of(const lantern::Request& r) { return { reinterpret_cast<const char*>(r.body.data()), r.body.size() }; }

    // The accesses it gave and that were not withdrawn are state.json's
    // `devices`, as its list would show them.
    static bool withdrawn(const std::string& access)
    {
        const nlohmann::json kept = messages::state();
        const auto           gone = kept.find("withdrawn");
        return gone != kept.end() && std::ranges::find(*gone, nlohmann::json(access)) != gone->end();
    }

    static lantern::Result<void> sign_out(lantern::ResponseHandler& h, const std::string& access)
    {
        nlohmann::json kept = messages::state();
        kept["withdrawn"].push_back(access);
        telemetry::erase(&kept);
        if (kept.contains("devices"))
            std::erase_if(kept["devices"].get_ref<nlohmann::json::array_t&>(), [&](const nlohmann::json& d) { return d["token"] == access; });
        messages::keep(kept);
        return answer(h, 204, "");
    }

    static nlohmann::json handshake(bool signed_in, bool right, const std::string& m)
    {
        const bool     may = right && m != "off";
        nlohmann::json doc = { { "schema", 1 }, { "uid", UID }, { "name", NAME }, { "base", "/api/lantern" }, { "versions", { 1 } },
                               { "platforms", { "switch" } },
                               { "features", { { "library", 1 }, { "pairing", 1 }, { "account", signed_in ? 1 : 0 }, { "app_backups", may ? 1 : 0 } } },
                               { "limits", { { "page_size", 500 }, { "app_backup_size", 8388608 }, { "app_backups_kept", 10 },
                                             { "app_backups_new", m != "closed" } } } };
        if (const std::string asked = asked_of_backups(); !asked.empty()) doc["limits"]["app_backup_parts"] = asked;
        if (!signed_in) doc["account"] = { { "state", "anonymous" }, { "scopes", nlohmann::json::array() }, { "bound", false } };
        else doc["account"] = { { "state", "active" }, { "scopes", scopes(right, m) }, { "bound", false } };
        if (signed_in && with_messages(m)) {
            doc["features"]["messages"] = 1;
            doc["limits"].update(messages::limits());
        }
        if (requires_some(m)) doc["asks"] = asks(m);
        if (!asked_of_services().empty()) doc["asks"]["services"] = services_asked();
        if (signed_in && with_sharing(m)) {
            doc["features"]["telemetry"] = 1;
            doc["telemetry"] = telemetry::offer();
            doc["limits"].update(telemetry::limits());
        }
        return doc;
    }

    static lantern::Result<void> pair(const lantern::Request& r, lantern::ResponseHandler& h)
    {
        s_asked = 0;
        if (!json_util::parse(body_of(r), &s_pairing) || !s_pairing.is_object()) s_pairing = nlohmann::json::object();
        const std::string page = std::string(ORIGIN) + "/pair";
        return answer(h, 200, nlohmann::json{ { "schema", 1 }, { "code", "KQ4M-7TXD" }, { "verify", page }, { "verify_complete", page + "?code=KQ4M-7TXD" },
                                              { "poll", "/api/lantern/v1/pairing/p_sim" }, { "interval", 1 }, { "expires", 600 } }.dump());
    }

    // Approved by itself, after the time it takes to look at the code.
    static lantern::Result<void> poll(lantern::ResponseHandler& h, const std::string& m)
    {
        if (requires_some(m)) {
            const std::string said = pairing_said();
            const int         left = std::max(0, 600 - 2 * ++s_asked);
            if (said == "refused" || said == "expired")
                return answer(h, 410, nlohmann::json{ { "schema", 1 }, { "status", 410 }, { "code", "gone" }, { "pairing", said } }.dump(), "application/problem+json");
            if (said == "waiting" || said == "seen" || s_asked < 6)
                return answer(h, 202, nlohmann::json{ { "schema", 1 }, { "state", said.empty() ? (s_asked < 3 ? "waiting" : "seen") : said }, { "expires", left } }.dump());
        } else if (++s_asked < 3) return answer(h, 202, "");
        const std::string before = dir() + "/signed_in";
        const bool        first = !paths::exists_or_pending(before);
        if (paths::ensure_dir(dir())) (void)paths::atomic_write(before, "1");
        const bool     old = m.ends_with("old") && first;
        nlohmann::json kept = messages::state();
        const int      given = (int)json_util::integer_or(kept, "given") + 1;
        const std::string access = "sim-token-" + std::to_string(given) + (old ? std::string(BEFORE) : "");
        kept["given"] = given;
        kept["devices"].push_back({ { "token", access }, { "device", json_util::string_at(s_pairing, "device") }, { "app", s_pairing.value("app", nlohmann::json()) } });
        messages::keep(kept);
        return answer(h, 200, nlohmann::json{ { "schema", 1 }, { "token", access }, { "scopes", scopes(!old, m) }, { "bound", false } }.dump());
    }

    // `rest`: "?homebrew=…" for the list, "/<homebrew>" or "/<homebrew>/<id>".
    static lantern::Result<void> backups(const lantern::Request& r, lantern::ResponseHandler& h, const std::string& rest, const std::string& m)
    {
        const size_t      slash = rest.find('/', 1);
        const std::string id = slash == std::string::npos ? "" : rest.substr(slash + 1, rest.find('?', slash) - slash - 1);
        const std::vector<Kept> all = kept();
        if (r.method == lantern::Method::post) {
            if (m == "closed") return refuse(h, 403, "forbidden");
            std::string bytes((size_t)r.source_size, '\0');
            if (!r.source) return refuse(h, 400, "bad_request");
            // In pieces, as a socket takes them: the app says how far it is.
            // PLAYGUARD_SIM_LANTERN_SLOW: ms per piece, for that to be seen.
            const char*  slow = std::getenv("PLAYGUARD_SIM_LANTERN_SLOW");
            const size_t step = std::max<size_t>(bytes.size() / 20, 1);
            for (size_t at = 0; at < bytes.size(); at += step) {
                const std::span<char> piece = std::span(bytes).subspan(at, std::min(step, bytes.size() - at));
                if (auto read = r.source->read(at, std::as_writable_bytes(piece)); !read) return read;
                if (slow) std::this_thread::sleep_for(std::chrono::milliseconds(std::atoi(slow)));
            }
            const std::string how = header_of(r, "Lantern-Save-Encryption");
            const size_t      key = how.find("key_id=");
            if (key == std::string::npos) return refuse(h, 422, "not_encrypted");
            const std::string told = header_of(r, "Lantern-App-Backup-Parts");
            if (asked_of_backups() == "required" && told.empty()) return refuse(h, 403, "forbidden");
            int next = 1;
            for (const Kept& k : all) next = std::max(next, std::atoi(k.id.c_str() + 2) + 1);
            char name[16];
            std::snprintf(name, sizeof name, "b_%03d", next);
            const Kept one{ dir() + "/" + name + "." + how.substr(key + 7) + ".bak", name, how.substr(key + 7) };
            std::string why;
            if (!paths::ensure_dir(dir()) || !paths::atomic_write(one.file, bytes, &why)) return refuse(h, 500, "storage");
            if (!told.empty()) (void)paths::atomic_write(dir() + "/told", told + " " + header_of(r, "Lantern-App-Version"));
            nlohmann::json said = entry(one);
            said["schema"] = 1;
            return answer(h, 201, said.dump());
        }
        if (r.method == lantern::Method::delete_) {
            for (const Kept& k : all)
                if (id.empty() || k.id == id) std::remove(k.file.c_str());
            return answer(h, 204, "");
        }
        if (id.empty()) {
            nlohmann::json items = nlohmann::json::array();
            for (const Kept& k : all) items.push_back(entry(k));
            return answer(h, 200, nlohmann::json{ { "schema", 1 }, { "items", items }, { "total", items.size() }, { "next", nullptr } }.dump());
        }
        for (const Kept& k : all) {
            std::string bytes;
            if (k.id != id || !paths::read_file(k.file, bytes)) continue;
            const std::string range = header_of(r, "Range");   // a restore in part (SPEC.md § 9.5)
            if (range.empty()) return answer(h, 200, bytes, "application/octet-stream");
            unsigned long long first = 0, last = 0;
            if (std::sscanf(range.c_str(), "bytes=%llu-%llu", &first, &last) != 2 || first > last || first >= bytes.size())
                return refuse(h, 416, "range_not_satisfiable");
            last = std::min<unsigned long long>(last, bytes.size() - 1);
            (void)paths::atomic_write(dir() + "/ranged", range);   // tools/desktop_smoke.py looks for it
            const std::string piece = bytes.substr((size_t)first, (size_t)(last - first + 1));
            const std::string of = "bytes " + std::to_string(first) + "-" + std::to_string(last) + "/" + std::to_string(bytes.size());
            if (!h.on_status(206) || !h.on_header("Content-Type", "application/octet-stream") ||
                !h.on_header("Content-Length", std::to_string(piece.size())) || !h.on_header("Content-Range", of))
                return {};
            (void)h.on_body(std::as_bytes(std::span(piece)));
            return {};
        }
        return refuse(h, 404, "not_found");
    }

    static lantern::Result<void> refuse(lantern::ResponseHandler& h, int status, const char* code)
    {
        return answer(h, status, nlohmann::json{ { "schema", 1 }, { "type", "about:blank" }, { "title", "Refused" }, { "status", status }, { "code", code } }.dump(),
                      "application/problem+json");
    }

    static lantern::Result<void> answer(lantern::ResponseHandler& h, int status, const std::string& body, const char* type = JSON, int retry = 0)
    {
        if (!h.on_status((std::uint16_t)status) || !h.on_header("Content-Type", type) || !h.on_header("Content-Length", std::to_string(body.size())))
            return {};
        if (retry && !h.on_header("Retry-After", std::to_string(retry))) return {};
        if (!body.empty()) (void)h.on_body(std::as_bytes(std::span(body)));
        return {};
    }
};
}   // namespace

bool available()
{
#ifdef __EMSCRIPTEN__
    return true;
#else
    return sim_env("PLAYGUARD_SIM_LANTERN") != nullptr;
#endif
}

void install()
{
    if (available()) lantern_kit::set_sim({ .transport = [](lantern::ServerTrust& trust) { return std::make_unique<Shelf>(trust); }, .store = nullptr, .found = found });
}

std::vector<lantern_kit::Found> found()
{
    if (mode() == "down") return {};
    return { { UID, NAME, ORIGIN } };
}

}   // namespace sim_lantern

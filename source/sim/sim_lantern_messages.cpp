// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "sim/sim_lantern_messages.hpp"

#include <algorithm>
#include <ctime>
#include <utility>
#include <vector>

#include "sim/sim_shots.h"
#include "util/json_util.hpp"
#include "util/paths.hpp"
#include "util/sha256.hpp"

namespace sim_lantern::messages
{

namespace
{
using nlohmann::json;

constexpr const char* GAME = "0100A1B2C3D41000";   // Island Builders (sim_games.c), and its picture
constexpr long        HOUR = 3600, DAY = 24 * HOUR;

std::string dir() { return paths::data_dir() + "/sim_lantern"; }

std::string stamp(long from_now)
{
    const std::time_t t = std::time(nullptr) + from_now;
    char              text[32] = "";
    std::tm           tm{};
    if (gmtime_r(&t, &tm)) std::strftime(text, sizeof text, "%Y-%m-%dT%H:%M:%SZ", &tm);
    return text;
}

const std::string& picture_sha()
{
    static const std::string sha = [] {
        Sha256 sum;
        sum.update(std::string_view(reinterpret_cast<const char*>(SIM_SHOT_1_1), sizeof(SIM_SHOT_1_1)));
        return sum.hex();
    }();
    return sha;
}

json run(const char* text, bool bold = false)
{
    json r = { { "text", text } };
    if (bold) r["bold"] = true;
    return r;
}
json heading(const char* text) { return { { "kind", "heading" }, { "runs", json::array({ run(text) }) } }; }
json paragraph(std::vector<json> runs) { return { { "kind", "paragraph" }, { "runs", std::move(runs) } }; }
json list(std::vector<const char*> items)
{
    json all = json::array();
    for (const char* text : items) all.push_back(json::object({ { "runs", json::array({ run(text) }) } }));
    return { { "kind", "list" }, { "items", all } };
}

// The body an older client shows: the blocks' text, as § 5.9 writes it.
std::string plain(const json& rich)
{
    std::string out;
    const auto  words = [&](const json& runs) {
        for (const json& r : runs) out += r["text"].get<std::string>();
    };
    for (const json& block : rich) {
        if (!out.empty()) out += "\n\n";
        if (block["kind"] != "list") {
            words(block["runs"]);
            continue;
        }
        bool first = true;
        for (const json& item : block["items"]) {
            out += std::exchange(first, false) ? "- " : "\n- ";
            words(item["runs"]);
        }
    }
    return out;
}

json written(const char* id, const char* level, const char* display, long since, const json& rich, const json& actions = json::array())
{
    json m = { { "id", id }, { "from", "server" }, { "announcement", true }, { "level", level }, { "author", "Camille" }, { "created", stamp(-since) },
               { "body", plain(rich) }, { "rich", rich }, { "display", display } };
    if (std::string_view(display) != "list") m["expires"] = stamp(14 * DAY);
    if (!actions.empty()) m["actions"] = actions;
    return m;
}

// The newest first.
json all(const json& kept)
{
    json poster = written("m_50", "info", "poster", HOUR,
                          { heading("Island night this Saturday"),
                            paragraph({ run("The shelf stays open until "), run("11 p.m.", true), run(" for everyone who builds with us on Island Builders.") }),
                            list({ "Bring the island you are proud of", "Friends and family are welcome" }) },
                          { { { "kind", "open_title" }, { "platform", "switch" }, { "title_id", GAME }, { "name", "Island Builders" } },
                            { { "kind", "link" }, { "url", "https://shelf.example.org/saturday" }, { "label", "The programme" } },
                            { { "kind", "answer" },
                              { "choices", { { { "id", "yes" }, { "label", "I will be there" } }, { { "id", "no" }, { "label", "Not this time" } } } } } });
    poster["image"] = { { "url", "https://192.168.1.20:8443/api/lantern/v1/messages/images/" + picture_sha() }, { "sha256", picture_sha() }, { "type", "image/jpeg" },
                        { "width", 1280 }, { "height", 720 }, { "size", sizeof(SIM_SHOT_1_1) } };
    // Two buttons PlayGuard has nothing for, and one it has.
    json important = written("m_49", "important", "banner", 5 * HOUR,
                             { heading("The shelf is off on Thursday evening"), paragraph({ run("A new disk goes in. It is back on Friday morning, and nothing of yours moves.") }) },
                             { { { "kind", "get_title" }, { "platform", "switch" }, { "title_id", GAME }, { "name", "Island Builders" } },
                               { { "kind", "open_screen" }, { "screen", "requests" } },
                               { { "kind", "open_screen" }, { "screen", "updates" } } });
    json brief = written("m_48", "info", "brief", 9 * HOUR, json::array({ paragraph({ run("The photos of the last evening are on the shelf.") }) }));
    // The answer to a game request, as lantern-bridge writes it: the game without its name.
    json quiet = written("m_46", "quiet", "list", 3 * DAY, { heading("Island Builders: added"), paragraph({ run("The game you asked for is in the library.") }) },
                         json::array({ { { "kind", "open_title" }, { "platform", "switch" }, { "title_id", GAME } } }));
    quiet.erase("announcement");
    quiet["subject"] = { { "kind", "title" }, { "platform", "switch" }, { "title_id", GAME } };
    json reply = { { "id", "m_45" }, { "from", "server" }, { "level", "info" }, { "author", "Camille" }, { "created", stamp(-4 * DAY) },
                   { "body", "Your backup went through, all is well." } };
    json mine = { { "id", "m_44" }, { "from", "account" }, { "device", "PlayGuard" }, { "created", stamp(-4 * DAY - HOUR) },
                  { "body", "Hello! Did my backup arrive?" } };
    json out = json::array();
    if (const auto sent = kept.find("sent"); sent != kept.end())
        for (auto it = sent->rbegin(); it != sent->rend(); ++it) out.push_back(*it);
    for (json* m : { &poster, &important, &brief, &quiet, &reply, &mine }) out.push_back(std::move(*m));

    const auto within = [&](const char* list, const json& id) {
        const auto it = kept.find(list);
        return it != kept.end() && std::ranges::find(*it, id) != it->end();
    };
    std::erase_if(out.get_ref<json::array_t&>(), [&](const json& m) { return within("removed", m["id"]); });
    for (json& m : out) {
        if (m["from"] != "server") continue;
        m["read"] = m["id"] == "m_45" || within("read", m["id"]);
        const auto chosen = kept.find("chosen");
        if (!m.contains("actions") || chosen == kept.end() || !chosen->contains(m["id"].get<std::string>())) continue;
        for (json& a : m["actions"])
            if (a["kind"] == "answer") a["chosen"] = (*chosen)[m["id"].get<std::string>()];
    }
    return out;
}

void add(json& kept, const char* list, const json& id)
{
    json& all = kept[list];
    if (std::ranges::find(all, id) == all.end()) all.push_back(id);
}

Answer marked(json kept, const json& asked)
{
    if (const auto up_to = asked.find("up_to"); up_to != asked.end() && up_to->is_string()) {
        bool older = false;
        for (const json& m : all(kept)) {
            older = older || m["id"] == *up_to;
            if (older && m["from"] == "server") add(kept, "read", m["id"]);
        }
    }
    if (const auto seen = asked.find("seen"); seen != asked.end() && kept.value("views", false))
        for (const json& id : *seen) add(kept, "seen", id);
    keep(kept);
    return { 204 };
}
}   // namespace

json limits()
{
    return { { "message_size", 2000 }, { "message_levels", { "quiet", "info", "important" } }, { "message_displays", { "list", "brief", "banner", "poster" } },
             { "message_actions", { "open_title", "open_homebrew", "get_title", "open_screen", "answer", "link" } }, { "message_rich", 64 },
             { "message_image", 524288 }, { "message_views", true } };
}

json state()
{
    std::string text;
    json        kept;
    if (!paths::read_file(dir() + "/state.json", text) || !json_util::parse(text, &kept) || !kept.is_object()) return json::object();
    return kept;
}

void keep(const json& state)
{
    std::string why;
    if (paths::ensure_dir(dir())) (void)paths::atomic_write(dir() + "/state.json", state.dump(1), &why);
}

Answer handle(std::string_view method, const std::string& rest, const std::string& body)
{
    json kept = state(), asked;
    if (!json_util::parse(body, &asked) || !asked.is_object()) asked = json::object();
    if (rest == "/images/" + picture_sha())
        return { 200, std::string(reinterpret_cast<const char*>(SIM_SHOT_1_1), sizeof(SIM_SHOT_1_1)), "image/jpeg" };
    if (rest.empty() && method == "GET") {
        const json items = all(kept);
        const auto unread = std::ranges::count_if(items, [](const json& m) { return m.contains("read") && !m["read"]; });
        return { 200, json{ { "schema", 1 }, { "items", items }, { "unread", unread }, { "next", nullptr } }.dump() };
    }
    if (rest.empty() && method == "POST") {
        const json m = { { "id", "m_" + std::to_string(60 + (kept.contains("sent") ? kept["sent"].size() : 0)) }, { "from", "account" }, { "device", "PlayGuard" },
                         { "created", stamp(0) }, { "body", json_util::string_at(asked, "body") } };
        kept["sent"].push_back(m);
        keep(kept);
        json said = m;
        said["schema"] = 1;
        return { 201, said.dump() };
    }
    if (rest == "/read" && method == "POST") return marked(std::move(kept), asked);
    const std::string id = rest.empty() ? "" : rest.substr(1, rest.find('/', 1) - 1);
    if (rest.ends_with("/answer")) {
        kept["chosen"][id] = json_util::string_at(asked, "choice");
        keep(kept);
        return { 204 };
    }
    if (method == "DELETE" && !id.empty()) {
        add(kept, "removed", id);
        keep(kept);
        return { 204 };
    }
    return {};
}

}   // namespace sim_lantern::messages

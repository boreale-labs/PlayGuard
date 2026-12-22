// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/profile_privacy.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <map>
#include <mutex>
#include <string_view>

#include <aurore/cadran/util/text.hpp>
#include <aurore/extern/nlohmann/json.hpp>

#include "util/outgoing.hpp"
#include "util/profiles.hpp"

namespace profile_privacy
{

namespace
{
using std::string_view;
constexpr size_t npos = string_view::npos;
constexpr string_view JSON = ".json", MARK = "<profile-";

std::mutex                 s_mutex;
std::map<std::string, int> s_numbers;   // by key(), for the whole run: every file of a report agrees
bool                       s_listed = false;
int                        s_last = 0;

// One key for a profile's name and its file ("École", "Ecole", "ecole").
std::string key(string_view name)
{
    const std::string given(name), stem = profiles::file_stem(given);
    return text::lower_ascii(stem.empty() ? given : stem);
}

int number(string_view name)
{
    const std::lock_guard<std::mutex> lock(s_mutex);
    if (!s_listed) {
        // The saved ones first, in the order of the list: the same numbers from
        // one run to the next, and one for a file whose name was changed by hand.
        s_listed = true;
        for (const profiles::Profile& p : profiles::list()) {
            const int n = s_numbers.try_emplace(key(p.file), s_last + 1).first->second;
            s_last = std::max(s_last, n);
            s_numbers.try_emplace(key(p.name), n);
        }
    }
    const auto [it, added] = s_numbers.try_emplace(key(name), s_last + 1);
    if (added) s_last++;
    return it->second;
}

bool marked(string_view name)
{
    if (!name.starts_with(MARK) || !name.ends_with('>')) return false;
    const string_view n = name.substr(MARK.size(), name.size() - MARK.size() - 1);
    return !n.empty() && std::ranges::all_of(n, [](unsigned char c) { return std::isdigit(c) != 0; });
}

std::string mark(string_view name)
{
    if (name.empty() || marked(name)) return std::string(name);
    return std::string(MARK) + std::to_string(number(name)) + ">";
}

// A file's name, with its extension or not: the extension stays.
std::string mark_file(string_view file)
{
    const bool json = file.ends_with(JSON);
    if (json) file.remove_suffix(JSON.size());
    return mark(file) + std::string(json ? JSON : "");
}

// line[from, to) is a name.
std::string with_mark(string_view line, size_t from, size_t to, std::string (*as)(string_view) = mark)
{
    return std::string(line.substr(0, from)) + as(line.substr(from, to - from)) + std::string(line.substr(to));
}

// From the first quote at `from` or after to the last one of the line: a name
// may hold quotes itself ("l'été"). No closing quote: to the end.
std::string in_quotes(const std::string& line, size_t from, char quote)
{
    const size_t open = line.find(quote, from);
    if (open == npos) return line;
    const size_t close = line.rfind(quote);
    return with_mark(line, open + 1, close > open ? close : line.size());
}

// util/profiles.cpp's lines: what comes before the file's name and after it.
struct Phrase
{
    string_view before, after;
    bool        to_end;   // `after` ends the line
};
constexpr std::array<Phrase, 8> PHRASES = { {
    { "profile file ", " cannot be read, ignored", true },
    { "profile file ", " is damaged or incomplete, ignored", true },
    { "profile saved: ", "", true },
    { "profile removed: ", "", true },
    { "profile ", " not removed", true },
    { "profile ", " read", true },
    { "profile ", " not written", false },
    { "", " is from a newer version", false },
} };

std::string profiles_line(const std::string& line, size_t at)
{
    const string_view all = line, said = all.substr(at);
    for (const string_view start : { "profile '", "saving profile '", "delete asked for '" })
        if (said.starts_with(start)) return in_quotes(line, at, '\'');
    constexpr string_view RENAMED = "profile renamed: ", TO = " -> ";
    if (said.starts_with(RENAMED)) {
        const size_t from = at + RENAMED.size(), to = line.find(TO, from);
        if (to == npos) return with_mark(line, from, line.size());
        return with_mark(with_mark(line, to + TO.size(), line.size()), from, to);
    }
    for (const Phrase& p : PHRASES) {
        if (!said.starts_with(p.before)) continue;
        const size_t from = at + p.before.size();
        const size_t to = p.to_end ? (said.ends_with(p.after) ? line.size() - p.after.size() : npos) : line.rfind(p.after);
        if (to != npos && to > from) return with_mark(line, from, to, mark_file);
    }
    return line;
}

// "order profile=<payload> received, policy ask" (action/sync_orders.cpp).
std::string order_line(const std::string& line, size_t at)
{
    constexpr string_view ORDER = "profile=";
    const size_t found = line.find(ORDER, at);
    if (found == npos) return line;
    const size_t from = found + ORDER.size();
    size_t to = 0;   // the last of them: a payload may hold one itself
    for (const string_view after : { " -> ", " (kind ", " received, policy ", " imported (change " })
        if (const size_t end = line.rfind(after); end != npos && end >= from) to = std::max(to, end);
    return with_mark(line, from, to ? to : line.size());
}

// Where the text of a journal line starts, and its module: "12:00:00.000 I tab …",
// the time and what comes before it as they are.
size_t text_at(string_view line, string_view* module)
{
    constexpr size_t WORDS = 4;   // a date, a time, an indent before the level
    size_t at = 0;
    for (size_t w = 0; w < WORDS; w++) {
        at = line.find_first_not_of(' ', at);
        if (at == npos) return npos;
        const size_t end = line.find(' ', at);
        if (end == npos) return npos;
        if (end - at == 1 && string_view("EWIDV").contains(line[at])) {
            const size_t next = line.find(' ', end + 1);
            if (next == npos) return npos;
            *module = line.substr(end + 1, next - end - 1);
            return next + 1;
        }
        at = end;
    }
    return npos;
}

std::string journal_line(const std::string& line)
{
    string_view module;
    const size_t at = text_at(line, &module);
    if (at == npos) return line;
    if (module == "profile" || module == "schedule") return in_quotes(line, at, '"');
    if (module == "profiles") return profiles_line(line, at);
    if (module == "sync") return order_line(line, at);
    if (module == "tab")
        for (const string_view before : { "today: profile button now '", ", profile '" })
            if (const size_t found = line.find(before, at); found != npos) return in_quotes(line, found, '\'');
    return line;
}

// config.json: "schedule_name": "…", "schedule_file": "…".
std::string settings(std::string line)
{
    for (const string_view name : { "\"schedule_name\"", "\"schedule_file\"" }) {
        size_t at = line.find(name);
        if (at == npos) continue;
        at = line.find_first_not_of(" \t", at + name.size());
        if (at == npos || line[at] != ':') continue;
        at = line.find_first_not_of(" \t", at + 1);
        if (at == npos || line[at] != '"') continue;
        size_t end = at + 1;
        while (end < line.size() && line[end] != '"') end += line[end] == '\\' ? 2 : 1;
        end = std::min(end, line.size());
        const std::string raw = line.substr(at + 1, end - at - 1);
        const nlohmann::json value = nlohmann::json::parse("\"" + raw + "\"", nullptr, false);
        line.replace(at + 1, end - at - 1, mark(value.is_string() ? value.get<std::string>() : raw));
    }
    return line;
}

// A path: ".../profiles/<file>.json".
std::string file_paths(std::string line)
{
    constexpr string_view FOLDER = "/profiles/";
    for (size_t at = line.find(FOLDER); at != npos; at = line.find(FOLDER, at)) {
        at += FOLDER.size();
        const size_t end = line.find(JSON, at);
        if (end == npos) break;
        line = with_mark(line, at, end);
    }
    return line;
}
}   // namespace

std::string hide(const std::string& text)
{
    std::string out;
    out.reserve(text.size());
    for (size_t at = 0; at < text.size();) {
        const size_t nl = std::min(text.find('\n', at), text.size());
        const bool cr = nl > at && text[nl - 1] == '\r';
        const std::string line = text.substr(at, nl - at - (cr ? 1 : 0));
        out += file_paths(settings(journal_line(line)));
        if (cr) out += '\r';
        if (nl < text.size()) out += '\n';
        at = nl + 1;
    }
    return out;
}

void install() { outgoing::add_rule(hide); }

}   // namespace profile_privacy

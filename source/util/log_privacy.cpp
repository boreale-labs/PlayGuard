// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/log_privacy.hpp"

#include <algorithm>
#include <string_view>

#include "util/klog.hpp"
#include "util/log_files.hpp"
#include "util/paths.hpp"

namespace log_privacy
{

namespace
{
constexpr size_t SERIAL_LETTERS = 3, SERIAL_DIGITS = 11;
constexpr size_t CONSOLE_ID = 8, ACCOUNT_UID = 32, GIST_ID_MIN = 20;

// ASCII only, whatever the locale.
bool digit(char c) { return c >= '0' && c <= '9'; }
bool upper(char c) { return c >= 'A' && c <= 'Z'; }
bool alnum(char c) { return digit(c) || upper(c) || (c >= 'a' && c <= 'z'); }
bool hex(char c) { return digit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }

// `word`: a run of letters and digits; `after`: the line from its end.
bool is_serial(std::string_view word, std::string_view after)
{
    const std::string_view number = word.substr(std::min(SERIAL_LETTERS, word.size()));
    const bool blanked = number.find_first_not_of('0') == std::string_view::npos;
    if (word.size() == SERIAL_LETTERS + SERIAL_DIGITS && std::all_of(word.begin(), word.begin() + SERIAL_LETTERS, upper) &&
        std::all_of(number.begin(), number.end(), digit))
        return !blanked;
    // Another form of serial: known by the backup it names.
    return (after.starts_with("_PRODINFO") || after.starts_with("_BISKEYS")) && !blanked &&
           std::any_of(word.begin(), word.end(), digit);
}

bool is_id(std::string_view word, std::string_view before, std::string_view line)
{
    if (word.size() < CONSOLE_ID || !std::all_of(word.begin(), word.end(), hex)) return false;
    if (word.size() == CONSOLE_ID) {
        if (line.contains("console id") || line.contains("link.conf says")) return true;
        // A topic: "<prefix>/<console id>/…".
        if (!before.ends_with('/')) return false;
        before.remove_suffix(1);
        return before.ends_with("boreale") || before.ends_with("playguard");
    }
    if (word.size() == ACCOUNT_UID && line.contains("account")) return true;
    return word.size() >= GIST_ID_MIN && before.contains("gist.github.com/");
}

void hide_line(std::string_view line, std::string& out)
{
    for (size_t at = 0; at < line.size();) {
        size_t end = at;
        while (end < line.size() && alnum(line[end])) end++;
        if (end == at) {
            out += line[at++];
            continue;
        }
        const std::string_view word = line.substr(at, end - at);
        if (is_serial(word, line.substr(end))) out += "<serial>";
        else if (is_id(word, line.substr(0, at), line)) out += "<id>";
        else out += word;
        at = end;
    }
}

bool clean_file(const std::string& path)
{
    std::string text;
    if (!paths::file_exists(path) || !paths::read_file(path, text)) return false;
    const std::string clean = hide(text);
    if (clean == text) return false;
    std::string why;
    if (paths::atomic_write(path, clean, &why)) return true;
    klog::warn("logs", "{} not cleaned: {}", path, why);
    return false;
}
}   // namespace

std::string hide(const std::string& text)
{
    std::string out;
    out.reserve(text.size());
    const std::string_view all = text;
    for (size_t at = 0; at < all.size();) {
        const size_t nl = all.find('\n', at);
        const size_t end = nl == std::string_view::npos ? all.size() : nl + 1;
        hide_line(all.substr(at, end - at), out);
        at = end;
    }
    return out;
}

size_t clean_logs(const std::string& reports, const std::string& crashes, const std::string& sessions,
                  const std::string& current)
{
    size_t cleaned = 0;
    for (const std::string& name : log_files::list(reports, log_files::REPORT)) cleaned += clean_file(reports + "/" + name);
    for (const std::string& name : log_files::list(crashes, log_files::CRASH)) cleaned += clean_file(crashes + "/" + name);
    for (const std::string& name : log_files::list(sessions, log_files::SESSION)) {
        if (name == current) continue;
        cleaned += clean_file(sessions + "/" + name);
        for (unsigned part = 1; part <= log_files::MAX_PARTS; part++)
            cleaned += clean_file(sessions + "/" + name + "." + std::to_string(part));
    }
    return cleaned;
}

}   // namespace log_privacy

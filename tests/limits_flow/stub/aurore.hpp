// A stand-in for <aurore.hpp> in the limits_flow suite: the flows under test
// take its logger, its texts (kept as their key) and a dialog nobody answers.
#pragma once

#include <format>
#include <functional>
#include <string>

namespace aurore
{
struct Logger
{
    template <class... A> static void error(std::format_string<A...>, A&&...) {}
    template <class... A> static void warning(std::format_string<A...>, A&&...) {}
    template <class... A> static void info(std::format_string<A...>, A&&...) {}
    template <class... A> static void debug(std::format_string<A...>, A&&...) {}
    template <class... A> static void verbose(std::format_string<A...>, A&&...) {}
};
template <class... A> std::string getStr(const std::string& key, A&&...) { return key; }
inline void sync(const std::function<void()>& f) { f(); }
struct Dialog
{
    void addButton(const std::string&, const std::function<void()>&) {}
    void setCancelable(bool) {}
    void open() {}
};
namespace literals
{
inline std::string operator""_i18n(const char* s, size_t n) { return std::string(s, n); }
}   // namespace literals
}   // namespace aurore

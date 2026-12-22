// A stand-in for <aurore.hpp> in the nintendo_dns suite: the file under test
// takes nothing of Aurore but its logger, and the whole header drags in the
// graphics stack. The lines are kept (Logger::lines(), "I dns: …"), for the
// scenarios that count them.
#pragma once

#include <format>
#include <string>
#include <vector>

namespace aurore
{
struct Logger
{
    static std::vector<std::string>& lines()
    {
        static std::vector<std::string> kept;
        return kept;
    }
    template <class... A> static void error(std::format_string<A...> f, A&&... a) { keep('E', std::format(f, std::forward<A>(a)...)); }
    template <class... A> static void warning(std::format_string<A...> f, A&&... a) { keep('W', std::format(f, std::forward<A>(a)...)); }
    template <class... A> static void info(std::format_string<A...> f, A&&... a) { keep('I', std::format(f, std::forward<A>(a)...)); }
    template <class... A> static void debug(std::format_string<A...> f, A&&... a) { keep('D', std::format(f, std::forward<A>(a)...)); }
    template <class... A> static void verbose(std::format_string<A...> f, A&&... a) { keep('V', std::format(f, std::forward<A>(a)...)); }

  private:
    static void keep(char level, const std::string& text) { lines().push_back(std::string(1, level) + " " + text); }
};
}   // namespace aurore

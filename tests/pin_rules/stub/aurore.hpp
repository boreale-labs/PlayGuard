// A stand-in for <aurore.hpp> in the pin_rules suite: a logger that says
// nothing, texts kept as their key, a dialog that takes its last button (the
// one that does what was asked), and a window that never loses the focus.
#pragma once

#include <format>
#include <functional>
#include <string>
#include <vector>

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
struct View {};
struct Activity {};
struct Dialog
{
    std::vector<std::function<void()>> buttons;
    void addButton(const std::string&, std::function<void()> f) { buttons.push_back(std::move(f)); }
    void setCancelable(bool) {}
    void setLastFocusedView(View*) {}
    View* getView(const std::string&) { return nullptr; }
    void open()
    {
        const auto last = buttons.empty() ? std::function<void()>{} : buttons.back();
        buttons.clear();
        if (last) last();
    }
};
struct Application
{
    struct FocusEvent
    {
        void subscribe(const std::function<void(bool)>&) {}
    };
    static FocusEvent* getWindowFocusChangedEvent()
    {
        static FocusEvent e;
        return &e;
    }
    static void pushActivity(Activity* a) { delete a; }
};
namespace literals
{
inline std::string operator""_i18n(const char* s, size_t n) { return std::string(s, n); }
}   // namespace literals
}   // namespace aurore

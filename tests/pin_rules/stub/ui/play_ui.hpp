// The ui:: helpers of the flows the pin_rules suite runs: every question is
// answered yes, a picker takes the row the suite queued (its last one else),
// and saving the settings tells the suite, which watches what is written when.
#pragma once

#include <deque>
#include <functional>
#include <string>
#include <vector>

#include <aurore.hpp>

#include "util/pctl_ops_c.hpp"

namespace ui
{
extern std::deque<int> answers;   // the row each picker takes, in order
extern uint16_t typed;            // the minutes entered
bool save_config_now();           // the suite's

enum class Toast { Done };
namespace tab { inline constexpr int play_timer = 1; }
struct SameTime
{
    SameTime() {}
};
inline std::string today_date() { return "2026-12-21"; }   // a Monday
inline int today_weekday() { return 1; }
inline int week_first() { return 1; }
inline std::string day_name(int d) { return std::to_string(d); }
inline std::string day_name_in_text(int d) { return std::to_string(d); }
inline std::string day_short(int d) { return std::to_string(d); }
inline std::string days_summary(const uint16_t*) { return "week"; }
inline std::string fmt_limit(uint16_t m) { return std::to_string(m); }
inline std::string fmt_minutes(int m) { return std::to_string(m); }
inline std::string rc_text(Result rc, bool = true) { return std::to_string(rc); }
inline void info(const std::string&) {}
inline void notify(const std::string&) {}
inline void notify(const std::string&, Toast) {}
inline void error(const std::string&, const std::string& = "") {}
inline void error(const std::string&, Result, const std::string& = "") {}
inline void notify_result(Result, const std::string&, const std::string&) {}
inline void refuse(Result) {}
inline void refuse(const std::string&) {}
inline bool refuse_read_only() { return false; }
inline bool save_config(const std::string& = "") { return save_config_now(); }
inline void open_tab(int) {}
inline bool claim_start_screen(const char*) { return true; }
inline void confirm(const std::string&, const std::string&, const std::function<void()>& yes, const std::function<void()>& = nullptr, bool = false) { yes(); }
inline void on_cancel(aurore::Dialog*, const std::function<void()>&) {}
inline void prompt_minutes(const std::string&, uint16_t, const std::function<void(uint16_t)>& then) { then(typed); }
inline aurore::Dialog* dialog(const std::string&)
{
    static aurore::Dialog d;
    return &d;
}
inline void pick(const std::string&, const std::vector<std::string>& rows, int, const std::function<void(int)>& then, bool = true,
                 const std::vector<std::string>& = {})
{
    int row = (int)rows.size() - 1;
    if (!answers.empty()) {
        row = answers.front();
        answers.pop_front();
    }
    if (row >= 0 && row < (int)rows.size()) then(row);
}
}   // namespace ui

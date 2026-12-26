// The ui:: helpers the limits_flow suite's flows use: the date is the suite's,
// a picker answers what the suite queued, and a message is only its key.
#pragma once

#include <deque>
#include <functional>
#include <string>
#include <vector>

#include <aurore.hpp>

#include "util/pctl_ops_c.hpp"

namespace ui
{
extern std::string date;              // "YYYY-MM-DD"
extern int weekday;                   // 0 Sunday
extern std::deque<int> answers;       // the row each picker takes, in order
extern std::vector<std::string> said; // what the screen told

struct SameTime
{
    SameTime() {}
};
inline std::string today_date() { return date; }
inline int today_weekday() { return weekday; }
inline int week_first() { return 1; }
inline std::string day_name(int d) { return std::to_string(d); }
inline std::string day_name_in_text(int d) { return std::to_string(d); }
inline std::string fmt_limit(uint16_t m) { return std::to_string(m); }
inline std::string fmt_minutes(int m) { return std::to_string(m); }
inline std::string rc_text(Result rc, bool = true) { return std::to_string(rc); }
inline void info(const std::string& t) { said.push_back(t); }
inline void notify(const std::string& t) { said.push_back(t); }
inline void error(const std::string& t, const std::string& = "") { said.push_back(t); }
inline void error(const std::string& t, Result, const std::string& = "") { said.push_back(t); }
inline void notify_result(Result, const std::string&, const std::string& t) { said.push_back(t); }
inline void refuse(Result) { said.push_back("refused"); }
inline bool refuse_read_only() { return false; }
inline void save_config() {}
inline bool save_config_now() { return true; }
inline aurore::Dialog* dialog(const std::string&)
{
    static aurore::Dialog d;
    return &d;
}
inline void pick(const std::string&, const std::vector<std::string>& rows, int, const std::function<void(int)>& then, bool = true,
                 const std::vector<std::string>& = {})
{
    if (answers.empty()) return;
    const int row = answers.front();
    answers.pop_front();
    if (row < (int)rows.size()) then(row);
}
}   // namespace ui

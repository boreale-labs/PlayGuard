// The dialogs' look and the time wheel: the wheel takes 22:00.
#pragma once

#include <aurore.hpp>

#include <functional>
#include <string>
#include <vector>

namespace cadran
{
enum class Emphasis { PRIMARY };
template <class D> void style_dialog(D*, Emphasis) {}
struct TimeButton
{
    std::string label;
    std::function<void()> action;
};
inline void prompt_time(const std::string&, const std::vector<int>& times, int, const TimeButton&, const TimeButton&,
                        const std::function<void(int)>& then)
{
    then(times.back());
}
}   // namespace cadran

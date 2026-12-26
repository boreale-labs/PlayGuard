// What the PIN screen opens over: nothing here.
#pragma once

#include <string>

namespace pin_backdrop
{
inline void show(const std::string&) {}
inline std::string to_open() { return ""; }
inline std::string to_change() { return ""; }
inline std::string to_reveal() { return ""; }
}   // namespace pin_backdrop

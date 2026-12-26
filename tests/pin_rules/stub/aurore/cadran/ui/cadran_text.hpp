// The table of a question's days: only its rows.
#pragma once

#include <string>
#include <vector>

namespace cadran_text
{
using Rows = std::vector<std::vector<std::string>>;
inline std::string table(const Rows& rows) { return std::to_string(rows.size()); }
}   // namespace cadran_text

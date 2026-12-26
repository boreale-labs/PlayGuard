// The kit's texts, kept as their key.
#pragma once

#include <string>

namespace kit_text
{
template <class... A> std::string str(const std::string& key, A&&...) { return key; }
}   // namespace kit_text

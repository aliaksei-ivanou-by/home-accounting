#pragma once

#include <charconv>
#include <cmath>
#include <string>
#include <string_view>

namespace transaction_input {
inline bool parseAmount(std::string_view text, double& amount)
{
  if (text.empty()) return false;
  const auto end = text.data() + text.size();
  const auto result = std::from_chars(text.data(), end, amount, std::chars_format::fixed);
  return result.ec == std::errc{} && result.ptr == end && std::isfinite(amount) && amount > 0;
}

inline std::string accountName(const std::string& text)
{
  const auto first = text.find_first_not_of(" \t");
  if (first == std::string::npos) return {};
  return text.substr(first, text.find_last_not_of(" \t") - first + 1);
}
}

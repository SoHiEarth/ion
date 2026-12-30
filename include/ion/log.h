#pragma once
#include <string_view>
namespace ion::log {
void Info(std::string_view message);
void Warn(std::string_view message);
void Error(std::string_view message);
} // namespace ion::log

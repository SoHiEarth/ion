#ifndef ION_BASE_LOG_H
#define ION_BASE_LOG_H

#include <string_view>
namespace ion::log {
void Info(std::string_view message);
void Warn(std::string_view message);
void Error(std::string_view message);
}  // namespace ion::log

#endif  // ION_BASE_LOG_H

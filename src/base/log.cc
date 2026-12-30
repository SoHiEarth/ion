#include "ion/log.h"

#include <fmt/color.h>
#include <fmt/core.h>

namespace ion::log {
void Info(std::string_view message) {
  fmt::print(fmt::fg(fmt::color::lime), "[INFO] {}\n", message);
}

void Warn(std::string_view message) {
  fmt::print(fmt::fg(fmt::color::yellow), "[WARN] {}\n", message);
}

void Error(std::string_view message) {
  fmt::print(fmt::fg(fmt::color::red), "[ERROR] {}\n", message);
}
}  // namespace ion::log

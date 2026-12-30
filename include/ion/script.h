#ifndef ION_BASE_SCRIPT_H
#define ION_BASE_SCRIPT_H

#include <map>
#include <memory>
#include <string>

#include "world.h"

namespace ion::script {
namespace internal {
void RunScript(std::string_view script, std::string_view func = "main",
               const std::map<std::string, std::string>& parameters = {});
extern bool python_initialized;
}  // namespace internal

void Init();
void Update(const std::shared_ptr<World>& world);
void Quit();
}  // namespace ion::script

#endif  // ION_BASE_SCRIPT_H

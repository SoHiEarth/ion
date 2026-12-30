#ifndef ION_BASE_SYSTEMS_H
#define ION_BASE_SYSTEMS_H

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "ion/world.h"

namespace ion {
namespace systems {
enum class UpdatePhase { kPreUpdate, kUpdate, kLateUpdate };

enum class UpdateCondition { kAlways, kWhenPlaying, kWhenStopped };

struct SystemInfo {
  std::string name;
  UpdatePhase phase;
  UpdateCondition condition;
  std::function<void(std::shared_ptr<World>&)> function;
  bool enabled = true;
};

namespace internal {
extern std::vector<SystemInfo> systems;
extern bool is_playing;
}  // namespace internal

void RegisterSystem(const SystemInfo& info);
void UpdateSystems(std::shared_ptr<World>& world, UpdatePhase phase);
void SetSystemEnabled(const std::string& name, bool enabled);
std::vector<SystemInfo>& GetSystems();
bool GetState();
void SetState(bool playing);
}  // namespace systems
}  // namespace ion

#endif  // ION_BASE_SYSTEMS_H

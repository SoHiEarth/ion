#ifndef ION_BASE_PHYSICS_H
#define ION_BASE_PHYSICS_H

#include <box2d/box2d.h>

#include "ion/world.h"

namespace ion {
namespace physics {
namespace internal {
extern b2WorldId world;
}  // namespace internal
b2WorldId GetWorld();
void Init();
void Update(std::shared_ptr<World>&);
b2BodyId CreateBody(const std::shared_ptr<Transform>& transform);
bool BodyIsValid(b2BodyId body);
void Quit();
}  // namespace physics
}  // namespace ion

#endif  // ION_BASE_PHYSICS_H

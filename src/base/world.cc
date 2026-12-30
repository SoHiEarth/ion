#include "ion/world.h"

template <>
std::map<EntityID, std::shared_ptr<Transform>>&
World::GetComponentSet<Transform>() {
  return transforms_;
}

template <>
std::map<EntityID, std::shared_ptr<Renderable>>&
World::GetComponentSet<Renderable>() {
  return renderables_;
}

template <>
std::map<EntityID, std::shared_ptr<PhysicsBody>>&
World::GetComponentSet<PhysicsBody>() {
  return physics_bodies_;
}

template <>
std::map<EntityID, std::shared_ptr<Camera>>& World::GetComponentSet<Camera>() {
  return cameras_;
}

template <>
std::map<EntityID, std::shared_ptr<Light>>& World::GetComponentSet<Light>() {
  return lights_;
}

template <>
std::map<EntityID, std::shared_ptr<Script>>& World::GetComponentSet<Script>() {
  return scripts_;
}

template <>
std::map<EntityID, std::shared_ptr<void*>>& World::GetComponentSet<void*>() {
  return custom_components_;
}

std::map<EntityID, std::string>& World::GetMarkers() { return markers_; }

EntityID World::CreateEntity() {
  auto id = next_id_++;
  NewComponent<Transform>(id);
  return id;
}

void World::DestroyEntity(EntityID entity) {
  transforms_.erase(entity);
  renderables_.erase(entity);
  physics_bodies_.erase(entity);
  cameras_.erase(entity);
  lights_.erase(entity);
}

#ifndef ION_BASE_WORLD_H
#define ION_BASE_WORLD_H

#include <filesystem>
#include <map>
#include <memory>

#include "component.h"
#include "render.h"

using EntityID = std::uint32_t;
const EntityID kNullEntity = std::numeric_limits<EntityID>::max();

struct World {
 private:
  EntityID next_id_ = 1;
  std::map<EntityID, std::string> markers_;
  std::map<EntityID, std::shared_ptr<Transform>> transforms_;
  std::map<EntityID, std::shared_ptr<Renderable>> renderables_;
  std::map<EntityID, std::shared_ptr<PhysicsBody>> physics_bodies_;
  std::map<EntityID, std::shared_ptr<Camera>> cameras_;
  std::map<EntityID, std::shared_ptr<Light>> lights_;
  std::map<EntityID, std::shared_ptr<Script>> scripts_;
  std::map<EntityID, std::shared_ptr<VideoComponent>> videos_;
  std::map<EntityID, std::shared_ptr<void*>> custom_components_;
  std::filesystem::path path_;
  explicit World(const std::filesystem::path& path);

 public:
  static std::shared_ptr<World> Create(const std::filesystem::path& path);
  void Save(const std::filesystem::path& path);

  std::filesystem::path GetWorldPath() const { return path_; }
  std::map<EntityID, std::string>& GetMarkers();
  // Creates a new entity and returns its ID
  // Note: Adds a transform component after creating an entity
  EntityID CreateEntity();
  void DestroyEntity(EntityID entity);
  EntityID GetNextEntityID() const { return next_id_; }

  template <typename T>
  std::map<EntityID, std::shared_ptr<T>>& GetComponentSet();

  template <typename T>
  std::shared_ptr<T> NewComponent(EntityID entity) {
    GetComponentSet<T>().insert({entity, std::make_shared<T>()});
    return GetComponentSet<T>().at(entity);
  }

  template <typename T>
  std::shared_ptr<T> GetComponent(EntityID entity) {
    auto it = GetComponentSet<T>().find(entity);
    if (it != GetComponentSet<T>().end()) {
      return it->second;
    }
    return nullptr;
  }

  template <typename T>
  bool ContainsComponent(EntityID entity) {
    return GetComponentSet<T>().contains(entity);
  }

  template <typename T>
  void RemoveComponent(EntityID entity) {
    GetComponentSet<T>().erase(entity);
  }
};

#endif  // ION_BASE_WORLD_H

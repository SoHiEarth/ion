#include "ion/world.h"

#include <cstring>
#include <format>
#include <memory>
#include <pugixml.hpp>

#include "ion/assets.h"
#include "ion/component.h"
#include "ion/log.h"
#include "ion/physics.h"
#include "ion/save_keys.h"
#include "ion/shader.h"
#include "ion/texture.h"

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
std::map<EntityID, std::shared_ptr<VideoComponent>>&
World::GetComponentSet<VideoComponent>() {
  return videos_;
}

template <>
std::map<EntityID, std::shared_ptr<void*>>& World::GetComponentSet<void*>() {
  return custom_components_;
}

World::World(const std::filesystem::path& path) { path_ = path; }

std::shared_ptr<World> World::Create(const std::filesystem::path& path) {
  const auto key = path.string();
  auto it = ion::worlds.find(key);
  if (it != ion::worlds.end()) {
    return it->second;
  }

  if (!std::filesystem::exists(path)) {
    ion::log::Warn("World manifest does not exist: " + path.string() +
                   ", returning new world.");
    return std::shared_ptr<World>(new World(path));
  }
  auto world = std::shared_ptr<World>(new World(path));
  pugi::xml_document doc{};
  doc.load_file(path.c_str());
  auto meta = doc.child(kIonSaveMetadata);
  if (strcmp(meta.attribute(kIonSaveVersion).as_string(), ION_BUILD_VERSION) !=
      0) {
    ion::log::Warn(std::format("World version mismatch: expected {}, got {}",
                               ION_BUILD_VERSION,
                               meta.attribute(kIonSaveVersion).as_string()));
  }
  auto root = doc.child(kIonSaveWorld);
  for (auto marker_node : root.children(kIonSaveMarkerKey)) {
    auto id = marker_node.attribute(kIonSaveMarkerId).as_uint();
    const auto* value = marker_node.attribute(kIonSaveMarkerVal).as_string();
    world->GetMarkers().insert({id, value});
  }
  for (auto component_node : root.children(kIonSaveComponentKey)) {
    auto type = std::string(
        component_node.attribute(kIonSaveComponentType).as_string());
    auto id = component_node.attribute(kIonSaveEntityId).as_uint();
    if (type == kIonSaveTransformKey) {
      auto transform = world->NewComponent<Transform>(id);
      auto transform_node = component_node.child(kIonSaveTransformKey);
      transform->position.x =
          transform_node.attribute(kIonSaveTransformPosX).as_float();
      transform->position.y =
          transform_node.attribute(kIonSaveTransformPosY).as_float();
      transform->rotation = transform_node.attribute(kIonSaveTransformRotation)
                                .as_float(transform->rotation);
      transform->scale.x = transform_node.attribute(kIonSaveTransformScaleX)
                               .as_float(transform->scale.x);
      transform->scale.y = transform_node.attribute(kIonSaveTransformScaleY)
                               .as_float(transform->scale.y);
    } else if (type == kIonSaveRenderableKey) {
      auto renderable = world->NewComponent<Renderable>(id);
      auto renderable_node = component_node.child(kIonSaveRenderableKey);
      renderable->color = Texture::Create(
          renderable_node.attribute(kIonSaveRenderableColor).as_string());
      renderable->normal = Texture::Create(
          renderable_node.attribute(kIonSaveRenderableColor).as_string());
      renderable->shader = Shader::Create(
          renderable_node.attribute(kIonSaveRenderableShader).as_string());
      renderable->data = GPUData::Create(
          renderable_node.attribute(kIonSaveRenderableGpuData).as_string());
    } else if (type == kIonSavePhysicsBodyKey) {
      auto physics_body = world->NewComponent<PhysicsBody>(id);
      auto physics_node = component_node.child(kIonSavePhysicsBodyKey);
      physics_body->body_id =
          ion::physics::CreateBody(world->GetComponent<Transform>(id));
    } else if (type == kIonSaveLightKey) {
      auto light = world->NewComponent<Light>(id);
      auto light_node = component_node.child(kIonSaveLightKey);
      light->type = static_cast<LightType>(
          light_node.attribute(kIonSaveLightType).as_int());
      light->intensity = light_node.attribute(kIonSaveLightIntensity)
                             .as_float(light->intensity);
      light->radial_falloff = light_node.attribute(kIonSaveLightRadialFalloff)
                                  .as_float(light->radial_falloff);
      light->volumetric_intensity =
          light_node.attribute(kIonSaveLightVolumetricIntensity)
              .as_float(light->volumetric_intensity);
      light->color.r =
          light_node.attribute(kIonSaveLightColorR).as_float(light->color.r);
      light->color.g =
          light_node.attribute(kIonSaveLightColorG).as_float(light->color.g);
      light->color.b =
          light_node.attribute(kIonSaveLightColorB).as_float(light->color.b);
    } else if (type == kIonSaveCameraKey) {
      auto camera = world->NewComponent<Camera>(id);
    }
  }

  ion::worlds.insert({path.string(), world});
  return world;
}

void World::Save(const std::filesystem::path& path) {
  auto doc = pugi::xml_document();
  auto declaration = doc.append_child(kIonSaveMetadata);
  declaration.append_attribute(kIonSaveVersion) = ION_BUILD_VERSION;
  auto root = doc.append_child(kIonSaveWorld);
  for (const auto& [entity_id, marker_name] : GetMarkers()) {
    auto marker_node = root.append_child(kIonSaveMarkerKey);
    marker_node.append_attribute(kIonSaveMarkerId) = entity_id;
    marker_node.append_attribute(kIonSaveMarkerVal) = marker_name.c_str();
  }
  for (const auto& [entity_id, transform] : GetComponentSet<Transform>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) =
        kIonSaveTransformKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto transform_node = component_node.append_child(kIonSaveTransformKey);
    transform_node.append_attribute(kIonSaveTransformPosX) =
        transform->position.x;
    transform_node.append_attribute(kIonSaveTransformPosY) =
        transform->position.y;
    transform_node.append_attribute(kIonSaveTransformRotation) =
        transform->rotation;
    transform_node.append_attribute(kIonSaveTransformScaleX) =
        transform->scale.x;
    transform_node.append_attribute(kIonSaveTransformScaleY) =
        transform->scale.y;
  }
  for (const auto& [entity_id, renderable] : GetComponentSet<Renderable>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) =
        kIonSaveRenderableKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto renderable_node = component_node.append_child(kIonSaveRenderableKey);
    renderable_node.append_attribute(kIonSaveRenderableColor) =
        renderable->color->GetPath().c_str();
    renderable_node.append_attribute(kIonSaveRenderableNormal) =
        renderable->normal->GetPath().c_str();
    renderable_node.append_attribute(kIonSaveRenderableShader) =
        renderable->shader->GetPath().c_str();
    renderable_node.append_attribute(kIonSaveRenderableGpuData) =
        renderable->data->GetPath().c_str();
  }
  for (const auto& [entity_id, physics_body] : GetComponentSet<PhysicsBody>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) =
        kIonSavePhysicsBodyKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto physics_node = component_node.append_child(kIonSavePhysicsBodyKey);
  }
  for (const auto& [entity_id, light] : GetComponentSet<Light>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) = kIonSaveLightKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto light_node = component_node.append_child(kIonSaveLightKey);
    light_node.append_attribute(kIonSaveLightColorR) = light->color.r;
    light_node.append_attribute(kIonSaveLightColorG) = light->color.g;
    light_node.append_attribute(kIonSaveLightColorB) = light->color.b;
    light_node.append_attribute(kIonSaveLightType) =
        static_cast<int>(light->type);
    light_node.append_attribute(kIonSaveLightIntensity) = light->intensity;
    light_node.append_attribute(kIonSaveLightRadialFalloff) =
        light->radial_falloff;
    light_node.append_attribute(kIonSaveLightVolumetricIntensity) =
        light->volumetric_intensity;
  }
  for (const auto& [entity_id, camera] : GetComponentSet<Camera>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) = kIonSaveCameraKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto camera_node = component_node.append_child(kIonSaveCameraKey);
  }
  doc.save_file(path.c_str());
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

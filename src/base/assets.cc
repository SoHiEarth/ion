#include "ion/assets.h"

#include <imgui.h>
#include <tinyfiledialogs/tinyfiledialogs.h>

#include <filesystem>
#include <format>
#include <map>
#include <pugixml.hpp>
#include <utility>

#include "ion/component.h"
#include "ion/physics.h"
#include "ion/shader.h"
#include "ion/texture.h"
#define STB_IMAGE_IMPLEMENTATION
#include "ion/gpu_data.h"
#include "ion/id.h"
#include "ion/log.h"
#include "ion/render.h"
#include "ion/save_keys.h"
#include "stb_image.h"

namespace ion::res::internal {
std::map<std::string, std::shared_ptr<Texture>> textures;
std::map<std::string, std::shared_ptr<Shader>> shaders;
std::map<std::string, std::shared_ptr<GPUData>> gpu_datas;
std::map<std::string, std::shared_ptr<World>> worlds;
std::map<std::string, std::shared_ptr<void>> custom_assets;
std::filesystem::path project_root;
}  // namespace ion::res::internal

namespace {
void ProcessWorldManifest(const std::shared_ptr<World>& world) {
  auto path = world->GetWorldPath();
  if (!std::filesystem::exists(path)) {
    throw std::runtime_error("World manifest does not exist: " + path.string());
  }
  auto doc = pugi::xml_document{};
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
      renderable->color = ion::res::LoadAsset<Texture>(
          renderable_node.attribute(kIonSaveRenderableColor).as_string());
      renderable->normal = ion::res::LoadAsset<Texture>(
          renderable_node.attribute(kIonSaveRenderableNormal).as_string());
      renderable->shader = ion::res::LoadAsset<Shader>(
          renderable_node.attribute(kIonSaveRenderableShader).as_string());
      renderable->data = ion::res::LoadAsset<GPUData>(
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
}

DataType StringToDataType(std::string_view str) {
  static const std::map<std::string, DataType> kTypeMap = {
      {"INT", DataType::kInt},
      {"UINT", DataType::kUnsignedInt},
      {"FLOAT", DataType::kFloat},};
  auto it = kTypeMap.find(str.data());
  return it != kTypeMap.end() ? it->second : DataType::kFloat;
}

DataDescriptor LoadGPUDataManifest(const std::filesystem::path& path) {
  if (!std::filesystem::exists(path)) {
    ion::log::Error(
        std::format("GPUData manifest does not exist: {}", path.string()));
    return {};
  }
  auto doc = pugi::xml_document{};
  doc.load_file(path.c_str());
  auto root = doc.child("GPUData");
  DataDescriptor descriptor{};
  for (auto pointer_node : root.children("AttributePointer")) {
    AttributePointer pointer{};
    pointer.size = pointer_node.attribute("size").as_int();
    pointer.type = StringToDataType(pointer_node.attribute("type").as_string());
    pointer.normalized = pointer_node.attribute("normalized").as_bool();
    pointer.stride =
        static_cast<size_t>(pointer_node.attribute("stride").as_ullong());
    pointer.pointer = reinterpret_cast<const void*>(
        pointer_node.attribute("pointer").as_ullong());
    descriptor.pointers.push_back(pointer);
  }
  descriptor.element_enabled = root.attribute("element_enabled").as_bool();
  for (auto vertex_node : root.child("vertices").children("vertex")) {
    descriptor.vertices.push_back(vertex_node.attribute("val").as_float());
  }
  for (auto index_node : root.child("indices").children("index")) {
    descriptor.indices.push_back(index_node.attribute("val").as_uint());
  }
  return descriptor;
}
}  // namespace

bool ion::res::CheckApplicationStructure() {
  if (!std::filesystem::exists("assets")) {
    ion::log::Info("Assets directory does not exist, locate it? (y/n): ");
    auto response = getchar();
    if (response == 'y') {
      auto* dir = tinyfd_selectFolderDialog("Select Assets Directory", nullptr);
      if (std::filesystem::exists({dir})) {
        std::filesystem::create_directory("assets");
        for (const auto& entry : std::filesystem::directory_iterator(dir)) {
          if (entry.is_directory()) {
            std::filesystem::create_directory("assets" /
                                              entry.path().filename());
          }
          std::filesystem::copy(
              entry.path(), "assets" / entry.path().filename(),
              std::filesystem::copy_options::recursive |
                  std::filesystem::copy_options::update_existing);
        }
      } else {
        return false;
      }
    } else {
      return false;
    }
  }
  return true;
}
void ion::res::SetProjectRoot(std::filesystem::path path) {
  internal::project_root = std::move(std::move(path));
}
std::filesystem::path ion::res::GetProjectRoot() {
  return internal::project_root;
}

template <>
std::shared_ptr<World> ion::res::CreateAsset<World>(
    const std::filesystem::path& path) {
  if (std::filesystem::exists(path)) {
    ion::log::Warn(
        std::format("World already exists at path: {}", path.string()));
    return nullptr;
  }
  auto world = std::make_shared<World>(path);
  SetProjectRoot(path.parent_path() / "assets");
  if (!std::filesystem::exists(path.parent_path() / "assets")) {
    std::filesystem::create_directory(path.parent_path() / "assets");
  }

  SaveAsset<World>(path, world);
  internal::worlds.insert(
      {ion::id::GenerateHashFromString(path.string()), world});
  return world;
}
template <>
void ion::res::SaveAsset(const std::filesystem::path& path,
                         const std::shared_ptr<World>& asset) {
  auto doc = pugi::xml_document();
  auto declaration = doc.append_child(kIonSaveMetadata);
  declaration.append_attribute(kIonSaveVersion) = ION_BUILD_VERSION;
  auto root = doc.append_child(kIonSaveWorld);
  for (const auto& [entity_id, marker_name] : asset->GetMarkers()) {
    auto marker_node = root.append_child(kIonSaveMarkerKey);
    marker_node.append_attribute(kIonSaveMarkerId) = entity_id;
    marker_node.append_attribute(kIonSaveMarkerVal) = marker_name.c_str();
  }
  for (const auto& [entity_id, transform] :
       asset->GetComponentSet<Transform>()) {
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
  for (const auto& [entity_id, renderable] :
       asset->GetComponentSet<Renderable>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) =
        kIonSaveRenderableKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto renderable_node = component_node.append_child(kIonSaveRenderableKey);
    renderable_node.append_attribute(kIonSaveRenderableColor) =
        renderable->color->GetID().c_str();
    renderable_node.append_attribute(kIonSaveRenderableNormal) =
        renderable->normal->GetID().c_str();
    renderable_node.append_attribute(kIonSaveRenderableShader) =
        renderable->shader->GetID().c_str();
    renderable_node.append_attribute(kIonSaveRenderableGpuData) =
        renderable->data->GetID().c_str();
  }
  for (const auto& [entity_id, physics_body] :
       asset->GetComponentSet<PhysicsBody>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) =
        kIonSavePhysicsBodyKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto physics_node = component_node.append_child(kIonSavePhysicsBodyKey);
  }
  for (const auto& [entity_id, light] : asset->GetComponentSet<Light>()) {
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
  for (const auto& [entity_id, camera] : asset->GetComponentSet<Camera>()) {
    auto component_node = root.append_child(kIonSaveComponentKey);
    component_node.append_attribute(kIonSaveComponentType) = kIonSaveCameraKey;
    component_node.append_attribute(kIonSaveEntityId) = entity_id;
    auto camera_node = component_node.append_child(kIonSaveCameraKey);
  }
  doc.save_file(path.c_str());
}
template <>
std::shared_ptr<World> ion::res::LoadAsset<World>(
    const std::filesystem::path& path, bool is_hash) {
  SetProjectRoot(path.parent_path() / "assets");
  if (!std::filesystem::exists(path.parent_path() / "assets")) {
    std::filesystem::create_directory(path.parent_path() / "assets");
  }
  auto world = std::make_shared<World>(path);
  ProcessWorldManifest(world);
  if (is_hash) {
    internal::worlds.insert({path.filename().string(), world});
  } else {
    internal::worlds.insert(
        {ion::id::GenerateHashFromString(path.string()), world});
  }
  return world;
}
template <>
std::shared_ptr<Texture> ion::res::LoadAsset<Texture>(
    const std::filesystem::path& source_path, bool is_hash) {
  std::string id;
  if (!is_hash) {
    if (!std::filesystem::exists(source_path)) {
      throw std::runtime_error(
          std::format("Texture does not exist: {}", source_path.string()));
    }
    id = ion::id::GenerateHashFromString(source_path.string());
    std::filesystem::copy_file(std::filesystem::absolute(source_path),
                               GetProjectRoot() / id,
                               std::filesystem::copy_options::update_existing);
  } else {
    id = source_path.filename().string();
  }

  std::filesystem::path imported_path = GetProjectRoot() / id;
  TextureInfo info{};
  info.data = stbi_load(imported_path.string().c_str(), &info.width,
                        &info.height, &info.nr_channels, 0);
  if (!info.data) {
    ion::log::Error(
        std::format("Failed to load texture image: Path: %s, Reason: {}",
                    imported_path.string(), stbi_failure_reason()));
    return nullptr;
  }
  auto texture = std::make_shared<Texture>(imported_path, id);
  texture->texture = ion::render::ConfigureTexture(info);
  stbi_image_free(info.data);
  internal::textures.insert({id, texture});
  return texture;
}
template <>
std::shared_ptr<Shader> ion::res::LoadAsset<Shader>(
    const std::filesystem::path& source_path, bool is_hash) {
  std::string id;
  if (!is_hash) {
    if (!std::filesystem::exists(source_path)) {
      throw std::runtime_error(std::format(
          "Shader directory does not exist: {}", source_path.string()));
    }
    if (!std::filesystem::exists(source_path / "vs.glsl") ||
        !std::filesystem::exists(source_path / "fs.glsl")) {
      throw std::runtime_error(
          std::format("Shader directory missing vs.glsl or fs.glsl: {}",
                      source_path.string()));
    }
    id = ion::id::GenerateHashFromString(source_path.string());
    auto shader_directory = GetProjectRoot() / id;
    std::filesystem::create_directory(shader_directory);
    std::filesystem::copy_file(source_path / "vs.glsl",
                               shader_directory / "vs.glsl",
                               std::filesystem::copy_options::update_existing);
    std::filesystem::copy_file(source_path / "fs.glsl",
                               shader_directory / "fs.glsl",
                               std::filesystem::copy_options::update_existing);
  } else {
    id = source_path.filename().string();
  }

  auto imported_path = GetProjectRoot() / id;
  auto shader = std::make_shared<Shader>(imported_path, id);
  internal::shaders.insert({id, shader});
  return shader;
}
template <>
std::shared_ptr<GPUData> ion::res::LoadAsset<GPUData>(
    const std::filesystem::path& path, bool is_hash) {
  auto asset_path = path;
  if (!is_hash) {
    if (!std::filesystem::exists(asset_path)) {
      ion::log::Error(std::format("GPUData manifest does not exist: {}",
                                  asset_path.string()));
      return nullptr;
    }
    auto id = ion::id::GenerateHashFromString(asset_path.string());
    if (!std::filesystem::exists(GetProjectRoot() / id)) {
      ion::log::Info(std::format("Copying asset from {} as {}",
                                 std::filesystem::absolute(asset_path).string(),
                                 id));
      std::filesystem::copy_file(
          std::filesystem::absolute(asset_path), GetProjectRoot() / id,
          std::filesystem::copy_options::update_existing);
    }
    asset_path = GetProjectRoot() / id;
    auto gpu_data =
        std::make_shared<GPUData>(LoadGPUDataManifest(asset_path), id);
    ion::render::ConfigureData(gpu_data);
    internal::gpu_datas.insert({id, gpu_data});
    return gpu_data;
  }
  auto gpu_data = std::make_shared<GPUData>(
      LoadGPUDataManifest(GetProjectRoot() / asset_path),
      asset_path.filename().string());
  ion::render::ConfigureData(gpu_data);
  internal::gpu_datas.insert({asset_path.filename().string(), gpu_data});
  return gpu_data;
}
template <>
void ion::res::SaveAsset(const std::filesystem::path& path,
                         const std::shared_ptr<GPUData>& asset) {
  auto doc = pugi::xml_document();
  auto root = doc.append_child("GPUData");
  root.append_attribute("element_enabled") = asset->element_enabled;
  for (const auto& pointer : asset->GetDescriptor().pointers) {
    auto pointer_node = root.append_child("AttributePointer");
    pointer_node.append_attribute("size") = pointer.size;
    std::string type_str;
    if (pointer.type == DataType::kInt) {
      type_str = "INT";
    } else if (pointer.type == DataType::kUnsignedInt) {
      type_str = "UINT";
    } else if (pointer.type == DataType::kFloat) {
      type_str = "FLOAT";
    }
    pointer_node.append_attribute("type") = type_str.c_str();
    pointer_node.append_attribute("normalized") = pointer.normalized;
    pointer_node.append_attribute("stride") =
        static_cast<u_int64_t>(pointer.stride);
    pointer_node.append_attribute("pointer") =
        reinterpret_cast<u_int64_t>(pointer.pointer);
  }
  auto vertices_node = root.append_child("vertices");
  for (const auto& vertex : asset->GetDescriptor().vertices) {
    auto vertex_node = vertices_node.append_child("vertex");
    vertex_node.append_attribute("val") = vertex;
  }
  auto indices_node = root.append_child("indices");
  for (const auto& index : asset->GetDescriptor().indices) {
    auto index_node = indices_node.append_child("index");
    index_node.append_attribute("val") = index;
  }
  doc.save_file(path.c_str());
}

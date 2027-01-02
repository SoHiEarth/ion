#ifndef ION_BASE_COMPONENT_H
#define ION_BASE_COMPONENT_H

#include <box2d/box2d.h>

#include <chrono>
#include <glm/glm.hpp>
#include <map>
#include <memory>
#include <string>

struct Texture;
struct Shader;
struct GPUData;
struct Video;

enum class LightType : std::uint8_t { kGlobal = 0, kPoint = 1 };
struct Transform {
  glm::vec2 position = glm::vec2(0.0F);
  int layer = 0;
  glm::vec2 scale = glm::vec2(1.0F);
  float rotation = 0.0F;
};

struct PhysicsBody {
  b2BodyId body_id{};
  bool enabled = false;
};

struct Renderable {
  std::shared_ptr<Texture> color = nullptr;
  std::shared_ptr<Texture> normal = nullptr;
  std::shared_ptr<Shader> shader = nullptr;
  std::shared_ptr<GPUData> data = nullptr;
};

struct Light {
  LightType type = LightType::kPoint;
  float intensity = 1.0F;
  float radial_falloff = 1.0F;
  float volumetric_intensity = 0.0F;
  glm::vec3 color = glm::vec3(1.0F, 1.0F, 1.0F);
};

struct Camera {
  float ortho_scale = 10.0F;
  std::shared_ptr<Transform> follow_transform;
};

struct Script {
  std::string path;
  std::string module_name = "main";
  std::map<std::string, std::string> parameters;
};

struct VideoComponent {
  std::shared_ptr<Video> video = nullptr;
  std::shared_ptr<Texture> texture = nullptr;
  std::shared_ptr<Shader> shader = nullptr;
  std::shared_ptr<GPUData> data = nullptr;

  bool first_frame = true;
  double start_pts = 0.0;
  std::chrono::time_point<std::chrono::steady_clock> playback_start;
};

#endif  // ION_BASE_COMPONENT_H

#ifndef ION_BASE_ASSETS_H
#define ION_BASE_ASSETS_H

#include <map>
#include <memory>
#include <string>

#include "world.h"

struct Texture;
struct Shader;

namespace ion {
namespace res {
namespace internal {
extern std::map<std::string, std::shared_ptr<Texture>> textures;
extern std::map<std::string, std::shared_ptr<Shader>> shaders;
extern std::map<std::string, std::shared_ptr<GPUData>> gpu_datas;
extern std::map<std::string, std::shared_ptr<World>> worlds;
extern std::map<std::string, std::shared_ptr<void>> custom_assets;
extern std::filesystem::path project_root;
}  // namespace internal
inline std::map<std::string, std::shared_ptr<Texture>>& GetTextures() {
  return internal::textures;
}
inline std::map<std::string, std::shared_ptr<Shader>>& GetShaders() {
  return internal::shaders;
}
inline std::map<std::string, std::shared_ptr<GPUData>>& GetGPUData() {
  return internal::gpu_datas;
}
inline std::map<std::string, std::shared_ptr<World>>& GetWorlds() {
  return internal::worlds;
}
inline std::map<std::string, std::shared_ptr<void>>& GetCustomAssets() {
  return internal::custom_assets;
}

bool CheckApplicationStructure();
void SetProjectRoot(std::filesystem::path path);
std::filesystem::path GetProjectRoot();

template <typename T>
std::shared_ptr<T> CreateAsset(const std::filesystem::path& path);
template <typename T>
void SaveAsset(const std::filesystem::path& path,
               const std::shared_ptr<T>& asset);
template <typename T>
std::shared_ptr<T> LoadAsset(const std::filesystem::path& path,
                             bool is_hash = true);
template <typename T>
void DestroyAsset(std::shared_ptr<T> asset);

template <>
std::shared_ptr<World> CreateAsset<World>(const std::filesystem::path& path);
template <>
void SaveAsset<World>(const std::filesystem::path& path,
                      const std::shared_ptr<World>& asset);
template <>
std::shared_ptr<World> LoadAsset<World>(const std::filesystem::path& path,
                                        bool is_hash);
template <>
std::shared_ptr<Texture> LoadAsset<Texture>(const std::filesystem::path& path,
                                            bool is_hash);
template <>
std::shared_ptr<Shader> LoadAsset<Shader>(const std::filesystem::path& path,
                                          bool is_hash);
template <>
std::shared_ptr<GPUData> LoadAsset<GPUData>(const std::filesystem::path& path,
                                            bool is_hash);
template <>
void SaveAsset<GPUData>(const std::filesystem::path& path,
                        const std::shared_ptr<GPUData>& asset);
}  // namespace res
}  // namespace ion

#endif  // ION_BASE_ASSETS_H

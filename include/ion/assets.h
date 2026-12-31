#ifndef ION_BASE_ASSETS_H
#define ION_BASE_ASSETS_H

#include <map>
#include <memory>
#include <string>

struct Texture;
struct Shader;
struct GPUData;
struct World;

namespace ion {
extern std::map<std::string, std::shared_ptr<Texture>> textures;
extern std::map<std::string, std::shared_ptr<Shader>> shaders;
extern std::map<std::string, std::shared_ptr<GPUData>> gpu_datas;
extern std::map<std::string, std::shared_ptr<World>> worlds;
extern std::map<std::string, std::shared_ptr<void>> custom_assets;
}  // namespace ion

#endif  // ION_BASE_ASSETS_H

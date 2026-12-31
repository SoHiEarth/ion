#include "ion/assets.h"

#include <map>
#include <pugixml.hpp>

#include "ion/component.h"
#include "ion/gpu_data.h"
#include "ion/render.h"
#include "ion/shader.h"
#include "ion/texture.h"

namespace ion {
std::map<std::string, std::shared_ptr<Texture>> textures;
std::map<std::string, std::shared_ptr<Shader>> shaders;
std::map<std::string, std::shared_ptr<GPUData>> gpu_datas;
std::map<std::string, std::shared_ptr<World>> worlds;
std::map<std::string, std::shared_ptr<void>> custom_assets;
}  // namespace ion

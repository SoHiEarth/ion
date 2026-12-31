#include "ion/defaults.h"

#include "ion/assets.h"
#include "ion/render.h"
#include "ion/shader.h"
#include "ion/texture.h"

Defaults::Defaults() {
  default_color = std::make_shared<Texture>("assets/test_sprite/color.png"),
  default_normal = std::make_shared<Texture>("assets/test_sprite/normal.png"),
  default_shader = std::make_shared<Shader>("assets/texture_shader"),
  default_data = std::make_shared<GPUData>("assets/default_quad");
}

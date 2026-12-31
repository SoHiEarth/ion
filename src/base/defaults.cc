#include "ion/defaults.h"

#include "ion/assets.h"
#include "ion/render.h"
#include "ion/shader.h"
#include "ion/texture.h"

Defaults::Defaults() {
  default_color = Texture::Create("assets/test_sprite/color.png"),
  default_normal = Texture::Create("assets/test_sprite/normal.png"),
  default_shader = Shader::Create("assets/texture_shader"),
  default_data = GPUData::Create("assets/default_quad");
}

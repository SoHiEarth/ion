#include "ion/defaults.h"

#include "ion/assets.h"
#include "ion/render.h"

Defaults::Defaults() {
  default_color =
      ion::res::LoadAsset<Texture>("assets/test_sprite/color.png"),
  default_normal =
      ion::res::LoadAsset<Texture>("assets/test_sprite/normal.png"),
  default_shader = ion::res::LoadAsset<Shader>("assets/texture_shader"),
  default_data = ion::res::LoadAsset<GPUData>("assets/default_quad");
}
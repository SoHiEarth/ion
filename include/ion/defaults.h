#ifndef ION_BASE_DEFAULTS_H
#define ION_BASE_DEFAULTS_H

#include <memory>

class Defaults {
 public:
  std::shared_ptr<struct Texture> default_color;
  std::shared_ptr<struct Texture> default_normal;
  std::shared_ptr<struct Shader> default_shader;
  std::shared_ptr<struct GPUData> default_data;
  Defaults();
};

#endif  // ION_BASE_DEFAULTS_H

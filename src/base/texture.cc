#include "ion/texture.h"

#include <glad/glad.h>

#include "ion/assets.h"
#include "ion/render.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

void Texture::Use() const { glBindTexture(GL_TEXTURE_2D, texture_); }

Texture::Texture(const std::filesystem::path& path) {
  auto it = ion::textures.find(path.string());
  if (it != ion::textures.end()) {
    id_ = it->second->GetID();
    texture_ = it->second->GetTexture();
  }

  TextureInfo info{};
  info.data =
      stbi_load(path.c_str(), &info.width, &info.height, &info.nr_channels, 0);
  if (!info.data) {
    throw std::runtime_error(std::format("Failed to load image: {}, Reason: {}",
                                         path.string(), stbi_failure_reason()));
  }
  id_ = path.string();
  texture_ = ion::render::ConfigureTexture(info);
  stbi_image_free(info.data);
  ion::textures.insert({path.string(), std::shared_ptr<Texture>(this)});
}

#include "ion/texture.h"

#include <glad/glad.h>

#include <format>
#include <memory>

#include "ion/assets.h"
#include "ion/render.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

void Texture::Use() const { glBindTexture(GL_TEXTURE_2D, texture_); }

Texture::Texture(const std::filesystem::path& path) { path_ = path; }

std::shared_ptr<Texture> Texture::Create(const std::filesystem::path& path) {
  auto it = ion::textures.find(path.string());
  if (it != ion::textures.end()) {
    return it->second;
  }
  TextureInfo info{};
  info.data =
      stbi_load(path.c_str(), &info.width, &info.height, &info.nr_channels, 0);
  if (!info.data) {
    throw std::runtime_error(std::format("Failed to load image: {}, Reason: {}",
                                         path.string(), stbi_failure_reason()));
  }
  auto texture = std::make_shared<Texture>(path);
  texture->texture_ = ion::render::ConfigureTexture(info);
  stbi_image_free(info.data);
  ion::textures.insert({path.string(), texture});
  return texture;
}

#ifndef ION_BASE_TEXTURE_H
#define ION_BASE_TEXTURE_H

#include <filesystem>
#include <string>

struct Texture {
  std::string id_;
  unsigned int texture_ = 0;

 public:
  std::string GetID() const { return id_; }
  unsigned int GetTexture() const { return texture_; }
  void Use() const;
  explicit Texture(const std::filesystem::path& path);
};

#endif  // ION_BASE_TEXTURE_H

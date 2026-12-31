#ifndef ION_BASE_TEXTURE_H
#define ION_BASE_TEXTURE_H

#include <filesystem>

struct Texture {
  std::filesystem::path path_;
  unsigned int texture_ = 0;
  explicit Texture(const std::filesystem::path& path);

 public:
  std::filesystem::path GetPath() const { return path_; }
  unsigned int GetTexture() const { return texture_; }
  void Use() const;
  static std::shared_ptr<Texture> Create(const std::filesystem::path& path);
};

#endif  // ION_BASE_TEXTURE_H

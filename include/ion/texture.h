#ifndef ION_BASE_TEXTURE_H
#define ION_BASE_TEXTURE_H

#include <filesystem>
#include <string>
#include <utility>

struct Texture {
  std::string id;
  std::filesystem::path path;

 public:
  unsigned int texture = 0;
  Texture(std::filesystem::path new_path, std::string_view new_id)
      : path(std::move(std::move(new_path))), id(new_id) {}
  std::filesystem::path GetPath() const { return path; }
  std::string GetID() const { return id; }
  void Use() const;
};

#endif  // ION_BASE_TEXTURE_H

#ifndef ION_BASE_SHADER_H
#define ION_BASE_SHADER_H

#include <filesystem>
#include <string>

struct Shader {
 private:
  unsigned int program_;
  std::string id_;
  std::filesystem::path path_;

 public:
  void Use() const;
  std::string GetID() const { return id_; }
  std::filesystem::path GetPath() const { return path_; }
  unsigned int GetProgram() const;
  template <typename T>
  int SetUniform(std::string_view name, T value);
  explicit Shader(std::filesystem::path path, std::string_view id);
};

#endif  // ION_BASE_SHADER_H

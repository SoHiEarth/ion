#ifndef ION_BASE_SHADER_H
#define ION_BASE_SHADER_H

#include <filesystem>
#include <string_view>

struct Shader {
 private:
  unsigned int program_;
  std::string id_;

 public:
  void Use() const;
  std::string GetID() const { return id_; }
  unsigned int GetProgram() const;
  template <typename T>
  int SetUniform(std::string_view name, T value);
  explicit Shader(const std::filesystem::path& path);
};

#endif  // ION_BASE_SHADER_H

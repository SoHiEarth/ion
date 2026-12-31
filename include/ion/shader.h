#ifndef ION_BASE_SHADER_H
#define ION_BASE_SHADER_H

#include <filesystem>
#include <string_view>

struct Shader {
 private:
  unsigned int program_;
  std::filesystem::path path_;
  explicit Shader(const std::filesystem::path& path);

 public:
  void Use() const;
  std::string GetPath() const { return path_; }
  unsigned int GetProgram() const;
  template <typename T>
  int SetUniform(std::string_view name, T value);
  static std::shared_ptr<Shader> Create(const std::filesystem::path& path);
};

#endif  // ION_BASE_SHADER_H

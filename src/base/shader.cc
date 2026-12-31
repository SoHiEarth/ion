#include "ion/log.h"
#define OPENGL_LOG_SIZE 512
#include <glad/glad.h>

#include <array>
#include <filesystem>
#include <format>
#include <fstream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

#include "ion/assets.h"
#include "ion/shader.h"

void Shader::Use() const { glUseProgram(program_); }
unsigned int Shader::GetProgram() const { return program_; }

template <>
int Shader::SetUniform<int>(std::string_view name, int value) {
  auto loc = glGetUniformLocation(program_, name.data());
  glUniform1i(loc, value);
  return 0;
}

template <>
int Shader::SetUniform<float>(std::string_view name, float value) {
  auto loc = glGetUniformLocation(program_, name.data());
  glUniform1f(loc, value);
  return 0;
}

template <>
int Shader::SetUniform<glm::vec2>(std::string_view name, glm::vec2 value) {
  auto loc = glGetUniformLocation(program_, name.data());
  glUniform2fv(loc, 1, glm::value_ptr(value));
  return 0;
}

template <>
int Shader::SetUniform<glm::vec3>(std::string_view name, glm::vec3 value) {
  auto loc = glGetUniformLocation(program_, name.data());
  glUniform3fv(loc, 1, glm::value_ptr(value));
  return 0;
}

template <>
int Shader::SetUniform<glm::mat4>(std::string_view name, glm::mat4 value) {
  auto loc = glGetUniformLocation(program_, name.data());
  glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
  return 0;
}
namespace {
std::string ShaderInternalReadFile(const std::filesystem::path& path) {
  std::string data{};
  std::ifstream file{};
  file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
  try {
    file.open(path);
    std::stringstream stream;
    stream << file.rdbuf();
    file.close();
    data = stream.str();
  } catch (std::ifstream::failure& e) {
    ion::log::Error(std::format("File read fail: {}", path.string()));
  }
  return data;
}
}  // namespace

Shader::Shader(const std::filesystem::path& path) { path_ = path; }

std::shared_ptr<Shader> Shader::Create(const std::filesystem::path& path) {
  auto it = ion::shaders.find(path.string());
  if (it != ion::shaders.end()) {
    return it->second;
  }
  auto shader = std::shared_ptr<Shader>(new Shader(path));
  unsigned int vertex;
  unsigned int fragment;
  int success;
  std::array<char, OPENGL_LOG_SIZE> info_log;
  vertex = glCreateShader(GL_VERTEX_SHADER);
  fragment = glCreateShader(GL_FRAGMENT_SHADER);
  auto vertex_code = ShaderInternalReadFile(path / "vs.glsl");
  auto fragment_code = ShaderInternalReadFile(path / "fs.glsl");
  const auto* vertex_code_char = vertex_code.c_str();
  const auto* fragment_code_char = fragment_code.c_str();
  glShaderSource(vertex, 1, &vertex_code_char, nullptr);
  glCompileShader(vertex);
  glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(vertex, info_log.size(), nullptr, info_log.data());
    ion::log::Error(std::format("Failed to compile vertex shader {}",
                                (path / "vs.glsl").c_str()));
    ion::log::Info(std::format("{}", info_log.data()));
  }
  glShaderSource(fragment, 1, &fragment_code_char, nullptr);
  glCompileShader(fragment);
  glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(fragment, 512, nullptr, info_log.data());
    ion::log::Error(std::format("Failed to compile fragment shader {}",
                                (path / "fs.glsl").c_str()));
    ion::log::Info(std::format("{}", info_log.data()));
  }
  shader->program_ = glCreateProgram();
  glAttachShader(shader->program_, vertex);
  glAttachShader(shader->program_, fragment);
  glLinkProgram(shader->program_);
  glGetProgramiv(shader->program_, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(shader->program_, 512, nullptr, info_log.data());
    ion::log::Error(
        std::format("Failed to link shader program {}", path.c_str()));
    ion::log::Info(std::format("{}", info_log.data()));
  }
  glDeleteShader(vertex);
  glDeleteShader(fragment);
  ion::shaders.insert({path.string(), shader});
  return shader;
}

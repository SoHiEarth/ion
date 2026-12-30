#include "ion/log.h"
#define OPENGL_LOG_SIZE 512
#include "ion/shader.h"
#include <array>
#include <filesystem>
#include <fstream>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <sstream>
#include <string>

void Shader::Use() { glUseProgram(program); }
unsigned int Shader::GetProgram() { return program; }

template <> int Shader::SetUniform<int>(std::string_view name, int value) {
  auto loc = glGetUniformLocation(program, name.data());
  glUniform1i(loc, value);
  return 0;
}

template <> int Shader::SetUniform<float>(std::string_view name, float value) {
  auto loc = glGetUniformLocation(program, name.data());
  glUniform1f(loc, value);
  return 0;
}

template <>
int Shader::SetUniform<glm::vec2>(std::string_view name, glm::vec2 value) {
  auto loc = glGetUniformLocation(program, name.data());
  glUniform2fv(loc, 1, glm::value_ptr(value));
  return 0;
}

template <>
int Shader::SetUniform<glm::vec3>(std::string_view name, glm::vec3 value) {
  auto loc = glGetUniformLocation(program, name.data());
  glUniform3fv(loc, 1, glm::value_ptr(value));
  return 0;
}

template <>
int Shader::SetUniform<glm::mat4>(std::string_view name, glm::mat4 value) {
  auto loc = glGetUniformLocation(program, name.data());
  glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(value));
  return 0;
}

std::string _ShaderInternalReadFile(std::filesystem::path path) {
  std::string data{};
  std::ifstream file{};
  file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
  try {
    file.open(path);
    std::stringstream stream;
    stream << file.rdbuf();
    file.close();
    data = stream.str();
  } catch (std::ifstream::failure e) {
    ion::log::Error(std::format("File read fail: {}", path.string()));
  }
  return data;
}

Shader::Shader(std::filesystem::path new_path, std::string_view new_id)
    : path(new_path), id(new_id) {
  unsigned int vertex, fragment;
  int success;
  std::array<char, OPENGL_LOG_SIZE> info_log;
  vertex = glCreateShader(GL_VERTEX_SHADER);
  fragment = glCreateShader(GL_FRAGMENT_SHADER);
  auto vertex_code = _ShaderInternalReadFile(path / "vs.glsl"),
       fragment_code = _ShaderInternalReadFile(path / "fs.glsl");
  auto vertex_code_char = vertex_code.c_str(),
       fragment_code_char = fragment_code.c_str();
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
  program = glCreateProgram();
  glAttachShader(program, vertex);
  glAttachShader(program, fragment);
  glLinkProgram(program);
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(program, 512, nullptr, info_log.data());
    ion::log::Error(std::format("Failed to link shader program {}",
                                (path / "shader_program").c_str()));
    ion::log::Info(std::format("{}", info_log.data()));
  }
  glDeleteShader(vertex);
  glDeleteShader(fragment);
}

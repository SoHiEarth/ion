#ifndef ION_BASE_RENDER_H
#define ION_BASE_RENDER_H

#include "component.h"
#include "gpu_data.h"
// #include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <map>
#include <memory>
#include <string>

struct Transform;
struct Texture;
struct Shader;
struct World;

struct TextureInfo {
  unsigned char* data;
  int width;
  int height;
  int nr_channels;
};

struct FramebufferInfo {
  bool enable_colorbuffer = true;
  bool recreate_on_resize = false;
  std::string name = "NO_LABEL";
};

struct Framebuffer {
  bool recreate_on_resize = false;
  unsigned int framebuffer = 0;
  unsigned int colorbuffer = 0;
};

enum RenderPass { kRenderPassColor, kRenderPassNormal };

struct GLFWwindow;

namespace ion::render {
namespace internal {
extern GLFWwindow* window;
extern std::map<std::shared_ptr<Framebuffer>, std::string> framebuffers;
}  // namespace internal

int Init();
GLFWwindow* GetWindow();
glm::vec2 GetWindowSize();
int GetRenderScale();
void SetRenderScale(int scale);
glm::vec3 GetClearColor();
void SetClearColor(glm::vec3 color);

void ConfigureData(const std::shared_ptr<GPUData>&);
void DestroyData(const std::shared_ptr<GPUData>&);
void BindData(const std::shared_ptr<GPUData>&);
void UnbindData();

unsigned int ConfigureTexture(const TextureInfo& texture_info);

std::shared_ptr<Framebuffer> CreateFramebuffer(const FramebufferInfo&);
void UpdateFramebuffers();
void BindFramebuffer(const std::shared_ptr<Framebuffer>&);
void UnbindFramebuffer();
void DrawFramebuffer(const std::shared_ptr<Framebuffer>&,
                     const std::shared_ptr<Shader>&,
                     const std::shared_ptr<GPUData>& quad,
                     const std::shared_ptr<Framebuffer>& = nullptr);
const std::map<std::shared_ptr<Framebuffer>, std::string>& GetFramebuffers();

void BindTexture(const std::shared_ptr<Texture>& texture, int slot);
void BindTexture(const std::shared_ptr<Framebuffer>& framebuffer, int slot);

void UseShader(const std::shared_ptr<Shader>& shader);
void DestroyShader(std::shared_ptr<Shader>);

void DrawWorld(const std::shared_ptr<World>&, RenderPass);
void RunPass(std::shared_ptr<Framebuffer>& in,
             std::shared_ptr<Framebuffer>& out,
             const std::shared_ptr<Shader>& shader,
             const std::shared_ptr<GPUData>& quad);

void Clear();
void Clear(glm::vec4);
int Render(const std::shared_ptr<Framebuffer>& color,
           const std::shared_ptr<Framebuffer>& normal,
           std::shared_ptr<GPUData>& quad,
           const std::shared_ptr<Shader>& shader,
           const std::shared_ptr<World>& world);
void Present();
int Quit();
};  // namespace ion::render

#endif  // ION_BASE_RENDER_H

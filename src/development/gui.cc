#include "ion/development/gui.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

namespace {
ImGuiContext* g_shared_im_gui_context = nullptr;
void* ion_gui_alloc(size_t size, void* /*user_data*/) { return malloc(size); }
void ion_gui_free(void* ptr, void* /*user_data*/) { free(ptr); }

}  // namespace

constexpr float kGuiRoundingMore = 8.0F;
constexpr float kGuiRoundingLess = 6.0F;

void ion::gui::Init(GLFWwindow* window) {
  IMGUI_CHECKVERSION();
  void* user_data = nullptr;
  ImGui::SetAllocatorFunctions(ion_gui_alloc, ion_gui_free, user_data);
  g_shared_im_gui_context = ImGui::CreateContext();
  ImGui::SetCurrentContext(g_shared_im_gui_context);
  ImGuiIO& imgui_io = ImGui::GetIO();
  imgui_io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  imgui_io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  imgui_io.ConfigFlags |= ImGuiConfigFlags_IsSRGB;
  ImGuiStyle& style = ImGui::GetStyle();
  style.WindowRounding = kGuiRoundingMore;
  style.ChildRounding = kGuiRoundingMore;
  style.FrameRounding = kGuiRoundingLess;
  style.PopupRounding = kGuiRoundingLess;
  style.ScrollbarRounding = kGuiRoundingLess;
  style.GrabRounding = kGuiRoundingLess;
  style.TabRounding = kGuiRoundingLess;
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 150");
}

void ion::gui::NewFrame() {
  ImGui::SetCurrentContext(g_shared_im_gui_context);
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
}

void ion::gui::Render() {
  ImGui::SetCurrentContext(g_shared_im_gui_context);
  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ion::gui::Quit() {
  ImGui::SetCurrentContext(g_shared_im_gui_context);
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext(g_shared_im_gui_context);
  g_shared_im_gui_context = nullptr;
}

ImGuiContext* ion::gui::GetContext() { return g_shared_im_gui_context; }

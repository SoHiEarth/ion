#include "ion/development/startwindow.h"

#include <tinyfiledialogs/tinyfiledialogs.h>

#include <memory>

#include "ion/assets.h"
#include "ion/development/gui.h"
#include "ion/render.h"

std::shared_ptr<World> ion::gui::StartWindow() {
  ION_GUI_PREP_CONTEXT();
  auto func = ion::gui::STARTWINDOW_LATEFUNC::kUnspecified;
  char* path;
  while (!glfwWindowShouldClose(ion::render::GetWindow())) {
    glfwPollEvents();
    ion::render::Clear();
    ion::gui::NewFrame();
    ImGui::Begin("Start", nullptr, ImGuiWindowFlags_NoDecoration);
    if (ImGui::Button("New World")) {
      func = ion::gui::STARTWINDOW_LATEFUNC::kNewWorldDialog;
    }
    if (ImGui::Button("Open World")) {
      func = ion::gui::STARTWINDOW_LATEFUNC::kOpenWorldDialog;
    }
    ImGui::End();
    ion::gui::Render();
    ion::render::Present();
    switch (func) {
      case ion::gui::STARTWINDOW_LATEFUNC::kNewWorldDialog:
        path = tinyfd_saveFileDialog("New World", nullptr, 0, nullptr, nullptr);
        if (path) {
          return std::make_shared<World>(path);
        }
        func = ion::gui::STARTWINDOW_LATEFUNC::kUnspecified;

        break;
      case ion::gui::STARTWINDOW_LATEFUNC::kOpenWorldDialog:
        path = tinyfd_openFileDialog("Open World", nullptr, 0, nullptr, nullptr,
                                     0);
        if (path) {
          return std::make_shared<World>(path);
        }
        func = ion::gui::STARTWINDOW_LATEFUNC::kUnspecified;

        break;
      default:
        break;
    }
  }
  throw std::runtime_error("Canceled Operation.");
}

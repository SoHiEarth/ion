#include <imgui.h>
#include <imgui_stdlib.h>
#include <tinyfiledialogs/tinyfiledialogs.h>

#include <format>
#include <glm/gtc/type_ptr.hpp>

#include "ion/assets.h"
#include "ion/base_pipeline.h"
#include "ion/development/gui.h"
#include "ion/development/inspector.h"
#include "ion/development/startwindow.h"
#include "ion/log.h"
#include "ion/physics.h"
#include "ion/render.h"
#include "ion/script.h"
#include "ion/systems.h"
#include "ion/world.h"

namespace {
void Init() {
  ion::render::Init();
  ion::gui::Init(ion::render::GetWindow());
  ION_GUI_PREP_CONTEXT();
  ion::physics::Init();
  ion::script::Init();
}

void RegisterAllSystems() {
  ion::systems::RegisterSystem({
      .name = "Script System",
      .phase = ion::systems::UpdatePhase::kUpdate,
      .condition = ion::systems::UpdateCondition::kWhenPlaying,
      .function = ion::script::Update,
  });
  ion::systems::RegisterSystem({
      .name = "Physics System",
      .phase = ion::systems::UpdatePhase::kUpdate,
      .condition = ion::systems::UpdateCondition::kWhenPlaying,
      .function = ion::physics::Update,
  });
}
}  // namespace

int main() {
  if (!ion::res::CheckApplicationStructure()) {
    ion::log::Error("Failed to verify application files.");
    return -1;
  }
  try {
    Init();
    RegisterAllSystems();
  } catch (std::exception& e) {
    ion::log::Error(std::format("Initialization failed: {}", e.what()));
    return -1;
  }

  std::shared_ptr<World> world = nullptr;

  try {
    world = ion::gui::StartWindow();
  } catch (std::exception& e) {
    ion::log::Error(std::format("Start Window Error: {}", e.what()));
    return -1;
  }

  try {
    auto pipeline_settings = PipelineSettings{};
    pipeline_settings.render_to_output_buffer = true;
    auto pipeline = BasePipeline{};
    auto defaults = Defaults{};

    while (!glfwWindowShouldClose(ion::render::GetWindow())) {
      glfwPollEvents();
      ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kPreUpdate);
      ion::gui::NewFrame();
      ion::dev::ui::RenderInspector(world, defaults, pipeline,
                                    pipeline_settings);
      ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kUpdate);
      pipeline.Render(world, pipeline_settings);
      ion::render::UnbindFramebuffer();
      ion::render::Clear();
      ion::gui::Render();
      ion::render::Present();
      ion::systems::UpdateSystems(world,
                                  ion::systems::UpdatePhase::kLateUpdate);
    }
  } catch (std::exception& e) {
    ion::log::Error(std::format("Runtime Error: {}", e.what()));
  }

  ion::physics::Quit();
  ion::script::Quit();
  ion::render::Quit();
  ion::gui::Quit();
  return 0;
}

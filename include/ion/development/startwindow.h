#pragma once
#include "ion/world.h"
#include <memory>

namespace ion {
namespace gui {
enum class STARTWINDOW_LATEFUNC {
  UNSPECIFIED = 0,
  NEW_WORLD_DIALOG = 1,
  OPEN_WORLD_DIALOG = 2
};

std::shared_ptr<World> StartWindow();
} // namespace gui
} // namespace ion

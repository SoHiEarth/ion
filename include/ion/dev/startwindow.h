#ifndef ION_DEVELOPMENT_START_WINDOW_H
#define ION_DEVELOPMENT_START_WINDOW_H

#include <memory>

#include "ion/world.h"

namespace ion {
namespace gui {
enum class STARTWINDOW_LATEFUNC {
  kUnspecified = 0,
  kNewWorldDialog = 1,
  kOpenWorldDialog = 2,
};

std::shared_ptr<World> StartWindow();
}  // namespace gui
}  // namespace ion

#endif  // ION_DEVELOPMENT_START_WINDOW_H

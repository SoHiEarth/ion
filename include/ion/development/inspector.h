#ifndef ION_DEVELOPMENT_INSPECTOR_H
#define ION_DEVELOPMENT_INSPECTOR_H

#include <map>
#include <memory>
#include <string>

#include "ion/base_pipeline.h"
#include "ion/defaults.h"
#include "ion/world.h"

namespace ion::dev::ui {
namespace internal {
extern std::map<std::string, bool> inspector_state;
}
void RenderInspector(std::shared_ptr<World>& world, Defaults& defaults,
                     BasePipeline&, PipelineSettings&);
}  // namespace ion::dev::ui

#endif  // ION_DEVELOPMENT_INSPECTOR_H

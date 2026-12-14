#pragma once

#include "gsys/gsysModelRenderContext.h"

namespace gsys {

/// Per-view rendering context of a ModelScene. It extends the shared model render context with the
/// scene-specific render queues and particle rendering state.
class ModelSceneContext : public ModelRenderContext {
public:
    ModelSceneContext();
    ~ModelSceneContext() override;
};

}  // namespace gsys

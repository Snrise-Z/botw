#pragma once

#include <basis/seadTypes.h>

namespace gsys {
class ModelUnit;
}  // namespace gsys

namespace ksys::gfx {

/// Manages the render options of the models that are registered for rendering.
class UkingModelRenderOptionsMgr {
public:
    virtual void destroyModelRenderData(gsys::ModelUnit* model_unit);
};

}  // namespace ksys::gfx

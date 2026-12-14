#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace gsys {
class Model;
class ModelUnit;
}  // namespace gsys

namespace ksys::gfx {

/// Manages the render options of the models that are registered for rendering.
class UkingModelRenderOptionsMgr {
    SEAD_SINGLETON_DISPOSER(UkingModelRenderOptionsMgr)
public:
    virtual void destroyModelRenderData(gsys::ModelUnit* model_unit);

    void setXluAlpha(gsys::ModelUnit* model_unit, s32 material_index, u32 flag, float alpha);

    /// Sets up the wind vertex transform render parameters for every unit of @a model.
    void registerModel(gsys::Model* model);

    /// Applies the default render options to every unit of @a model.
    void setUpModel(gsys::Model* model, bool flag);
};

}  // namespace ksys::gfx

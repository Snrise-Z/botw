#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <gsys/gsysIModelMgrCallback.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

namespace sead {
class Heap;
}

namespace gsys {
class Model;
class ModelUnit;
}  // namespace gsys

namespace ksys::gfx {

/// Manages the render options of the models that are registered for rendering.
class UkingModelRenderOptionsMgr : public sead::hostio::Node, public gsys::IModelMgrCallback {
    SEAD_SINGLETON_DISPOSER(UkingModelRenderOptionsMgr)
public:
    virtual void destroyModelRenderData(gsys::ModelUnit* model_unit);

    void setXluAlpha(gsys::ModelUnit* model_unit, s32 material_index, u32 flag, float alpha);

    /// Sets the "uk_mimicly_ratio" material parameter of every material of @a model.
    /// The body (0x7100f1e794) has not been decompiled yet; only its signature is known.
    void setMimiclyRatio(gsys::Model* model, f32 base, f32 scale);

    /// Sets up the wind vertex transform render parameters for every unit of @a model.
    void registerModel(gsys::Model* model);

    /// Sets the "uk_cook_ratio" material parameter of every material of @a model
    /// (0x7100f1e8a4).
    void setCookRatio(gsys::Model* model, f32 ratio);

    /// Sets the "uk_damage_color" material parameter of every material of @a model
    /// (0x7100f1e2f4).
    void setDamageColor(gsys::Model* model, const sead::Color4f& color);

    /// Sets the "uk_kari_chemical_ice_ratio" material parameter of every material of @a model
    /// (0x7100f1eaf8).
    void setIceRatio(gsys::Model* model, f32 ratio);

    /// Sets the "uk_shadow_alpha" material parameter of every material of @a model
    /// (0x7100f1e100).
    void setShadowAlpha(gsys::Model* model, f32 alpha);

    /// Sets the "uking_wind_vtx_transform_lie_intensity" material parameter of every material of
    /// @a model to zero. The body (0x7100f1ebf0) has not been decompiled yet; only its signature
    /// is known.
    void setWindVtxTransformLieIntensity(gsys::Model* model);

    /// Applies the default render options to every unit of @a model.
    void setUpModel(gsys::Model* model, bool flag);

    /// Applies the default render options to a single unit.
    void setUpModel(gsys::ModelUnit* unit, bool flag);

    /// Allocates and registers the render data of @a unit with the model managers.
    void onAddModelUnitNW(gsys::ModelUnit* unit, sead::Heap* heap) override;
};

}  // namespace ksys::gfx

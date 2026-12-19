#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglDrawMethod.h"
#include "KingSystem/Graphics/gsysLayer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelScene;

/// A layer that renders a model scene.
class Layer3D : public Layer {
public:
    SEAD_RTTI_OVERRIDE(Layer3D, Layer)

    /// The render steps of the layer, in the order they are drawn.
    enum RenderStep : s32 {
        RenderStep_CalcView = 0,
        RenderStep_CalcGPU = 1,
        RenderStep_BG = 2,
        RenderStep_OpaDebug = 3,
        RenderStep_Opa = 4,
        RenderStep_Xlu = 5,
        RenderStep_XluDebug = 6,
        RenderStep_PostEffect = 7,
        RenderStep_DebugInfo = 8,
        RenderStep_FinalImage = 9,
        RenderStep_TextDebug = 10,
        RenderStep_Num,
    };

    /// The view index of a layer that is not bound to a scene.
    static constexpr u8 cNoViewIndex = 0xff;

    /// The flags that the layer's model scene reads directly.
    enum Flag : u8 {
        /// The layer stays the view layer of its scene regardless of its order.
        Flag_KeepViewLayer = 1 << 0,
        /// Returned by isRenderStepNoDependency for the background render step and handed to the
        /// scene as one of its render flags.
        Flag_BGIndependent = 1 << 1,
    };

    Layer3D();
    ~Layer3D() override;

    s32 getRenderStepNum() const override;
    sead::SafeString getRenderStepName(s32 index) const override;
    bool isRenderStepGPUCalc(s32 index) const override;
    bool isRenderStepNoDependency(s32 index) const override;
    bool isForceDisableClear() const override;

    void doInitialize(sead::Heap* heap) override;
    void calcJobWeight() override;

    /// Binds the layer to \a scene and returns the index of the view the layer renders, or -1 if
    /// it renders no view.
    s32 setModelScene(ModelScene* scene);

private:
    using DrawCallback = sead::Delegate1<const Layer3D, const agl::lyr::RenderInfo&>;

    /// Draws the render step described by \a info.
    void draw_(const agl::lyr::RenderInfo& info) const;

    ModelScene* mModelScene = nullptr;  // 0xe88
    agl::lyr::DrawMethod mDrawMethod;   // 0xe90

    /// The index of the view of mModelScene that the layer renders, or cNoViewIndex while the
    /// layer is not bound to a scene. View indices are always used sign-extended.
    u8 mViewIndex = cNoViewIndex;  // 0xef0
    /// Flags; see Flag.
    u8 mFlags = 0;  // 0xef1
};
KSYS_CHECK_SIZE_NX150(Layer3D, 0xef8);

}  // namespace gsys

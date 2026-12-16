#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadTypedBitFlag.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysIModelProcedural.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace gsys {

class ModelRenderCache;
class ModelScene;
class ModelSceneContext;
class RenderBufferContext;

/// The procedural unit that draws the particle passes of a model scene.
class VfxDrawProcedural : public IModelProcedural {
public:
    struct CreateArg {
        const char* mName;   // 0x00
        ModelScene* mScene;  // 0x08
    };

    /// The optional pre-draw callback of the reduce buffer pass.
    using DrawCallback = void (*)(agl::DrawContext*, RenderBufferContext*, ModelSceneContext*, int,
                                  ModelRenderCache*);

    ~VfxDrawProcedural() override;

    sead::SafeString getName() const override;
    void drawProcedural(int index, ModelRenderCache* cache) override;

    /// Creates the particle passes of the unit and prepares them for drawing.
    void initialize(sead::Heap* heap, const CreateArg& arg);

private:
    enum class StateFlag : u32 {
        /// The unit has been initialized and draws its passes.
        Enabled = 1 << 0,
    };

    void drawReduceBufferPass_(agl::DrawContext* draw_context, RenderBufferContext* context,
                               ModelSceneContext* scene_context, int view_index,
                               ModelRenderCache* cache) const;
    void drawOpaPass_(agl::DrawContext* draw_context, RenderBufferContext* context,
                      ModelSceneContext* scene_context, int view_index,
                      ModelRenderCache* cache) const;
    void drawDepthShadowPass_(agl::DrawContext* draw_context, RenderBufferContext* context,
                              ModelSceneContext* scene_context, int view_index,
                              ModelRenderCache* cache) const;
    void drawOpaPass_ZPrePass_(agl::DrawContext* draw_context, RenderBufferContext* context,
                               ModelSceneContext* scene_context, int view_index,
                               ModelRenderCache* cache) const;

    ModelScene* mModelScene;                      // 0x0e0
    sead::PtrArray<ModelSceneContext> mContexts;  // 0x0e8
    /// The maximum number of views the unit was created for.
    s32 mNumViews;                                  // 0x0f8
    sead::TypedBitFlag<StateFlag, u32> mDrawFlags;  // 0x0fc
    /// Called by the reduce buffer pass before its particles are drawn; never set by any code
    /// seen so far.
    DrawCallback mPreDrawCallback;  // 0x100
};
KSYS_CHECK_SIZE_NX150(VfxDrawProcedural, 0x108);

}  // namespace gsys

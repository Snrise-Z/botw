#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class RenderBuffer;
}

namespace gsys {

class GPUStressAnalyzer;
class ModelSceneContext;
class RenderBufferContext;

/// The component that owns the scene's render buffers.
class ModelSceneBuffer : public ModelSceneComponent {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumViews;  // 0x00
    };

    ModelSceneBuffer();
    ~ModelSceneBuffer();

    void initialize(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2);
    void preCalcView(ModelSceneContext* context) override;
    void calc(bool param, GPUStressAnalyzer* analyzer);
    void attachHostIO(sead::hostio::Node* node) override;

    bool beginReducedQuarterBuffer(agl::DrawContext* draw_context,
                                   ModelSceneContext* scene_context) const;
    void endReducedQuarterBuffer(agl::DrawContext* draw_context,
                                 ModelSceneContext* scene_context) const;
    void drawGBufferParticle(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                             const agl::RenderBuffer& render_buffer, bool param, u32 a, u32 b) const;
    void drawGBufferParticleReadDepth(agl::DrawContext* draw_context,
                                      ModelSceneContext* scene_context,
                                      const agl::RenderBuffer& render_buffer, bool param, u32 a,
                                      u32 b) const;

private:
    friend class VfxDrawProcedural;

    /// The render buffers and textures of the scene.
    RenderBufferContext* mRenderBufferContext;  // 0x250
    u8 _258[0x1728 - 0x258];                    // 0x258
};
KSYS_CHECK_SIZE_NX150(ModelSceneBuffer, 0x1728);

}  // namespace gsys

#pragma once

#include <basis/seadTypes.h>
#include <fctr/aglFrameRateControlBuffer.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class RenderBuffer;
}  // namespace agl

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
    void updateFrame();
    void calc(bool param, GPUStressAnalyzer* analyzer);
    void attachHostIO(sead::hostio::Node* node) override;

    void drawGBufferParticle(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                             const agl::RenderBuffer& render_buffer, bool alpha_test_only,
                             u32 color_mask, u32 b) const;
    void drawGBufferParticleReadDepth(agl::DrawContext* draw_context,
                                      ModelSceneContext* scene_context,
                                      const agl::RenderBuffer& render_buffer, bool alpha_test_only,
                                      u32 color_mask, u32 b) const;

    /// Draws the Z pre-pass of the scene. Returns false when the selectable Z pre-pass is drawn
    /// instead of the regular one.
    bool drawZPrePass(agl::DrawContext* draw_context, ModelSceneContext* scene_context) const;
    /// True if the Z pre-pass is both enabled by the scene's configuration and by the context.
    bool isZPrePassEnabled(const ModelSceneContext& context) const;

    void drawGBufferOpa(agl::DrawContext* draw_context,
                        const ModelSceneContext& scene_context) const;
    void drawGBufferXluSeal(agl::DrawContext* draw_context,
                            const ModelSceneContext& scene_context) const;
    void drawGBufferXluOpa(agl::DrawContext* draw_context,
                           const ModelSceneContext& scene_context) const;

    bool beginReducedQuarterBuffer(agl::DrawContext* draw_context,
                                   ModelSceneContext* scene_context) const;
    void endReducedQuarterBuffer(agl::DrawContext* draw_context,
                                 ModelSceneContext* scene_context) const;

private:
    friend class VfxDrawProcedural;

    /// The render buffers and textures of the scene.
    RenderBufferContext* mRenderBufferContext;  // 0x250
    /// The buffer that keeps copies of previously rendered frames around.
    agl::fctr::FrameRateControlBuffer mFrameRateControlBuffer;  // 0x258
    // Not modelled yet: the scene's anti-aliasing filter (agl::pfx::FilterAA, which is still
    // incomplete in the agl library) with the parameters that calc() caches, the outline and the
    // models that are drawn into the G-Buffer.
    u8 _4b8[0x1728 - 0x4b8];  // 0x4b8
};
KSYS_CHECK_SIZE_NX150(ModelSceneBuffer, 0x1728);

}  // namespace gsys

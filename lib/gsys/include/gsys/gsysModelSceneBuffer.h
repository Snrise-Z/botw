#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <fctr/aglFrameRateControlBuffer.h>
#include <postfx/aglFilterAA.h>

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
class ModelNW;
class ModelSceneContext;
class Outline;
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
    void calcView(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                  const agl::RenderBuffer& render_buffer, bool a, bool b, bool c,
                  const GPUStressAnalyzer* analyzer) const;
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

    /// Binds the G-Buffer the scene is drawn into. Returns false when the default framebuffer is
    /// bound instead.
    bool bindGBuffer(agl::DrawContext* draw_context, ModelSceneContext* scene_context) const;
    /// Draws the blended opaque models and particles into the G-Buffer.
    void drawGBufferOpaBlend(agl::DrawContext* draw_context,
                             ModelSceneContext* scene_context) const;

    bool beginReducedQuarterBuffer(agl::DrawContext* draw_context,
                                   ModelSceneContext* scene_context) const;
    void endReducedQuarterBuffer(agl::DrawContext* draw_context,
                                 ModelSceneContext* scene_context) const;

private:
    friend class VfxDrawProcedural;

    /// The anti-alias filter parameters that calc() caches while the GPU stress analyzer tests the
    /// scene with different FXAA settings.
    struct FxaaParamBackup {
        s32 mDetectEdgeQuality;      // 0x00
        s32 mFetchTextureQuality;    // 0x04
        f32 mSubpixParam;            // 0x08
        f32 mMaxSpan;                // 0x0c
        f32 mSpanMultiply;           // 0x10
        f32 mSpanMinimum;            // 0x14
        bool mReprojection;          // 0x18
        f32 mReprojectionMoveLimit;  // 0x1c
        u32 mDepthMaskFunc;          // 0x20
        f32 mDepthMaskReference;     // 0x24
    };
    KSYS_CHECK_SIZE_NX150(FxaaParamBackup, 0x28);

    /// The flags that select how the scene's render buffers are drawn.
    enum RenderFlag : u8 {
        /// The scene is drawn into the dynamic-resolution buffer.
        RenderFlag_Drc = 1 << 2,
        /// The normalized linear depth buffer is stored with 32 bits per pixel.
        RenderFlag_Nld32Bit = 1 << 4,
    };

    /// The state flags of the anti-alias filter's GPU stress test.
    enum FilterAaFlag : u8 {
        /// The FXAA parameters were replaced by the stress analyzer's values.
        FilterAaFlag_StressTestActive = 1 << 0,
    };

    /// The flags that select how the G-Buffer is bound for drawing.
    enum GBufferFlag : u8 {
        /// The G-Buffer is bypassed and the scene is drawn into the default framebuffer.
        GBufferFlag_BindDefaultFrameBuffer = 1 << 5,
    };

    /// The render buffers and textures of the scene.
    RenderBufferContext* mRenderBufferContext;  // 0x250
    /// The buffer that keeps copies of previously rendered frames around.
    agl::fctr::FrameRateControlBuffer mFrameRateControlBuffer;  // 0x258
    /// The scene's anti-alias filter.
    agl::pfx::FilterAA mFilterAA;  // 0x4b8
    /// The filter parameters that calc() saves while the GPU stress analyzer overrides them.
    FxaaParamBackup mFxaaParamBackup;  // 0x16e0
    /// The off-screen depth buffers of the silhouette outline, if the scene has one.
    Outline* mOutline;  // 0x1708
    u8 mRenderFlags;    // 0x1710: RenderFlag
    u8 mFilterAaFlags;  // 0x1711: FilterAaFlag
    u8 mGBufferFlags;   // 0x1712: GBufferFlag
    /// The models that the deferred shading pass draws.
    sead::PtrArray<ModelNW> mDeferredShadingModels;  // 0x1718
};
KSYS_CHECK_SIZE_NX150(ModelSceneBuffer, 0x1728);

}  // namespace gsys

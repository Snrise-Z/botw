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
class TextureData;
}  // namespace agl

namespace gsys {

class GPUStressAnalyzer;
class ModelNW;
class ModelSceneContext;
class ModelSceneDebug;
class ModelSceneGI;
class ModelScenePfx;
class ModelSceneShadow;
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

    /// Draws the pre-deferred-shading models and copies the shadow pre-shading texture into the
    /// half resolution screen buffer.
    void beginGBufferPreShading(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                                const ModelSceneGI& gi) const;
    void drawGBufferPreShading(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                               const ModelSceneShadow& shadow) const;
    void endGBufferPreShading(agl::DrawContext* draw_context,
                              ModelSceneContext* scene_context) const;
    /// Draws the translucent models into the G-Buffer.
    void drawGBufferXlu(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                        bool a) const;

    /// Expands the G-Buffer buffers and the depth buffer the rendering flags select.
    void expandGBuffer(agl::DrawContext* draw_context, ModelSceneContext* scene_context) const;
    void expandDepthBuffer(agl::DrawContext* draw_context, ModelSceneContext* scene_context) const;

    /// Sets up the deferred shading pass.
    void beginDeferredShading(agl::DrawContext* draw_context,
                              ModelSceneContext* scene_context) const;
    /// True if the deferred shading pass has models to draw and is enabled by the configuration.
    bool isDeferredShadingValid(const ModelSceneContext& context) const;
    /// True if the pre-deferred-shading pass has models to draw and is enabled by the
    /// configuration.
    bool isPreDeferredShadingValid(const ModelSceneContext& context) const;
    void drawDeferredShading(agl::DrawContext* draw_context,
                             ModelSceneContext* scene_context) const;
    void endDeferredShading(agl::DrawContext* draw_context, ModelSceneContext* scene_context) const;

    /// Releases the pre-shading textures of the deferred shading passes.
    void invalidateGBufferPreShading(ModelSceneContext* scene_context,
                                     const ModelSceneGI& gi) const;
    void releaseOpa(const ModelSceneContext& scene_context) const;
    void releaseXlu(const ModelSceneContext& scene_context) const;
    void drawOutline(agl::DrawContext* draw_context, ModelSceneContext* scene_context) const;

    /// Allocates the render buffers of the screen buffer and sets up the shader side render
    /// buffer state.
    void allocRenderBuffer(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                           const ModelSceneDebug* debug) const;
    /// Updates the half resolution copy of the indirect buffer.
    void updateIndirectBuffer(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                              const sead::SafeStringBase<char>& name) const;

    bool beginReducedBuffer(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                            bool a) const;
    bool beginReducedQuarterBuffer(agl::DrawContext* draw_context,
                                   ModelSceneContext* scene_context) const;
    void endReducedQuarterBuffer(agl::DrawContext* draw_context,
                                 ModelSceneContext* scene_context) const;
    void endReducedBuffer(agl::DrawContext* draw_context, ModelSceneContext* scene_context) const;

    /// Draws the final image of the scene and runs the post effects the flags select.
    void drawFinalImage(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                        const ModelScenePfx& pfx, bool a) const;

    /// Returns the depth texture of the screen buffer that the bloom effect reads.
    const agl::TextureData* selectBloomDepth(int view_index) const;

    void drawDebug(agl::DrawContext* draw_context,
                   const ModelSceneContext& scene_context) const override;

private:
    friend class VfxDrawProcedural;
    friend class ModelScene;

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
        /// Enables selecting the bloom depth buffer from the screen buffer's depth textures.
        RenderFlag_BloomCorrectDepth = 1 << 3,
        /// The normalized linear depth buffer is stored with 32 bits per pixel.
        RenderFlag_Nld32Bit = 1 << 4,
        /// The normalized linear depth uses the second texture of the screen buffer.
        RenderFlag_NldSubTexture = 1 << 5,
        /// The normalized linear depth uses the second screen buffer.
        RenderFlag_NldSecondBuffer = 1 << 6,
    };

    /// The state flags of the anti-alias filter's GPU stress test.
    enum FilterAaFlag : u8 {
        /// The FXAA parameters were replaced by the stress analyzer's values.
        FilterAaFlag_StressTestActive = 1 << 0,
    };

    /// The flags that select how the G-Buffer is bound for drawing.
    enum GBufferFlag : u8 {
        /// Registers the G-Buffer textures with the debug texture page after expanding them.
        GBufferFlag_DebugTexturePage = 1 << 2,
        /// Registers the pre-shading textures with the debug texture page.
        GBufferFlag_PreShadingDebugTexturePage = 1 << 3,
        /// The G-Buffer is bypassed and the scene is drawn into the default framebuffer.
        GBufferFlag_BindDefaultFrameBuffer = 1 << 5,
    };

    /// The render buffers and textures of the scene.
    RenderBufferContext* mRenderBufferContext;  // 0x250
    /// The buffer that keeps copies of previously rendered frames around. It is mutable because
    /// the const calculation steps advance the buffer.
    mutable agl::fctr::FrameRateControlBuffer mFrameRateControlBuffer;  // 0x258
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

#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
class Viewport;
}  // namespace sead

namespace agl {
class DrawContext;
class RenderBuffer;
class TextureData;
class TextureSampler;

namespace pfx {
class AutoExposure;
class Bloom;
class ColorCorrection;
class DepthOfField;
class FlareFilter;
class GlareFilter;
class HDRCompose;
}  // namespace pfx
}  // namespace agl

namespace gsys {

class ModelSceneContext;
class ModelSceneGI;
class ParticleScene;

/// The component that owns the scene's post effects.
class ModelScenePfx : public ModelSceneComponent, public agl::utl::IParameterObj {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumViews;  // 0x00
    };

    /// The argument passed to the HDR compose replacer callback. It carries everything the
    /// callback needs to compose the HDR image itself instead of HDRCompose::draw.
    struct HDRComposeReplacerArg {
        const ModelSceneContext* mContext;                        // 0x00
        const agl::TextureData* mTexture;                         // 0x08
        const agl::TextureSampler* mSampler0;                     // 0x10
        const agl::TextureSampler* mSampler1;                     // 0x18
        const agl::TextureSampler* mSampler2;                     // 0x20
        const agl::RenderBuffer* mRenderBuffer;                   // 0x28
        const sead::Viewport* mViewport;                          // 0x30
        const agl::TextureSampler* mBloomSampler;                 // 0x38
        const agl::TextureSampler* mColorCorrectionTableSampler;  // 0x40
        sead::Vector2f mColorCorrectionCoeff;                     // 0x48
        /// Whether the compose shader's last variation macro selects its first alternative.
        bool mIsAlternateVariation;  // 0x50
    };

    ModelScenePfx();
    ~ModelScenePfx();

    void initialize(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2);

    /// Updates the particles of the scene for the given global illumination and fade value.
    void calc(const ModelSceneGI& gi, f32 fade, bool param);
    void calcView(const ModelSceneContext& context, bool param);
    void calcViewGPU(const ModelSceneContext& context) override;

    void calcGPU();
    void calcGPUDrawBackGround() const;
    void calcGPUDrawBackGround(ModelSceneContext* context) const;

    /// True if the scene composes its HDR image.
    bool isHDRComposeEnabled() const;
    /// True if the scene grades its image with a colour correction.
    bool isColorCorrectionEnabled() const;
    /// Returns the colour correction effect, if it has been created.
    agl::pfx::ColorCorrection* getColorCorrection() const { return mColorCorrection; }
    /// True if the bloom effect is enabled for the view with the given index; -1 asks for all
    /// views.
    bool isBloomEnabled(s32 view_index) const;

    /// Draws the depth of field effect with the colour texture of @a texture.
    void drawDOF(agl::DrawContext* draw_context, ModelSceneContext* context,
                 const agl::TextureData* texture) const;
    void drawGlareFilter(agl::DrawContext* draw_context, const ModelSceneContext& context) const;
    void drawFlareFilter(agl::DrawContext* draw_context, const ModelSceneContext& context,
                         const agl::TextureData& texture) const;
    void drawBloom(agl::DrawContext* draw_context, ModelSceneContext* context,
                   const agl::TextureData* texture) const;
    void drawHDRCompose(agl::DrawContext* draw_context, const ModelSceneContext& context,
                        const agl::TextureData& texture, const agl::TextureSampler* sampler0,
                        const agl::TextureSampler* sampler1, const agl::TextureSampler* sampler2,
                        const agl::RenderBuffer& render_buffer,
                        const sead::Viewport& viewport) const;
    void drawAutoExposure(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    void drawDebug(agl::DrawContext* draw_context, const ModelSceneContext& context) const override;

    /// Releases the render buffers the view with the given index owns.
    void release(int view_index) const;

    void attachHostIO(sead::hostio::Node* node) override;

private:
    friend class ModelScene;

    /// Bit 0 selects whether the bloom is drawn into its own buffer for the HDR compose pass.
    u32 mBloomDrawFlags;  // 0x280
    /// Bit 0 makes the HDR compose pass bypass the replacer callback.
    u32 mHDRComposeFlags;  // 0x284

    agl::pfx::Bloom* mBloom;                      // 0x288
    u8 _290[0x8];                                 // 0x290
    agl::pfx::DepthOfField* mDepthOfField;        // 0x298
    agl::pfx::AutoExposure* mAutoExposure;        // 0x2a0
    agl::pfx::ColorCorrection* mColorCorrection;  // 0x2a8
    agl::pfx::GlareFilter* mGlareFilter;          // 0x2b0
    agl::pfx::FlareFilter* mFlareFilter;          // 0x2b8
    agl::pfx::HDRCompose* mHDRCompose;            // 0x2c0
    /// Invoked in place of HDRCompose::draw while it holds a real callback; mutable because
    /// drawHDRCompose is const but the callback is not.
    mutable sead::AnyDelegate2<agl::DrawContext*, const HDRComposeReplacerArg&>
        mHDRComposeReplacer;  // 0x2c8
};
KSYS_CHECK_SIZE_NX150(ModelScenePfx, 0x2e8);

}  // namespace gsys

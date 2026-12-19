#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadViewport.h>
#include <math/seadVector.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"
#include "utility/aglDynamicTextureAllocator.h"

namespace agl {
class DrawContext;
}

namespace agl::lght {

/// The screen space indirect light effect.
///
/// The effect builds a reprojection buffer of the previous frame and reduces the indirect light
/// buffer of a view into a pyramid of half resolution buffers.  The reduced levels are combined
/// back and expanded to the resolution of the model light buffer.
class SSII {
public:
    /// What the flags of the effect select; the game sets them to configure the effect.
    enum Flag : u32 {
        /// Set by initialize(); every entry point returns early while it is clear.
        Flag_Initialized = 1u << 0,
        /// The reprojection buffer of the view is (re)allocated and cleared.
        Flag_UseReprojection = 1u << 6,
        /// A second reduce pass reads the pre-rendered color buffer of the view as well.
        Flag_ReduceWithPreRender = 1u << 30,
    };

    /// One of the buffers the effect renders into: the texture the buffer was created from, the
    /// sampler the shader reads it with and the render target it is drawn into.
    class TexBuf {
    public:
        void init(agl::DrawContext* draw_context, const agl::TextureData* texture_data, u32 width,
                  u32 height) const;

        /// Frees the texture when the buffer allocated it and forgets the buffer.
        void release() const {
            if (mIsAllocated)
                utl::DynamicTextureAllocator::instance()->free(mTextureData);
            mTextureData = nullptr;
            mIsAllocated = false;
            mIsUsed = false;
        }

        mutable const agl::TextureData* mTextureData = nullptr;  // 0x000
        mutable TextureSampler mTextureSampler;                  // 0x008
        mutable RenderBuffer mRenderBuffer;                      // 0x178
        mutable RenderTargetColor mRenderTargetColor;            // 0x1e0
        mutable sead::Viewport mViewport;                        // 0x358
        mutable u32 mWidth = 0;                                  // 0x380
        mutable u32 mHeight = 0;                                 // 0x384
        /// Set when the texture was allocated by the dynamic texture allocator; release frees it.
        mutable bool mIsAllocated = false;  // 0x388
        mutable bool mIsUsed = false;       // 0x389
    };
    KSYS_CHECK_SIZE_NX150(TexBuf, 0x390);

    /// A reduction pyramid of a view: the buffer of the reduced levels and the size the level
    /// covers.
    class ReduceBuffer : public sead::Buffer<TexBuf> {
    public:
        u32 mWidth = 0;   // 0x10
        u32 mHeight = 0;  // 0x14
    };
    KSYS_CHECK_SIZE_NX150(ReduceBuffer, 0x18);

    /// How one level of a reduction pyramid is rendered. The level fields are filled from the
    /// permutation table of the quality setting and the macro fields select the shader variation
    /// the pass is drawn with; the remaining fields scale the pass. The exact meaning of the
    /// fields that neither applyQualitySetting_() nor drawSSII_() reads is inferred from how they
    /// are written.
    struct RedBufRenderSetting {
        s32 mLevel;        // 0x00
        s32 mLevelSub;     // 0x04
        s32 mMacroValue0;  // 0x08
        s32 mMacroValue1;  // 0x0c
        f32 mScale;        // 0x10
        s32 mMacroValue2;  // 0x14
        s32 mEnable;       // 0x18
        f32 mWeight;       // 0x1c
    };
    KSYS_CHECK_SIZE_NX150(RedBufRenderSetting, 0x20);

    /// One view's worth of the buffers the effect draws into.
    class Context {
    public:
        s32 mIndex;                                    // 0x000
        cull::ViewFrustumCulling mViewFrustumCulling;  // 0x004
        /// Padding up to the reduction pyramids.
        u8 _23c[0x240 - 0x23c];  // 0x23c
        /// The reduction pyramids of the view; built by the draw pass.
        u8 _240[0x2a8 - 0x240];              // 0x240
        mutable TexBuf mReprojectionTexBuf;  // 0x2a8
        /// The size the reprojection buffer is allocated with.
        mutable u32 mReprojectionWidth = 0;   // 0x638
        mutable u32 mReprojectionHeight = 0;  // 0x63c
        u8 _640[0x6a8 - 0x640];               // 0x640
        /// The projection scale and offset the reprojection pass is drawn with.
        sead::Vector2f mProjectionScale;   // 0x6a8
        sead::Vector2f mProjectionOffset;  // 0x6b0
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x6b8);

    virtual ~SSII();

    void applyQualitySetting_();
    void calcView(s32 view_index, const cull::ViewFrustumCulling& view_frustum);
    void calcGPU();
    void calcViewGPU(s32 view_index);

    void draw(agl::DrawContext* draw_context, s32 view_index, const RenderBuffer& render_buffer,
              const sead::Viewport& viewport, const agl::TextureData& texture_data0,
              const agl::TextureData& texture_data1, const agl::TextureData& texture_data2,
              const agl::TextureData& texture_data3) const;
    void draw(agl::DrawContext* draw_context, s32 view_index, const RenderBuffer& render_buffer,
              const RenderBuffer& render_buffer2, const sead::Viewport& viewport,
              const agl::TextureData& texture_data0, const agl::TextureData& texture_data1,
              const agl::TextureData& texture_data2, const agl::TextureData& texture_data3) const;
    void draw(agl::DrawContext* draw_context, s32 view_index, const RenderBuffer& render_buffer,
              const sead::Viewport& viewport, const agl::TextureData& texture_data0,
              const agl::TextureData& texture_data1) const;
    void draw(agl::DrawContext* draw_context, s32 view_index, const RenderBuffer& render_buffer,
              const RenderBuffer& render_buffer2, const sead::Viewport& viewport,
              const agl::TextureData& texture_data0, const agl::TextureData& texture_data1) const;

    /// Copies the reprojection buffer of the view for the previous frame into a texture.
    void setReprojectionBuffer(agl::DrawContext* draw_context, s32 view_index,
                               const agl::TextureData& texture_data) const;

private:
    void draw_(agl::DrawContext* draw_context, s32 view_index, const RenderBuffer* render_buffer,
               const RenderBuffer* render_buffer2, const sead::Viewport& viewport,
               const agl::TextureData* texture_data0, const agl::TextureData* texture_data1,
               const agl::TextureData* texture_data2, const agl::TextureData* texture_data3,
               const agl::TextureData* texture_data4) const;
    bool allocReprojectionBuffer_(agl::DrawContext* draw_context, s32 view_index) const;
    void drawReduce_(agl::DrawContext* draw_context, s32 view_index, s32 level,
                     const RenderBuffer& render_buffer, const TextureSampler& texture_sampler,
                     bool is_first) const;
    void drawReduceWithPreRender_(agl::DrawContext* draw_context, s32 view_index, s32 level,
                                  const RenderBuffer& render_buffer,
                                  const TextureSampler& texture_sampler0,
                                  const TextureSampler& texture_sampler1) const;
    void drawSSII_(agl::DrawContext* draw_context, s32 view_index,
                   const RedBufRenderSetting& setting, const RenderBuffer& render_buffer,
                   const sead::Viewport& viewport, const ReduceBuffer& reduce_buffer0,
                   const ReduceBuffer& reduce_buffer1, bool is_first) const;
    /// Draws one level of the reference pass, which combines the reduced levels of a view with
    /// the reprojection buffer of the previous frame. The weight and the two macro values come
    /// from the render setting of the level.
    void drawRef_(agl::DrawContext* draw_context, s32 view_index, f32 weight, s32 macro_value0,
                  s32 macro_value1, const RenderBuffer& render_buffer,
                  const sead::Viewport& viewport, const ReduceBuffer& reduce_buffer0,
                  const ReduceBuffer& reduce_buffer1, const ReduceBuffer& reduce_buffer2) const;
    /// Reduces the flickering of the SSII result with the two samplers it is given.
    void drawAntiHowling_(agl::DrawContext* draw_context, s32 view_index,
                          const RenderBuffer& render_buffer, const TextureSampler& texture_sampler0,
                          const TextureSampler& texture_sampler1) const;
    /// Expands a level of the reduced indirect light back to the resolution of \a render_buffer.
    void drawExpand_(agl::DrawContext* draw_context, s32 view_index,
                     const RenderBuffer& render_buffer, const TextureSampler& texture_sampler0,
                     const TextureSampler& texture_sampler1, const TextureSampler& texture_sampler2,
                     const TextureSampler& texture_sampler3, const TextureSampler& texture_sampler4,
                     const TextureSampler* texture_sampler5, const TextureSampler* texture_sampler6,
                     s32 level, bool is_first) const;

    u32 mFlags;                       // 0x008
    sead::Buffer<Context> mContexts;  // 0x010
    /// The graphics contexts the passes of the effect are drawn with. The original holds four of
    /// them of 0x74 bytes each (at 0x20, 0x94, 0x108 and 0x17c); sead::GraphicsContext is 0x78
    /// bytes in this tree, so the array ends 0x10 bytes later here.
    sead::GraphicsContext mGraphicsContexts[4];  // 0x020
    /// Padding up to the reduction level counts. In the original the contexts end at 0x1f0 and
    /// the level values the passes of draw_() are drawn at sit between there and 0x208.
    u8 _200[0x208 - 0x200];  // 0x200
    /// The number of reduction levels of the view and of the reflection reprojection.
    s32 mReduceLevelNum;  // 0x208
    s32 mRefLevelNum;     // 0x20c
    /// The level the model light buffer holds.
    s32 mModelLightLevel;  // 0x210
    /// The difference between the number of levels and the level offset.
    s32 mLevelNumDelta;      // 0x214
    u8 _218[0x22c - 0x218];  // 0x218
    /// The strength of the SSII pass; the ssii and ssii_ref passes scale the indirect light with
    /// it.
    f32 mIntensity;  // 0x22c
    /// The value the anti-howling pass is drawn with, the only uniform of its shader.
    f32 mAntiHowlingStrength;  // 0x230
    /// The two values the reference pass reads after the intensity; what the ssii_ref shader
    /// does with them cannot be told from the code that sets the uniforms.
    f32 mRefValue0;                                           // 0x234
    f32 mRefValue1;                                           // 0x238
    sead::Buffer<RedBufRenderSetting> mRedBufRenderSettings;  // 0x240
    s32 mModelLightLevelIndex;                                // 0x250
    s32 mReduceSettingIndex;                                  // 0x254
    s32 mReduceLevelIndex;                                    // 0x258
    s32 mRefLevelIndex;                                       // 0x25c
    s32 mLevelOffset;                                         // 0x260
    s32 mBaseLevelNum;                                        // 0x264
    s32 mLevelNumRequested;                                   // 0x268
};

}  // namespace agl::lght

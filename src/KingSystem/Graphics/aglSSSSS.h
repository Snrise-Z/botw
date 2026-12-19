#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadColor.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadViewport.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"
#include "utility/aglDynamicTextureAllocator.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace agl::lght {

/// The screen-space subsurface scattering effect.
///
/// The effect reduces the model light buffer of a view into a pyramid of half resolution buffers,
/// blurs the levels of the pyramid, merges them back into one SSS buffer and expands that buffer
/// back to the resolution the model is rendered with.
///
/// NOTE: sead::GraphicsContext is 0x78 bytes in this tree while the original's is 0x74 (its
/// constructor stops at 0x70 and a whole context is copied with a 0x74 byte memcpy in
/// agl::pfx::DepthOfField::drawCompose_). The six graphics contexts below are 0x74 bytes apart in
/// the original, so every member after them sits 0x18 bytes further along here than in the
/// original binary; the offsets in the comments are the original ones.
class SSSSS : public sead::IDisposer, public sead::hostio::Node {
public:
    /// What the flags of the effect select; gsys sets them to configure the effect.
    enum Flag : u32 {
        /// Set by initialize(); every entry point returns early while it is clear.
        Flag_Initialized = 1u << 0,
        /// Selects the first variation of the merge shader; the merge pass tests it to pick the
        /// macro. It is set by the caller like the other flags.
        Flag_MergeSSSFirstVariation = 1u << 2,
        /// The model light buffer holds the final result, so draw() keeps it and
        /// getSSSBufferSampler() reads it instead of an SSS buffer.
        Flag_UseModelLight = 1u << 3,
        /// The model SSS colour buffer is created and the colour reduction is drawn.
        Flag_SSSColor = 1u << 4,
        /// The SSS buffers of the view are merged into the merged SSS buffer.
        Flag_MergeSSS = 1u << 5,
        /// The reduced SSS buffer holds the reduced model light.
        Flag_ReducedSSS = 1u << 6,
        /// The SSS result is expanded from the merged SSS buffer.
        Flag_ExpandSSS = 1u << 7,
        /// The expand SSS buffer is created with twice the size of the merged SSS buffer.
        Flag_ExpandSSSSize2 = 1u << 8,
        /// The SSS buffers of the view are weight-merged instead of blurred.
        Flag_WeightMergeSSS = 1u << 10,
        /// The source of the weight merge is reduced into itself first.
        Flag_WeightMergeReduce = 1u << 11,
        /// The SSS result is expanded with the per-level SSS colours instead of blurred.
        Flag_ExpandSSSColor = 1u << 20,
        /// The full difference SSS buffer is created and drawn instead of the expand SSS buffer.
        Flag_FullDifSSS = 1u << 21,
        /// The buffer a merge or expand pass drew into is reduced into itself afterwards.
        Flag_ReduceResult = 1u << 22,
    };

    /// What the draw callback of the effect is called with once the buffers of the view have been
    /// set up.
    struct CallbackArg {
        /// The render buffer of the view the effect renders into.
        RenderBuffer* mRenderBuffer;  // 0x00
        /// The draw context the effect is drawn with.
        DrawContext* mDrawContext;  // 0x08
        /// True while the model SSS colour buffer is reduced as well.
        bool mIsSSSColorReduced;  // 0x10
        /// The view that is drawn.
        s32 mViewIndex;  // 0x14
    };
    KSYS_CHECK_SIZE_NX150(CallbackArg, 0x18);

    /// One of the buffers the effect renders into: the texture it was created from, the sampler
    /// the shader reads it with and the render target it is drawn into. The render target is a
    /// depth target when the buffer was created from a depth texture.
    class TexBuf {
    public:
        void init(agl::DrawContext* draw_context, const agl::TextureData* texture_data) const;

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
        mutable RenderTargetDepth mRenderTargetDepth;            // 0x358
        mutable sead::Viewport mViewport;                        // 0x4d0
        mutable u32 mWidth = 0;                                  // 0x4f8
        mutable u32 mHeight = 0;                                 // 0x4fc
        /// Bit of the reduction level the buffer holds, set when the reduction chain is built.
        mutable u32 mLevelMask = 0;  // 0x500
        /// Set when the texture was allocated by the dynamic texture allocator; release frees it.
        mutable bool mIsAllocated = false;  // 0x504
        mutable bool mIsUsed = false;       // 0x505
        mutable bool mIsDepth = false;      // 0x506
    };
    KSYS_CHECK_SIZE_NX150(TexBuf, 0x508);

    /// One view's worth of the buffers the effect draws into.
    class Context {
    public:
        /// Bit 0 is set when the buffers of this context have been built.
        enum Flag : u32 {
            Flag_Built = 1u << 0,
        };

        Context();

    private:
        u32 mIndex;                                    // 0x000
        cull::ViewFrustumCulling mViewFrustumCulling;  // 0x004
        u8 _23c[0x240 - 0x23c];                        // 0x23c
        RenderBuffer mRenderBuffer;                    // 0x240
        TexBuf mModelLightTexBuf;                      // 0x2a8, "model_light_buf"
        TexBuf mModelSSSColorTexBuf;                   // 0x7b0, "model_sss_color_buf"
        TexBuf mModelDepthTexBuf;                      // 0xcb8, "model_depth_buf"
        TexBuf mExpandSSSTexBuf;                       // 0x11c0, "expand sss"
        TexBuf mMergedSSSTexBuf;                       // 0x16c8, "merged sss"
        TexBuf mFullDifSSSTexBuf;                      // 0x1bd0, "full dif sss"
        sead::Buffer<TexBuf*> mSSSTexBufs;             // 0x20d8
        /// The buffers the blur reduction of the view is drawn into.
        sead::Buffer<TexBuf> mBlurReduceTexBufs;   // 0x20e8, "blur_reduce"
        sead::Buffer<TexBuf> mColorReduceTexBufs;  // 0x20f8, "color_reduce"
        sead::Buffer<TexBuf> mTempReduceTexBufs;   // 0x2108, "temp_reduce"
        TexBuf mReducedSSSTexBuf;                  // 0x2118, "no_sss"
        TexBuf mTempTexBuf;                        // 0x2620, "blur_temp"
        /// The state of the view, set by draw() and release().
        mutable u32 mFlags;  // 0x2b28
        /// The level of the reduction chain the model light buffer holds.
        mutable s32 mBaseLevel;  // 0x2b2c
        /// The number of levels the reduction chain of the view has.
        mutable s32 mLevelNum;  // 0x2b30
        /// The first level that is reduced; the levels of the colour reduction start here.
        mutable s32 mColorLevelNum;  // 0x2b34
        /// The number of blur passes the view is drawn with.
        mutable s32 mBlurPassNum;   // 0x2b38
        u8 _2b3c[0x2b40 - 0x2b3c];  // 0x2b3c

        friend class SSSSS;
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x2b40);

    SSSSS();
    ~SSSSS() override;

    void initialize(s32 view_num, sead::Heap* heap);
    void calcView(s32 view_index, const agl::cull::ViewFrustumCulling& view_frustum);
    void calcGPU() const;
    void calcViewGPU(s32 view_index) const;
    void draw(agl::DrawContext* draw_context, s32 view_index, const sead::Viewport& viewport) const;
    void release(s32 view_index) const;
    const TextureSampler& getSSSBufferSampler(s32 view_index) const;

private:
    /// Allocates one of the single-level 2D textures the effect's buffers are created from.
    TextureData* allocTexture_(agl::DrawContext* draw_context, const sead::SafeString& name,
                               TextureFormat format, u32 width, u32 height) const {
        return utl::DynamicTextureAllocator::instance()->alloc(
            draw_context, name, format, width, height, 1, nullptr,
            static_cast<utl::DynamicTextureAllocator::AllocateType>(0), true, false);
    }

    void drawReduce_(agl::DrawContext* draw_context, s32 view_index,
                     const RenderBuffer& render_buffer, const TextureSampler& texture_sampler,
                     bool is_first, f32 weight) const;
    void drawExpandSSS_(agl::DrawContext* draw_context, s32 view_index,
                        const RenderBuffer& render_buffer, const TextureSampler& texture_sampler,
                        const sead::Color4f& color, f32 weight) const;
    void drawWeightMerge_(agl::DrawContext* draw_context, s32 view_index, s32 color_index,
                          const RenderBuffer& render_buffer, const TextureSampler& texture_sampler0,
                          const TextureSampler& texture_sampler1, f32 weight) const;
    void drawBlur_(agl::DrawContext* draw_context, s32 view_index,
                   const RenderBuffer& render_buffer, const TextureSampler& texture_sampler0,
                   const TextureSampler& texture_sampler1, const TextureSampler& texture_sampler2,
                   bool is_first, f32 weight) const;
    void drawMerge_(agl::DrawContext* draw_context, s32 view_index,
                    const RenderBuffer& render_buffer, const TextureSampler& texture_sampler0,
                    const TextureSampler& texture_sampler1, const TextureSampler& texture_sampler2,
                    const TextureSampler* reduced_texture_sampler,
                    const TextureSampler& depth_texture_sampler) const;

    u32 mFlags;                               // 0x028
    mutable sead::Buffer<Context> mContexts;  // 0x030
    /// Called with the callback argument once the buffers of the view have been set up.
    sead::IDelegate1<const CallbackArg&>* mCallbackDelegate;  // 0x040
    /// The delegate gsys stores the callback in.
    u8 _48[0x20];                                // 0x048
    sead::GraphicsContext mGraphicsContexts[6];  // 0x068 (original: 0x68, 0xdc, 0x150, 0x1c4,
                                                 //        0x238, 0x2ac)
    /// The color the blur passes scatter the SSS light with.
    sead::Color4f mBlurColor;  // 0x338 (original: 0x320)
    /// Scales the blurred SSS light the blur passes write.
    f32 mBlurScale;  // 0x348 (original: 0x330)
    /// The level the model light buffer is created at, clamped to the levels of the view.
    s32 mModelLightLevel;  // 0x34c (original: 0x334)
    /// The number of blur passes; at most three are used.
    s32 mBlurPassNum;  // 0x350 (original: 0x338)
    /// The number of levels before the blur passes start.
    s32 mColorLevelNum;  // 0x354 (original: 0x33c)
    /// The number of levels every blur pass covers.
    s32 mBlurLevelNum;  // 0x358 (original: 0x340)
    /// The depth scale the merge pass applies to the scene depth.
    f32 mMergeDepthScale;  // 0x35c (original: 0x344)
    /// The SSS colour of each level; the expand pass of a level normalises it with the colours of
    /// the other levels.
    sead::Color4f mSSSColor[3];               // 0x360 (original: 0x348)
    TextureData mTextureData;                 // 0x390 (original: 0x378)
    TextureSampler mTextureSampler;           // 0x4b8 (original: 0x4a0)
    utl::DebugTexturePage mDebugTexturePage;  // 0x628 (original: 0x610)
};
KSYS_CHECK_SIZE_NX150(SSSSS, 0x868);

}  // namespace agl::lght

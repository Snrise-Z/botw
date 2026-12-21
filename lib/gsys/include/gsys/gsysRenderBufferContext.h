#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <gfx/seadViewport.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>

#include <common/aglGPUMemAddr.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <common/aglTextureData.h>
#include <common/aglTextureEnum.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace agl::cull {
class ViewFrustumCulling;
}

namespace gsys {

class GBuffer;
class GPUStressAnalyzer;

/// Holds the render buffers and textures that are used to render one scene.
class RenderBufferContext : public sead::hostio::Node {
public:
    /// The render targets and texture samplers for one screen buffer.
    class BufferData {
    public:
        BufferData();
        ~BufferData();

        /// Enables or disables the hierarchical Z buffer for this screen buffer.
        void enableHiZ(bool enable);

    private:
        friend class ModelSceneContext;
        friend class ModelSceneBuffer;
        friend class ModelSceneFx;
        friend class RenderBufferContext;
        friend class ModelScene;
        friend class ModelSceneGI;

        agl::RenderBuffer mRenderBuffer;        // 0x000
        agl::RenderTargetColor mColor0;         // 0x068
        agl::RenderTargetColor mColor1;         // 0x1e0
        agl::RenderTargetColor mColor2;         // 0x358
        agl::RenderTargetDepth mDepth;          // 0x4d0
        agl::TextureData* mTexture0 = nullptr;  // 0x648
        agl::TextureData* mTexture1 = nullptr;  // 0x650
        agl::TextureData* mTexture2 = nullptr;  // 0x658
        agl::TextureSampler mSampler0;          // 0x660
        agl::TextureSampler mSampler1;          // 0x7d0
        agl::TextureSampler mSampler2;          // 0x940
        agl::TextureSampler mSampler3;          // 0xab0
        /// Address of the hierarchical Z buffer that enableHiZ() installs in the depth target.
        agl::GPUMemAddrBase mHiZAddr;  // 0xc20
        sead::Viewport mViewport;      // 0xc38
    };
    KSYS_CHECK_SIZE_NX150(BufferData, 0xc60);

    /// The full set of buffers, textures and viewports for one screen buffer and its layers.
    class Context {
    public:
        Context();
        ~Context();

        /// The per-view render flags of the screen buffer.
        enum RenderFlag : u32 {
            /// The normalized linear depth pass is drawn for this view.
            RenderFlag_NLD = 1 << 0,
            /// The half resolution normalized linear depth buffers are drawn for this view.
            RenderFlag_HalfNLD = 1 << 13,
            /// The blur adjust pass of the normalized linear depth buffer is drawn for this view.
            RenderFlag_NLDBlurAdjust = 1 << 14,
            /// The indirect (local reflection) pass of the view is drawn.
            RenderFlag_Indirect = 1 << 19,
            /// The water pass of the view is drawn.
            RenderFlag_Water = 1 << 20,
            /// The reduced buffer pass of the view is drawn.
            RenderFlag_ReducedBuffer = 1 << 21,
            /// The reduced quarter buffer pass of the view is drawn.
            RenderFlag_ReducedQuarter = 1 << 22,
        };

        /// State flags of the screen buffer; they tell which of its buffers hold valid data.
        enum Flag : u32 {
            /// The colour target of the screen buffer is copied with the gamma 2.2 filter.
            Flag_Gamma = 1 << 0,
            /// The colour target of the screen buffer is valid and is allocated again.
            Flag_ColorTarget = 1 << 1,
            /// The colour target of the screen buffer is allocated as R8_G8_B8_A8_uNorm instead of
            /// the context's colour format.
            Flag_ColorTargetRGBA8 = 1 << 2,
            /// The normalized linear depth buffers were updated in this frame.
            Flag_NLDUpdated = 1 << 3,
            /// The screen buffer was allocated and cleared at least once since invalidate().
            Flag_Allocated = 1 << 4,
            /// The screen buffer was cleared when it was last allocated, so its depth buffer can
            /// be expanded into the half and quarter resolution buffers.
            Flag_Cleared = 1 << 5,
            /// The view of the screen buffer is not orthographic, so the normalized linear depth
            /// pass uses the perspective depth variation.
            Flag_Perspective = 1 << 6,
        };

        /// Bits of mValidFlags: the buffers of the screen buffer that hold valid data. The
        /// G-Buffer buffers and the reduced buffers own a group of bits each; releasing such a
        /// group invalidates the G-Buffer buffer of the group once none of its bits is valid.
        enum ValidFlag : u32 {
            /// The colour target of the full resolution buffer.
            ValidFlag_FullColor = 1 << 0,
            /// The full resolution albedo buffer of the G-Buffer.
            ValidFlag_GBufferAlbedo = (1 << 1) | (1 << 6),
            /// The full resolution normal buffer of the G-Buffer.
            ValidFlag_GBufferNormal = (1 << 2) | (1 << 7),
            /// The full resolution material ID buffer of the G-Buffer.
            ValidFlag_GBufferMaterialId = (1 << 3) | (1 << 8),
            /// The full resolution emission buffer of the G-Buffer.
            ValidFlag_GBufferEmission = (1 << 4) | (1 << 9),
            /// The full resolution shadow buffer of the G-Buffer.
            ValidFlag_GBufferShadow = (1 << 5) | (1 << 10),
            /// The colour target of the half resolution buffer.
            ValidFlag_HalfColor = 1 << 11,
            /// The depth target of the half resolution buffer.
            ValidFlag_HalfDepth = 1 << 12,
            /// The edge adjust texture that the normalized linear depth pass samples.
            ValidFlag_NLDEdgeAdjust = 1 << 13,
            /// The blur adjust buffer that the second normalized linear depth pass draws.
            ValidFlag_NLDBlurAdjust = 1 << 14,
            /// The colour target of the quarter resolution buffer.
            ValidFlag_QuarterColor = 1 << 15,
            /// The depth target of the quarter resolution buffer.
            ValidFlag_QuarterDepth = 1 << 16,
            /// The half resolution normal buffer of the G-Buffer.
            ValidFlag_GBufferHalfNormal = (1 << 17) | (1 << 18),
            /// The buffers of the reduced quarter buffer pass.
            ValidFlag_QuarterBuffers = (1 << 19) | (1 << 20) | (1 << 21) | (1 << 22),
        };

    private:
        friend class ModelSceneBuffer;
        friend class ModelSceneContext;
        friend class ModelSceneFx;
        friend class RenderBufferContext;
        friend class VfxDrawProcedural;
        friend class ModelScene;
        friend class ModelSceneGI;

        u32 mFlags = 0;             // 0x0000: Context::Flag
        u32 mRenderFlags = 0;       // 0x0004: Context::RenderFlag
        u32 mValidFlags = 0;        // 0x0008: Context::ValidFlag
        sead::Viewport mViewport0;  // 0x0010

        agl::RenderBuffer mRenderBuffer0;  // 0x0038
        agl::RenderTargetColor mColor0;    // 0x00a0
        agl::TextureData mTexture0;        // 0x0218
        agl::TextureSampler mSampler0;     // 0x0340
        /// The size of the screen buffer in framebuffer pixels, scaled by the resolution scale;
        /// the copy pass scales the texture coordinates with its reciprocal.
        sead::Vector2f mCopyScale;         // 0x04b0
        BufferData mBufferData[3];         // 0x04b8
        agl::RenderBuffer mRenderBuffer1;  // 0x29d8
        agl::RenderTargetColor mColor1;    // 0x2a40
        /// The colour texture of the half resolution reduced buffer that beginHalfBuffer()
        /// allocates and endHalfBuffer() releases.
        agl::TextureData* mHalfColorTexture;  // 0x2bb8
        agl::TextureSampler mSampler1;        // 0x2bc0
        sead::Viewport mViewport1;            // 0x2d30
        agl::RenderBuffer mRenderBuffer2;     // 0x2d58
        agl::RenderTargetColor mColor2;       // 0x2dc0
        /// The colour texture of the quarter resolution reduced buffer that beginQuarterBuffer()
        /// allocates and endQuarterBuffer() releases; it is the second mip level of
        /// mHalfColorTexture when the reduced buffer keeps a mip level for it.
        agl::TextureData* mQuarterColorTexture;  // 0x2f38
        agl::TextureSampler mSampler2;           // 0x2f40
        sead::Viewport mViewport2;               // 0x30b0
        /// The colour target texture of the anti-aliased buffer that
        /// replaceRenderBufferToAABuffer() allocates; releaseAABuffer() hands it over to the colour
        /// target of the full resolution buffer.
        agl::TextureData* mAAColorTexture;  // 0x30d8
        agl::TextureData mTexture1;         // 0x30e0
        u64 _3208;                          // 0x3208
        GBuffer* mGBuffer;                  // 0x3210
        agl::UniformBlock mUniformBlock;    // 0x3218
        u64 _3290;                          // 0x3290
        agl::RenderTargetColor mColor3;     // 0x3298
        agl::TextureSampler mSampler3;      // 0x3410
        /// The edge adjust texture the normalized linear depth pass samples.
        agl::TextureData* mNLDEdgeAdjustTexture;  // 0x3580
        agl::RenderTargetColor mColor4;           // 0x3588
        agl::TextureSampler mSampler4;            // 0x3700
        /// The blur adjust texture the second normalized linear depth pass draws into.
        agl::TextureData* mNLDBlurAdjustTexture;  // 0x3870
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x3878);

    /// The options of the render buffers; they tell which of the buffers are allocated and how
    /// they are drawn.
    enum Option : u32 {
        /// Allocates the hierarchical Z buffer of the full resolution depth target.
        Option_EnableHiZ = 1 << 0,
        /// The reduced buffer passes are skipped: beginHalfBuffer() reports that the reduced
        /// buffer is not available, while the quarter resolution buffer pass draws into the
        /// target that is already bound and endHalfBuffer()/endQuarterBuffer() do nothing.
        Option_DisableReducedBuffer = 1 << 4,
        /// Allocates the hierarchical Z buffer of the half and quarter resolution depth targets.
        Option_EnableHiZReduced = 1 << 8,
        /// Draws the reduced buffer pass with the edge adjust variations of the shader.
        Option_ReducedBufferEdgeAdjust = 1 << 11,
        /// Allocates the colour texture of the half resolution reduced buffer with a second mip
        /// level, which the quarter resolution buffer pass then reuses as its colour target.
        Option_ReducedBufferMip = 1 << 12,
        /// The albedo buffer of the G-Buffer is reduced with nearest filtering.
        Option_GBufferAlbedoReduceNearest = 1 << 16,
        /// The normal buffer of the G-Buffer is reduced with nearest filtering.
        Option_GBufferNormalReduceNearest = 1 << 17,
        /// Renders the half and quarter resolution depth buffers with the depth reduce variation
        /// of the normalized linear depth shader.
        Option_DepthReduce = 1 << 18,
        /// Draws the reduced buffer pass without blending it onto the full resolution buffer.
        Option_DisableReducedBufferBlend = 1 << 28,
    };

    /// Switches that change how the render buffers are cleared and drawn.
    enum DebugFlag : u32 {
        /// Skips the draw of the full resolution normalized linear depth pass.
        DebugFlag_DisableNLD = 1 << 0,
        /// Skips the normalized linear depth pass of the half and quarter resolution buffers.
        DebugFlag_DisableReducedNLD = 1 << 1,
        /// Clears the render buffers with RenderBuffer::clear() instead of fastClear().
        DebugFlag_SlowClear = 1 << 2,
        /// Invalidates the GPU cache of the colour target before the anti-aliased colour target
        /// replaces it.
        DebugFlag_InvalidateAATargetCache = 1 << 3,
        /// Filters the sampler of the reduced normalized linear depth pass linearly instead of
        /// nearest.
        DebugFlag_LinearCopyFilter = 1 << 5,
        /// Skips the texture barrier that follows the normalized linear depth passes.
        DebugFlag_DisableTextureBarrier = 1 << 6,
        /// Skips the draw of the reduced buffer pass onto the full resolution buffer.
        DebugFlag_DisableReducedBufferDraw = 1 << 9,
        /// Skips the draw of the half resolution colour buffer pass.
        DebugFlag_DisableHalfBuffer = 1 << 10,
        /// Skips the clear of the half resolution reduced buffer colour target.
        DebugFlag_DisableReducedBufferClear = 1 << 11,
    };

    /// The work allocRenderBuffer() does after it has allocated the buffers.
    enum AllocFlag : u32 {
        /// Clears the render buffer; without it the buffers are only allocated.
        AllocFlag_Clear = 1 << 0,
        /// Copies the colour target of the previous screen buffer into the colour target.
        AllocFlag_CopyColor = 1 << 1,
        /// Clears the colour target as well as the depth target.
        AllocFlag_ClearColor = 1 << 2,
        /// Copies the colour target into the context texture, sharing the colour target's image
        /// memory when the context texture is at least as large.
        AllocFlag_ShareImage = 1 << 3,
    };

    RenderBufferContext();
    virtual ~RenderBufferContext();

    /// Allocates a screen buffer context and a G-Buffer for each of the given screen buffers.
    void initialize(s32 screen_buffer_num, sead::Heap* heap, sead::Heap* heap2);

    /// Sets up the screen buffer that is drawn for the given view index from its render buffer,
    /// viewport and view frustum and starts the frame it produces. The flags and the optional GPU
    /// stress analyzer select how the buffer is set up.
    void update(s32 view_index, const agl::RenderBuffer& render_buffer,
                const sead::Viewport& viewport, const agl::cull::ViewFrustumCulling* culling,
                u32 flags, const GPUStressAnalyzer* analyzer);

    /// Allocates the depth and colour targets of the screen buffer that is drawn for the given
    /// view index and clears it. The flags select which of the colour and depth targets are
    /// cleared and copied.
    void allocRenderBuffer(agl::DrawContext* draw_context, s32 view_index, u32 flags,
                           const sead::Color4f& clear_color);

    /// Expands the hierarchical Z buffer of the screen buffer that is drawn for the given view
    /// index and updates its normalized linear depth buffers.
    void expandDepthBuffer(agl::DrawContext* draw_context, s32 view_index);

    /// Updates the half or the quarter resolution normalized linear depth buffers of the screen
    /// buffer that is drawn for the given view index. The flags are the Context::ValidFlag bits
    /// that select the buffers to update, the depth reduce option selects the variation of the
    /// shader that reduces the depth buffer and the last argument selects the quarter instead of
    /// the half resolution buffer.
    void updateHalfNLD(agl::DrawContext* draw_context, s32 view_index, u32 flags, bool depth_reduce,
                       bool quarter);

    /// Updates the full resolution normalized linear depth buffer of the screen buffer that is
    /// drawn for the given view index. The edge adjust option also draws the edge and blur adjust
    /// textures the shader pass uses. If the render flags of the view select the blur adjust pass,
    /// the edge adjust texture is blurred into the blur adjust texture.
    void updateNLD(agl::DrawContext* draw_context, s32 view_index, agl::TextureFormat format,
                   bool edge_adjust);

    /// Releases the buffers of the screen buffer that is drawn for the given view index that the
    /// flag bits select and invalidates the G-Buffer buffers the released buffers were drawn into.
    void release(s32 view_index, u32 flags);

    /// Draws the colour target of the screen buffer that is drawn for the given view index into the
    /// render buffer of the context.
    void drawBack(agl::DrawContext* draw_context, s32 view_index);

    /// Replaces the colour target of the full resolution buffer of the screen buffer that is drawn
    /// for the given view index with a freshly allocated anti-aliased colour target.
    void replaceRenderBufferToAABuffer(agl::DrawContext* draw_context, s32 view_index);

    /// Hands the anti-aliased colour target that replaceRenderBufferToAABuffer() allocated over to
    /// the colour target of the full resolution buffer of the screen buffer that is drawn for the
    /// given view index.
    void releaseAABuffer(s32 view_index);

    /// Clears the render buffers of the screen buffer that is drawn for the given view index.
    void clear(s32 view_index);

    /// Copies the given texture data into the colour target of the full or the half resolution
    /// screen buffer, keeping the target's current array slice and mip level.
    void applyColorTargetTextureData(s32 view_index, const agl::TextureData& texture,
                                     bool half_resolution);

    /// Updates the half resolution copy of the indirect buffer.
    void updateHalfBuffer(agl::DrawContext* draw_context, s32 view_index);

    /// Binds the half resolution buffer and allocates it if requested.
    bool beginHalfBuffer(agl::DrawContext* draw_context, s32 view_index, bool alloc);
    void endHalfBuffer(agl::DrawContext* draw_context, s32 view_index);
    /// Binds the reduced quarter resolution buffer and allocates it if needed.
    bool beginQuarterBuffer(agl::DrawContext* draw_context, s32 view_index);
    void endQuarterBuffer(agl::DrawContext* draw_context, s32 view_index);

    /// Returns the screen buffer context that is drawn for the given view index; an out-of-range
    /// index selects the first context.
    Context& getContext(s32 view_index) {
        return static_cast<u32>(view_index) < static_cast<u32>(mScreenBufferCount) ?
                   mContexts[view_index] :
                   *mContexts;
    }
    const Context& getContext(s32 view_index) const {
        return static_cast<u32>(view_index) < static_cast<u32>(mScreenBufferCount) ?
                   mContexts[view_index] :
                   *mContexts;
    }

private:
    friend class ModelSceneBuffer;
    friend class ModelSceneContext;

    s32 mScreenBufferCount;  // 0x008
    u8 _c[0x10 - 0xc];       // 0x00c
    /// The screen buffer contexts; the entry that is drawn is selected by the view index.
    Context* mContexts;  // 0x010
    u32 mFlags;          // 0x018: Option
    u32 mDebugFlags;     // 0x01c: DebugFlag
    /// The format of the colour target that the screen buffer allocates.
    agl::TextureFormat mColorFormat;  // 0x020
    /// The format of the depth target that the screen buffer allocates.
    agl::TextureFormat mDepthFormat;  // 0x024
    /// The format of the colour target of the half resolution buffer.
    agl::TextureFormat mHalfColorFormat;  // 0x028
    /// The format of the colour texture of the half resolution reduced buffer.
    agl::TextureFormat mReducedBufferFormat;  // 0x02c
    /// The texture format of the G-Buffer albedo buffer, which is stored in sRGB when the scene
    /// configuration asks for it.
    agl::TextureFormat mGBufferAlbedoFormat;  // 0x030
    /// The texture format of the G-Buffer normal buffer, which is stored with 8 bits per channel
    /// when the scene configuration asks for it.
    agl::TextureFormat mGBufferNormalFormat;  // 0x034
    /// The texture format of the G-Buffer material ID buffer.
    agl::TextureFormat mGBufferMaterialIdFormat;  // 0x038
    /// The texture format of the full resolution normalized linear depth buffer.
    agl::TextureFormat mNLDFormat;  // 0x03c
    /// The texture format of the reduced normalized linear depth pass.
    agl::TextureFormat mNLDHalfFormat;  // 0x040
    u8 _44[0xa8 - 0x44];                // 0x044
    /// The colour the reduced buffer passes clear their colour targets with.
    sead::Color4f mReducedBufferClearColor;  // 0x0a8
    /// The coefficient the edge adjust variation of the reduced buffer pass scales with.
    f32 mReducedBufferEdgeAdjustCoeff;  // 0x0b8
};
KSYS_CHECK_SIZE_NX150(RenderBufferContext, 0xc0);

}  // namespace gsys

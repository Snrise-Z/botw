#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadViewport.h>
#include <hostio/seadHostIONode.h>

#include <common/aglGPUMemAddr.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <common/aglTextureData.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {

class GBuffer;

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
        friend class RenderBufferContext;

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
            /// The reduced quarter buffer pass is drawn for this view.
            RenderFlag_ReducedQuarter = 1 << 22,
        };

        /// The per-view state of the normalized linear depth buffer.
        enum NldFlag : u32 {
            /// The normalized linear depth of the full resolution buffer is available.
            NldFlag_FullValid = 1 << 0,
            /// The normalized linear depth of the reduced buffer is available.
            NldFlag_ReducedValid = 1 << 11,
            /// The normalized linear depth of the half resolution buffer is available.
            NldFlag_HalfValid = 1 << 12,
        };

    private:
        friend class ModelSceneBuffer;
        friend class ModelSceneContext;
        friend class RenderBufferContext;
        friend class VfxDrawProcedural;

        u32 _0 = 0;                 // 0x0000
        u32 mRenderFlags = 0;       // 0x0004: Context::RenderFlag
        u32 mNldFlags = 0;          // 0x0008: Context::NldFlag
        sead::Viewport mViewport0;  // 0x0010

        agl::RenderBuffer mRenderBuffer0;  // 0x0038
        agl::RenderTargetColor mColor0;    // 0x00a0
        agl::TextureData mTexture0;        // 0x0218
        agl::TextureSampler mSampler0;     // 0x0340
        u64 _4b0;                          // 0x04b0
        BufferData mBufferData[3];         // 0x04b8
        agl::RenderBuffer mRenderBuffer1;  // 0x29d8
        agl::RenderTargetColor mColor1;    // 0x2a40
        u64 _2bb8;                         // 0x2bb8
        agl::TextureSampler mSampler1;     // 0x2bc0
        sead::Viewport mViewport1;         // 0x2d30
        agl::RenderBuffer mRenderBuffer2;  // 0x2d58
        agl::RenderTargetColor mColor2;    // 0x2dc0
        u64 _2f38;                         // 0x2f38
        agl::TextureSampler mSampler2;     // 0x2f40
        sead::Viewport mViewport2;         // 0x30b0
        u64 _30d8;                         // 0x30d8
        agl::TextureData mTexture1;        // 0x30e0
        u64 _3208;                         // 0x3208
        GBuffer* mGBuffer;                 // 0x3210
        agl::UniformBlock mUniformBlock;   // 0x3218
        u64 _3290;                         // 0x3290
        agl::RenderTargetColor mColor3;    // 0x3298
        agl::TextureSampler mSampler3;     // 0x3410
        u64 _3580;                         // 0x3580
        agl::RenderTargetColor mColor4;    // 0x3588
        agl::TextureSampler mSampler4;     // 0x3700
        u64 _3870;                         // 0x3870
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x3878);

    RenderBufferContext();
    virtual ~RenderBufferContext();

    /// Clears the render buffers of the screen buffer that is drawn for the given view index.
    void clear(s32 view_index);

    /// Copies the given texture data into the colour target of the full or the half resolution
    /// screen buffer, keeping the target's current array slice and mip level.
    void applyColorTargetTextureData(s32 view_index, const agl::TextureData& texture,
                                     bool half_resolution);

    /// Releases the render buffers the given mask selects from the screen buffer.
    void release(s32 view_index, u32 mask);

    /// Expands the depth buffer of the screen buffer into the half resolution.
    void expandDepthBuffer(agl::DrawContext* draw_context, s32 view_index);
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
    friend class ModelSceneContext;

    s32 mScreenBufferCount;  // 0x008
    u8 _c[0x10 - 0xc];       // 0x00c
    /// The screen buffer contexts; the entry that is drawn is selected by the view index.
    Context* mContexts;   // 0x010
    u8 _18[0xc0 - 0x18];  // 0x018
};
KSYS_CHECK_SIZE_NX150(RenderBufferContext, 0xc0);

}  // namespace gsys

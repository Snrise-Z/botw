#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadViewport.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace agl::lght {

/// The screen-space subsurface scattering effect.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so only
/// the parts the decompiled callers need are declared here.
class SSSSS {
public:
    struct CallbackArg;

    /// One of the buffers the effect renders into: the texture it was created from, the sampler
    /// the shader reads it with and the render target it is drawn into. The render target is a
    /// depth target when the buffer was created from a depth texture.
    class TexBuf {
    public:
        void init(agl::DrawContext* draw_context, const agl::TextureData* texture_data) const;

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
        sead::Buffer<TexBuf> mTempReduceTexBufs;       // 0x20e8, "temp_reduce"
        sead::Buffer<TexBuf> mColorReduceTexBufs;      // 0x20f8, "color_reduce"
        sead::Buffer<TexBuf> mBlurReduceTexBufs;       // 0x2108, "blur_reduce"
        TexBuf mReducedSSSTexBuf;                      // 0x2118
        TexBuf mTempTexBuf;                            // 0x2620, "no_sss", "blur_temp"
        /// Bit 0 is set when the buffers of this context have been built.
        u32 mFlags;                 // 0x2b28
        u8 _2b2c[0x2b40 - 0x2b2c];  // 0x2b2c
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x2b40);
};

}  // namespace agl::lght

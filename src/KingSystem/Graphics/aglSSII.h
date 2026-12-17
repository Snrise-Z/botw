#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadViewport.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"

namespace agl {
class DrawContext;
}

namespace agl::lght {

/// The screen space indirect light effect.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so only
/// the parts the decompiled callers need are declared here.
class SSII {
public:
    /// One of the buffers the effect reduces the indirect light into: the texture the buffer was
    /// created from, the sampler the shader reads it with and the render target it is drawn into.
    class TexBuf {
    public:
        void init(agl::DrawContext* draw_context, const agl::TextureData* texture_data, u32 width,
                  u32 height) const;

        mutable const agl::TextureData* mTextureData = nullptr;  // 0x000
        mutable TextureSampler mTextureSampler;                  // 0x008
        mutable RenderBuffer mRenderBuffer;                      // 0x178
        mutable RenderTargetColor mRenderTargetColor;            // 0x1e0
        mutable sead::Viewport mViewport;                        // 0x358
        mutable u32 mWidth = 0;                                  // 0x380
        mutable u32 mHeight = 0;                                 // 0x384
    };
    KSYS_CHECK_SIZE_NX150(TexBuf, 0x388);
};

}  // namespace agl::lght

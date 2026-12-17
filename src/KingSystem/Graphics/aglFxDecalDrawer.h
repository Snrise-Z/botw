#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl::fx {

/// The decal drawer. The real class lives in Nintendo's agl library, which is not part of this
/// repository, so only the parts the decompiled callers need are declared here.
class DecalDrawer {
public:
    /// The buffer resolution a decal is drawn at.
    enum cResolutionMode {
        cResolutionMode_Full = 0,
        cResolutionMode_Half = 1,
        cResolutionMode_Quarter = 2,
    };

    /// The render targets and samplers of one draw context.
    class Context {
    public:
        /* 0x000 */ TextureSampler mSamplers[2];
        /* 0x2e0 */ u8 _2e0[0x08];
        /* 0x2e8 */ RenderBuffer mRenderBuffer;
        /* 0x350 */ RenderTargetColor mRenderTargetColor;
        /* 0x4c8 */ RenderTargetDepth mRenderTargetDepth;
        /* 0x640 */ u8 _640[0x08];
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x648);
};

}  // namespace agl::fx

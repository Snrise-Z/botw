#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <gfx/seadCamera.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl::lght {

/// The planar reflection effect. The real class lives in Nintendo's agl library, which is not part
/// of this repository, so only the parts the decompiled callers need are declared here.
class PlanarReflection {
public:
    struct CallbackArg;

    /// The render targets and camera of one reflection.
    class Context {
    public:
        /* 0x000 */ u8 _00[0x10];
        /* 0x010 */ RenderTargetColor mRenderTargetColor;
        /* 0x188 */ RenderTargetDepth mRenderTargetDepth;
        /* 0x300 */ RenderBuffer mRenderBuffer;
        /* 0x368 */ TextureSampler mSampler;
        /* 0x4d8 */ u8 _4d8[0x30];
        /* 0x508 */ sead::DirectCamera mCamera;
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x570);
};

}  // namespace agl::lght

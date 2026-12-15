#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <detail/aglUniformBlock.h>
#include <gfx/seadViewport.h>
#include <math/seadMatrix.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"

namespace agl::fx {

/// The occlusion renderer. The real class lives in Nintendo's agl library, which is not part of
/// this repository, so only the parts the decompiled callers need are declared here.
class OcclusionRenderer {
public:
    /// One vertex written by the occlusion renderer.
    // TODO: the vertex layout has not been decompiled yet.
    struct OcclVtx;

    /// The state of one occlusion render pass.
    class Context {
    public:
        /* 0x000 */ UniformBlock mUniformBlock;
        /* 0x078 */ u8 _078[0xa0];
        /* 0x118 */ sead::Vector4f mCol0 = sead::Vector4f::ex;
        /* 0x128 */ sead::Vector4f mCol1 = sead::Vector4f::ey;
        /* 0x138 */ sead::Vector4f mCol2 = sead::Vector4f::ez;
        /* 0x148 */ sead::Vector4f mCol3 = sead::Vector4f::ew;
        /* 0x158 */ u8 _158[0x1c] = {};
        /* 0x174 */ u8 _174[0x18];
        /* 0x18c */ cull::ViewFrustumCulling mFrustumCulling;
        /* 0x3c8 */ TextureSampler mSampler;
        /* 0x538 */ sead::Viewport mViewport;
        /* 0x560 */ RenderBuffer mRenderBuffer;
        /* 0x5c8 */ s32 mNum = 0;
        /* 0x5cc */ u8 _5cc[0x04];
        /* 0x5d0 */ void* mPtr = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x5d8);
};

}  // namespace agl::fx

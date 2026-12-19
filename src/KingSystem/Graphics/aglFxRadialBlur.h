#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <common/aglTextureData.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl::fx {

/// The radial blur post effect.
///
/// The real class is defined by the agl library, but translation units outside it (such as the
/// sead container code) cannot include the full header, so the fields and interface the decompiled
/// callers need are declared here.
class RadialBlur : public sead::hostio::Node {
public:
    /// The parameters of one blur.
    struct BlurParameter {
        BlurParameter();

        /* 0x00 */ u32 mType;
        /* 0x04 */ u32 mGroup;
        /* 0x08 */ u32 mPriority;
        /* 0x0c */ u8 mParams[0x68];
    };
    static_assert(sizeof(BlurParameter) == 0x74, "RadialBlur::BlurParameter size mismatch");

    /// The render targets and textures of one blur context.
    class Context {
    public:
        Context() { mRenderBuffer.setRenderTargetColor(0, &mRenderTargetColor); }

        /* 0x000 */ s32 mNum0 = 0;
        /* 0x004 */ u8 _04[0x04];
        /* 0x008 */ void* mPtr8 = nullptr;
        /* 0x010 */ u8 _10[0x10];
        /* 0x020 */ s32 mNum20 = 0;
        /* 0x024 */ u8 _24[0x04];
        /* 0x028 */ void* mPtr28 = nullptr;
        /* 0x030 */ TextureData* mTexture30 = nullptr;
        /* 0x038 */ void* mPtr38 = nullptr;
        /* 0x040 */ s32 mNum40 = 0;
        /* 0x044 */ u8 _44[0x04];
        /* 0x048 */ void* mPtr48 = nullptr;
        /* 0x050 */ TextureData mTextureData;
        /* 0x178 */ RenderBuffer mRenderBuffer;
        /* 0x1e0 */ RenderTargetColor mRenderTargetColor;
        /* 0x358 */ TextureSampler mSampler;
        /* 0x4c8 */ TextureData* mTexture4c8 = nullptr;
        /* 0x4d0 */ void* mPtr4d0 = nullptr;
        /* 0x4d8 */ s32 mNum4d8 = 0;
        /* 0x4dc */ u8 _4dc[0x04];
        /* 0x4e0 */ void* mPtr4e0 = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x4e8);

    virtual ~RadialBlur();

    void calc();

    // NOTE: the members are declared here because gsys fills the effect directly.
    /* 0x08 */ s32 mVisibilityNum;
    /* 0x10 */ u32* mVisibility;
    /* 0x18 */ s32 mNum;
    /* 0x20 */ BlurParameter* mElements;
    /* 0x28 */ u32 mFlags;
    /* 0x2c */ BlurParameter mInlineElement;
    /* 0xa0 */ s32 mUsedNum;
};

}  // namespace agl::fx

#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

#include <common/aglRenderBuffer.h>
#include <driver/aglNVNtexture.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

class MoviePlayer : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(MoviePlayer)

public:
    // TODO: the rest of the class has not been decompiled yet.

private:
    u64 _28;  // 0x28
    u16 _30;  // 0x30
    u8 _32;   // 0x32
    u8 _33[0x38 - 0x33];

    // lib/agl stores agl::TextureData's NVNtexture_ in untyped padding and treats the class as
    // trivially destructible, so the texture is modelled here directly.
    u8 _38[0x58];                       // 0x38
    agl::driver::NVNtexture_ mTexture;  // 0x90
    u8 _158[0x160 - 0x158];             // 0x158

    agl::RenderBuffer mRenderBuffer;  // 0x160

    // Likewise for the NVNtexture_ that agl::RenderTargetColor inherits from agl::TextureData.
    u8 _1c8[0x58];                                  // 0x1c8
    agl::driver::NVNtexture_ mRenderTargetTexture;  // 0x220
    u8 _2e8[0x340 - 0x2e8];                         // 0x2e8

    u8 _340[0x3e0 - 0x340];  // 0x340 (sead::GraphicsContext and other fields)
};
KSYS_CHECK_SIZE_NX150(MoviePlayer, 0x3e0);

}  // namespace ksys

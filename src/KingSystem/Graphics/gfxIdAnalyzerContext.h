#pragma once

#include <common/aglRenderBuffer.h>
#include <driver/aglNVNtexture.h>
#include "KingSystem/Graphics/aglGPUMemAddrBase.h"
#include "KingSystem/Graphics/aglOcclusionQuery.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// One analysis pass of the ID analyzer: its render targets, textures and queries.
struct IdAnalyzerContext {
    ~IdAnalyzerContext();

    // lib/agl stores the agl::RenderTargetColor/Depth's agl::TextureData NVNtexture_ in untyped
    // padding and treats those classes as trivially destructible, so the texture is modelled here
    // directly.
    struct RenderTarget {
        u8 _0[0x58];                        // 0x00
        agl::driver::NVNtexture_ mTexture;  // 0x58
        u8 _120[0x58];                      // 0x120
    };
    KSYS_CHECK_SIZE_NX150(RenderTarget, 0x178);

    /// A texture together with the GPU memory block backing its image.
    struct Texture {
        agl::GPUMemAddrBase mImageAddr;     // 0x00
        u8 _18[0x40];                       // 0x18
        agl::driver::NVNtexture_ mTexture;  // 0x58
        u8 _120[0x08];                      // 0x120
    };
    KSYS_CHECK_SIZE_NX150(Texture, 0x128);

    agl::UniformBlock mUniformBlock;            // 0x0000
    agl::RenderBuffer mRenderBuffer0;           // 0x0078
    RenderTarget mColorTarget0;                 // 0x00e0
    RenderTarget mDepthTarget;                  // 0x0258
    agl::TextureSampler mSampler0;              // 0x03d0
    agl::TextureSampler mSampler1;              // 0x0540
    agl::TextureSampler mSampler2;              // 0x06b0
    agl::TextureSampler mSampler3;              // 0x0820
    agl::TextureSampler mSampler4;              // 0x0990
    u64 _b00;                                   // 0x0b00
    agl::RenderBuffer mRenderBuffer1;           // 0x0b08
    RenderTarget mColorTarget1;                 // 0x0b70
    RenderTarget mColorTarget2;                 // 0x0ce8
    RenderTarget mColorTarget3;                 // 0x0e60
    RenderTarget mColorTarget4;                 // 0x0fd8
    RenderTarget mColorTarget5;                 // 0x1150
    Texture mTexture0;                          // 0x12c8
    Texture mTexture1;                          // 0x13f0
    Texture mTexture2;                          // 0x1518
    agl::RenderBuffer mRenderBuffer2;           // 0x1640
    u8 _16a8[0x50];                             // 0x16a8
    RenderTarget mColorTarget6;                 // 0x16f8
    RenderTarget mColorTarget7;                 // 0x1870
    RenderTarget mColorTarget8;                 // 0x19e8
    Texture mTexture3;                          // 0x1b60
    Texture mTexture4;                          // 0x1c88
    Texture mTexture5;                          // 0x1db0
    agl::RenderBuffer mRenderBuffer3;           // 0x1ed8
    u8 _1f40[0xb8];                             // 0x1f40
    agl::cull::OcclusionQuery mOcclusionQuery;  // 0x1ff8
};
KSYS_CHECK_SIZE_NX150(IdAnalyzerContext, 0x2088);

}  // namespace ksys::gfx

#pragma once

#include <common/aglRenderBuffer.h>
#include <driver/aglNVNtexture.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglGPUMemAddrBase.h"
#include "KingSystem/Graphics/aglOcclusionQueryBoundBox3f.h"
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

    agl::UniformBlock mUniformBlock;   // 0x0000
    agl::RenderBuffer mRenderBuffer0;  // 0x0078
    RenderTarget mColorTarget0;        // 0x00e0
    RenderTarget mDepthTarget;         // 0x0258
    agl::TextureSampler mSampler0;     // 0x03d0
    agl::TextureSampler mSampler1;     // 0x0540
    agl::TextureSampler mSampler2;     // 0x06b0
    agl::TextureSampler mSampler3;     // 0x0820
    agl::TextureSampler mSampler4;     // 0x0990
    u64 _b00;                          // 0x0b00
    agl::RenderBuffer mRenderBuffer1;  // 0x0b08
    RenderTarget mColorTarget1;        // 0x0b70
    RenderTarget mColorTarget2;        // 0x0ce8
    RenderTarget mColorTarget3;        // 0x0e60
    RenderTarget mColorTarget4;        // 0x0fd8
    RenderTarget mColorTarget5;        // 0x1150
    Texture mTexture0;                 // 0x12c8
    Texture mTexture1;                 // 0x13f0
    Texture mTexture2;                 // 0x1518
    agl::RenderBuffer mRenderBuffer2;  // 0x1640
    // Camera/view parameters and the base transform used by the analysis passes. The values are
    // set by IdAnalyzer::createContexts; none of the decompiled functions reads them yet.
    f32 mNear;                         // 0x16a8
    f32 mFar;                          // 0x16ac
    f32 mFovY;                         // 0x16b0
    f32 mViewportWidth;                // 0x16b4
    f32 mViewportHeight;               // 0x16b8
    f32 mRenderWidth;                  // 0x16bc
    f32 mRenderHeight;                 // 0x16c0
    sead::Vector4f mTransformRow0;     // 0x16c4
    sead::Vector4f mTransformRow1;     // 0x16d4
    sead::Vector4f mTransformRow2;     // 0x16e4
    u32 _16f4;                         // 0x16f4
    RenderTarget mColorTarget6;        // 0x16f8
    RenderTarget mColorTarget7;        // 0x1870
    RenderTarget mColorTarget8;        // 0x19e8
    Texture mTexture3;                 // 0x1b60
    Texture mTexture4;                 // 0x1c88
    Texture mTexture5;                 // 0x1db0
    agl::RenderBuffer mRenderBuffer3;  // 0x1ed8
    u8 _1f40[0x50];                    // 0x1f40 (not touched by any decompiled function)
    // Analysis/query state. The four flags and the five vectors are only written by
    // IdAnalyzer::createContexts (the vectors are initialised to +-FLT_MAX patterns).
    u8 mFlags;                                            // 0x1f90
    u8 mPrevFlags;                                        // 0x1f91
    u8 mAnalyzeFlags;                                     // 0x1f92
    u8 mRenderFlags;                                      // 0x1f93
    u8 _1f94[0x4];                                        // 0x1f94
    void* _1f98;                                          // 0x1f98
    sead::Vector4f mBounds0;                              // 0x1fa0
    sead::Vector4f mBounds1;                              // 0x1fb0
    sead::Vector4f mBounds2;                              // 0x1fc0
    sead::Vector4f mBounds3;                              // 0x1fd0
    sead::Vector4f mBounds4;                              // 0x1fe0
    u32 mOption;                                          // 0x1ff0
    u8 _1ff4;                                             // 0x1ff4
    agl::cull::OcclusionQueryBoundBox3f mOcclusionQuery;  // 0x1ff8
};
KSYS_CHECK_SIZE_NX150(IdAnalyzerContext, 0x2088);

}  // namespace ksys::gfx

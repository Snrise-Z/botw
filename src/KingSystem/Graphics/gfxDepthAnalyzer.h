#pragma once

#include <common/aglGPUMemBlock.h>
#include <common/aglRenderBuffer.h>
#include <container/seadBuffer.h>
#include <driver/aglNVNtexture.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Analyzes the depth buffer of the scene.
class DepthAnalyzer : public sead::hostio::Node {
public:
    DepthAnalyzer();
    virtual ~DepthAnalyzer();

    /// One analysis pass.
    struct Unit;

private:
    s32 _8 = 6;                                    // 0x08
    u8 _0c[4];                                     // 0x0c
    s32 mNumUnits = 0;                             // 0x10
    Unit* mUnits = nullptr;                        // 0x18
    void* _20 = nullptr;                           // 0x20
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0x28
    s32 _268 = 3;                                  // 0x268
    s32 _26c = 3;                                  // 0x26c
    sead::Buffer<f32> mBuffer;                     // 0x270
    f32 _280 = 0.0f;                               // 0x280
    u8 _284 = 1;                                   // 0x284
    f32 _288 = 4.0f;                               // 0x288
    f32 _28c = 1.5f;                               // 0x28c
    f32 _290 = 1.5f;                               // 0x290
    f32 _294 = 0.15f;                              // 0x294
    f32 _298 = 1.0f;                               // 0x298
    f32 _29c = 0.001f;                             // 0x29c
    f32 _2a0 = 0.4f;                               // 0x2a0
    f32 _2a4 = 1.0f;                               // 0x2a4
    f32 _2a8 = 200.0f;                             // 0x2a8
    f32 _2ac = 1.5f;                               // 0x2ac
    f32 _2b0 = 0.7f;                               // 0x2b0
};
KSYS_CHECK_SIZE_NX150(DepthAnalyzer, 0x2b8);

/// A set of textures that is shared by one analysis pass.
struct DepthAnalyzer::Unit {
    /// A texture and the memory block that backs it.
    struct Texture {
        u8 _0[0x58];                        // 0x000
        agl::driver::NVNtexture_ mTexture;  // 0x058
        u8 _120[8];                         // 0x120
        agl::GPUMemBlock<u8> mMemBlock;     // 0x128
    };
    KSYS_CHECK_SIZE_NX150(Texture, 0x160);

    /// A colour render target. Its texture is modelled directly because lib/agl stores the
    /// agl::TextureData NVNtexture_ in untyped padding and treats the class as trivially
    /// destructible.
    struct ColorTarget {
        u8 _0[0x58];                        // 0x000
        agl::driver::NVNtexture_ mTexture;  // 0x058
        u8 _120[0x178 - 0x120];             // 0x120
    };
    KSYS_CHECK_SIZE_NX150(ColorTarget, 0x178);

    agl::UniformBlock mUniformBlock;  // 0x000
    agl::RenderBuffer mRenderBuffer;  // 0x078
    ColorTarget mColor0;              // 0x0e0
    ColorTarget mColor1;              // 0x258
    agl::TextureSampler mSampler0;    // 0x3d0
    agl::TextureSampler mSampler1;    // 0x540

    /// The textures that one analysis pass renders into.
    struct TextureSet {
        Texture mTextures0[4];  // 0x000
        u8 _580[0x70];          // 0x580
        Texture mTextures1[4];  // 0x5f0
        u8 _b70[0x88];          // 0xb70

        ~TextureSet();
    };
    KSYS_CHECK_SIZE_NX150(TextureSet, 0xbf8);

    TextureSet mTextureSet;  // 0x6b0

    sead::Buffer<f32> mBuffer;  // 0x12a8
    u8 _12b8[0x1530 - 0x12b8];  // 0x12b8
};
KSYS_CHECK_SIZE_NX150(DepthAnalyzer::Unit, 0x1530);

}  // namespace ksys::gfx

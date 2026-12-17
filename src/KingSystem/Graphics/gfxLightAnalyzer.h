#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <driver/aglNVNtexture.h>
#include <hostio/seadHostIONode.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglGPUMemAddrBase.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class ShaderProgram;
}

namespace ksys::gfx {

/// Analyzes and renders the scene's ambient/lighting parameters.
class LightAnalyzer : public sead::hostio::Node, public agl::utl::IParameterIO {
public:
    LightAnalyzer();
    ~LightAnalyzer() override;

    /// A single analysis render pass: its GPU buffers, render targets and textures.
    struct Unit {
        agl::UniformBlock mUniformBlock;  // 0x000

        agl::RenderBuffer mRenderBuffer;  // 0x078

        // lib/agl stores the agl::RenderTargetColor's agl::TextureData NVNtexture_ in untyped
        // padding and treats the class as trivially destructible, so the texture is modelled here
        // directly.
        u8 _0e0[0x58];                           // 0x0e0
        agl::driver::NVNtexture_ mColorTexture;  // 0x138
        u8 _200[0x258 - 0x200];                  // 0x200

        agl::TextureSampler mSampler0;  // 0x258
        agl::TextureSampler mSampler1;  // 0x3c8
        agl::TextureSampler mSampler2;  // 0x538

        // Likewise for the agl::TextureData's NVNtexture_ and its image address.
        agl::GPUMemAddrBase mImageAddr;     // 0x6a8
        u8 _6c0[0x700 - 0x6c0];             // 0x6c0
        agl::driver::NVNtexture_ mTexture;  // 0x700
        u8 _7c8[0x7d0 - 0x7c8];             // 0x7c8

        u8 _7d0[0x10];  // 0x7d0
        f32 _7e0;       // 0x7e0
        f32 _7e4;       // 0x7e4
    };
    KSYS_CHECK_SIZE_NX150(Unit, 0x7e8);

private:
    // Bit 1 gates the per-unit analysis pass.
    u32 mFlags = 2;                                // 0x1d8
    u32 _1dc;                                      // 0x1dc
    s32 mNumUnits = 0;                             // 0x1e0
    u8 _1e4[4];                                    // 0x1e4
    Unit* mUnits = nullptr;                        // 0x1e8
    agl::ShaderProgram* mShaderProgram = nullptr;  // 0x1f0

    agl::utl::DebugTexturePage mDebugTexturePage;  // 0x1f8
    u8 mDebugTextureType = 0;                      // 0x438

    agl::utl::ParameterObj mParamObj;  // 0x440
    f32 _470 = 0.8f;                   // 0x470
    f32 _474 = 0.25f;                  // 0x474
    f32 _478 = 3.0f;                   // 0x478

    agl::utl::Parameter<float> mAmbientOffsetCubemap;     // 0x480
    agl::utl::Parameter<float> mAmbientOffsetFar;         // 0x4a0
    agl::utl::Parameter<float> mCharaAmbientGraY;         // 0x4c0
    agl::utl::Parameter<float> mCharaAmbientGraYOffset;   // 0x4e0
    agl::utl::Parameter<float> mFieldAmbientSat;          // 0x500
    agl::utl::Parameter<float> mFieldAmbientSatMin;       // 0x520
    agl::utl::Parameter<float> mCharaAmbientSat;          // 0x540
    agl::utl::Parameter<float> mCharaAmbientSatMin;       // 0x560
    agl::utl::Parameter<float> mEffectAmbientSat;         // 0x580
    agl::utl::Parameter<float> mAmbientOffsetCharaMin;    // 0x5a0
    agl::utl::Parameter<float> mAmbientOffsetCharaMax;    // 0x5c0
    agl::utl::Parameter<float> mAmbientOffsetCharaScale;  // 0x5e0
    agl::utl::Parameter<float> mAmbientOffsetFieldMin;    // 0x600
    agl::utl::Parameter<float> mAmbientOffsetFieldMax;    // 0x620
    agl::utl::Parameter<float> mAmbientOffsetFieldScale;  // 0x640
    agl::utl::Parameter<float> mLightPrepass;             // 0x660
    agl::utl::Parameter<float> mLightPrepassThreshold;    // 0x680
    agl::utl::Parameter<float> mLightPrepassOffset;       // 0x6a0
};
KSYS_CHECK_SIZE_NX150(LightAnalyzer, 0x6c0);

}  // namespace ksys::gfx

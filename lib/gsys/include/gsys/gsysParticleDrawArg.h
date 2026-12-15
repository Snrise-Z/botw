#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"

namespace sead::ptcl {
class PtclSystem;
}

namespace gsys {

class ModelRenderContext;
class ModelSceneContext;
class ParticleCS;

/// The render targets and settings used to draw one particle draw list.
///
/// Only the parts used by the particle manager and ParticleCS are modelled so far; the remaining
/// regions are kept as untyped padding.
class ParticleDrawArg {
public:
    ParticleDrawArg(s32);
    virtual ~ParticleDrawArg();

    /// Binds the particle system's textures and render targets to the draw argument.
    void applySystem(sead::ptcl::PtclSystem* system);

private:
    friend class ParticleCS;
    friend class ModelSceneContext;

    const agl::TextureSampler* mParticleTexture0;  // 0x008
    const agl::TextureSampler* mParticleTexture1;  // 0x010
    const agl::TextureSampler* mParticleTexture2;  // 0x018

    u8 _20[0x564 - 0x20];  // 0x020

    /// The particle groups that are drawn for this argument.
    s32 mParticleGroupList[0x20];  // 0x564
    /// The number of particle groups that are drawn for this argument.
    s32 mParticleGroupCount;  // 0x5e4

    f32 mFogNear;  // 0x5e8
    f32 mFogFar;   // 0x5ec

    u8 _5f0[0x620 - 0x5f0];  // 0x5f0

    u64 mDrawState;          // 0x620
    u32 mDrawFlags;          // 0x628
    u8 _62c[0x638 - 0x62c];  // 0x62c

    agl::TextureSampler mWaterPostSampler;  // 0x638
    agl::RenderTargetColor mWaterColor;     // 0x7a8
    agl::RenderBuffer mWaterBuffer;         // 0x920
    agl::TextureData* mWaterTexture;        // 0x988
    agl::TextureSampler mWaterSampler;      // 0x990

    agl::RenderTargetColor mMetaballColorA;  // 0xb00
    agl::RenderBuffer mMetaballBufferA;      // 0xc78
    agl::TextureData* mMetaballTextureA;     // 0xce0
    agl::TextureSampler mMetaballSamplerA;   // 0xce8

    agl::RenderTargetColor mMetaballColorB;  // 0xe58
    agl::RenderBuffer mMetaballBufferB;      // 0xfd0
    agl::TextureData* mMetaballTextureB;     // 0x1038

    u8 _1040[0x1048 - 0x1040];            // 0x1040
    ModelRenderContext* mRenderContext;   // 0x1048
    u8 _1050[0x1060 - 0x1050];            // 0x1050
    agl::RenderTargetDepth mDepthBuffer;  // 0x1060
    u8 _11d8[0x11e8 - 0x11d8];            // 0x11d8
};
KSYS_CHECK_SIZE_NX150(ParticleDrawArg, 0x11e8);

}  // namespace gsys

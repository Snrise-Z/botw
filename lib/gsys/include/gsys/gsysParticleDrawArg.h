#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"

namespace gsys {

class ModelRenderContext;
class ParticleCS;

/// The render targets and settings used to draw one particle draw list.
///
/// Only the parts used by the particle manager and ParticleCS are modelled so far; the remaining
/// regions are kept as untyped padding.
class ParticleDrawArg {
public:
    ParticleDrawArg(s32);
    ~ParticleDrawArg();

private:
    friend class ParticleCS;

    u8 _00[0x620];  // 0x000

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

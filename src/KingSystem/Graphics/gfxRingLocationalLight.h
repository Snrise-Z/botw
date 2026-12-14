#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A ring-shaped light source placed in the world.
class RingLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(RingLocationalLight, LocationalLight)
public:
    RingLocationalLight();
    ~RingLocationalLight() override;

private:
    u32 mFlags = 0;                   // 0x5c
    agl::UniformBlock mUniformBlock;  // 0x60
    sead::Vector3f mPos;              // 0xd8
    sead::Vector3f mDir;              // 0xe4 (not initialised by the constructor)

    // Parameters supplied by the light rig.
    sead::Color4f mColor;      // 0xf0
    f32 mIntensity;            // 0x100
    f32 mRadius;               // 0x104
    f32 mAlpha;                // 0x108
    f32 mFalloffRadius;        // 0x10c
    f32 mPackedFalloffRadius;  // 0x110
    f32 mEffectiveIntensity;   // 0x114
    f32 mFalloffIntensity;     // 0x118
};
KSYS_CHECK_SIZE_NX150(RingLocationalLight, 0x120);

}  // namespace ksys::gfx

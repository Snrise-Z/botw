#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A spherical light source placed in the world.
class CircleLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(CircleLocationalLight, LocationalLight)
public:
    CircleLocationalLight();
    ~CircleLocationalLight() override;

private:
    u32 mFlags = 0;                   // 0x5c
    agl::UniformBlock mUniformBlock;  // 0x60
    sead::Vector3f mPos;              // 0xd8
    sead::Vector3f mDir;              // 0xe4

    // Parameters supplied by the light rig.
    sead::Color4f mColor;  // 0xf0
    f32 mIntensity;        // 0x100
    f32 mRadius;           // 0x104

    // Derived by the per-frame light calculation and uploaded to the light block.
    f32 mAlpha;                // 0x108
    f32 mFalloffRadius;        // 0x10c
    f32 mPackedFalloffRadius;  // 0x110
    f32 mEffectiveIntensity;   // 0x114
    f32 mFalloffIntensity;     // 0x118
};
KSYS_CHECK_SIZE_NX150(CircleLocationalLight, 0x120);

}  // namespace ksys::gfx

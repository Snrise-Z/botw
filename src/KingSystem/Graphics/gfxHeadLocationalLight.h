#pragma once

#include <cmath>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// The locational light that follows the player's head.
class HeadLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(HeadLocationalLight, LocationalLight)
public:
    HeadLocationalLight();
    ~HeadLocationalLight() override;

private:
    u32 mFlags = 0;                                          // 0x5c
    agl::UniformBlock mUniformBlock;                         // 0x60
    sead::Vector3f mPos = sead::Vector3f(0.0f, 0.0f, 0.0f);  // 0xd8
    sead::Vector3f mDir = sead::Vector3f(1.0f, 0.0f, 0.0f);  // 0xe4

    // Parameters supplied by the light rig.
    sead::Color4f mColor = sead::Color4f(5.0f, 0.0f, 0.0f, 1.0f);  // 0xf0
    f32 mLength = 10.0f;                                           // 0x100
    f32 mIntensity = 1.0f;                                         // 0x104
    f32 mRadius = 0.1f;                                            // 0x108
    f32 mAngle = 0.45f;                                            // 0x10c
    f32 mFalloffRadius = 0.5f;                                     // 0x110
    f32 mPackedFalloffRadius = 1.0f;                               // 0x114

    // Derived by the per-frame light calculation and uploaded to the light block.
    f32 mDepth = 0.0f;               // 0x118
    f32 mAlpha = 0.1f;               // 0x11c
    f32 mRange = 5.0f;               // 0x120
    f32 mPackedRange = 5.0f;         // 0x124
    f32 mScaledIntensity = 1.0f;     // 0x128
    f32 mEffectiveIntensity = 1.0f;  // 0x12c
};
KSYS_CHECK_SIZE_NX150(HeadLocationalLight, 0x130);

}  // namespace ksys::gfx

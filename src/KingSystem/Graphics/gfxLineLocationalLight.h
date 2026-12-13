#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A line light placed in the world.
class LineLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(LineLocationalLight, LocationalLight)
public:
    LineLocationalLight();
    ~LineLocationalLight() override;

private:
    u32 mFlags = 0;                                            // 0x5c
    agl::UniformBlock mUniformBlock;                           // 0x60
    sead::Vector3f mStart = sead::Vector3f(0.0f, 0.0f, 0.0f);  // 0xd8
    sead::Vector3f mEnd = sead::Vector3f(0.0f, 0.0f, 0.0f);    // 0xe4

    // Parameters supplied by the light rig.
    sead::Color4f mColor = sead::Color4f(5.0f, 0.0f, 0.0f, 1.0f);  // 0xf0
    f32 mIntensity = 0.0f;                                         // 0x100
    f32 mRadius = 0.3f;                                            // 0x104

    // Derived by the per-frame light calculation and uploaded to the light block.
    f32 mAlpha = 0.0f;                // 0x108
    f32 mFalloffRadius = 1.0f;        // 0x10c
    f32 mPackedFalloffRadius = 1.0f;  // 0x110
    f32 mEffectiveIntensity = 0.0f;   // 0x114
    f32 mFalloffIntensity = 0.0f;     // 0x118
};
KSYS_CHECK_SIZE_NX150(LineLocationalLight, 0x120);

}  // namespace ksys::gfx

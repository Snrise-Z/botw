#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLightDepthCube;

/// A point light placed in the world.
class PointLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(PointLocationalLight, LocationalLight)
public:
    PointLocationalLight();
    ~PointLocationalLight() override;

private:
    u32 mFlags = 0;                                          // 0x5c
    agl::UniformBlock mUniformBlock;                         // 0x60
    u32 mUboBufferSize = 0;                                  // 0xd8
    u8* mUboBuffer = nullptr;                                // 0xe0
    sead::Vector3f mPos = sead::Vector3f(0.0f, 0.0f, 0.0f);  // 0xe8

    // Parameters supplied by the light rig.
    sead::Color4f mColor = sead::Color4f(5.0f, 0.0f, 0.0f, 1.0f);  // 0xf4
    f32 mIntensity = 0.0f;                                         // 0x104
    f32 mRadius = 0.3f;                                            // 0x108

    // Derived by the per-frame light calculation and uploaded to the light block.
    f32 mAlpha = 0.0f;                // 0x10c
    f32 mFalloffRadius = 1.0f;        // 0x110
    f32 mPackedFalloffRadius = 1.0f;  // 0x114
    f32 mEffectiveIntensity = 0.0f;   // 0x118
    f32 mFalloffIntensity = 0.0f;     // 0x11c

    LocationalLightDepthCube* mDepthCube = nullptr;  // 0x120
    f32 mFade = 0.0f;                                // 0x128
};
KSYS_CHECK_SIZE_NX150(PointLocationalLight, 0x130);

}  // namespace ksys::gfx

#pragma once

#include <cmath>
#include <gfx/seadColor.h>
#include <limits>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// The locational light that marks a dungeon's goal.
class DgnGoalLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(DgnGoalLocationalLight, LocationalLight)
public:
    DgnGoalLocationalLight();
    ~DgnGoalLocationalLight() override;

private:
    static constexpr f32 cNaN = std::numeric_limits<f32>::quiet_NaN();

    u32 mFlags = 0;                                          // 0x5c
    agl::UniformBlock mUniformBlock;                         // 0x60
    sead::Vector3f mPos = sead::Vector3f(0.0f, 0.0f, 0.0f);  // 0xd8
    sead::Vector3f mDir = sead::Vector3f::zero;              // 0xe4

    // Parameters supplied by the light rig.
    sead::Color4f mColor = sead::Color4f(5.0f, 0.0f, 0.0f, 1.0f);  // 0xf0
    f32 mIntensity = 0.0f;                                         // 0x100
    sead::Vector3f mSize = sead::Vector3f(2.0f, 2.0f, 2.0f);       // 0x104

    // Last transform that was pushed to the light block. These are refreshed from the
    // parameters above whenever those change; NaN means that they have not been set yet.
    sead::Vector3f mLastPos = sead::Vector3f(cNaN, cNaN, cNaN);   // 0x110
    sead::Vector3f mLastDir = sead::Vector3f(cNaN, cNaN, cNaN);   // 0x11c
    sead::Vector3f mLastSize = sead::Vector3f(cNaN, cNaN, cNaN);  // 0x128
    // Euler angles derived from mLastDir for the light's rotation matrix.
    sead::Vector3f mRotation = sead::Vector3f(cNaN, cNaN, cNaN);  // 0x134

    // Derived by the per-frame light calculation and uploaded to the light block.
    f32 mRadius = 1.0f;                                         // 0x140
    sead::Vector3f mExtent = sead::Vector3f(4.0f, 4.0f, 4.0f);  // 0x144
    f32 mPower = 0.0f;                                          // 0x150
    f32 mBrightness = 0.0f;                                     // 0x154
    sead::Matrix34f mMatrix;                                    // 0x158
};
KSYS_CHECK_SIZE_NX150(DgnGoalLocationalLight, 0x188);

}  // namespace ksys::gfx

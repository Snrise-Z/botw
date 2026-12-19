#pragma once

#include <container/seadBuffer.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Layout mirror of agl::env::DirectionalLight, whose parameters the agl header keeps private.
struct DirectionalLightFields : public agl::env::EnvObj {
    agl::utl::Parameter<sead::Color4f> mDiffuseColor;   // 0x110
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x138
    agl::utl::Parameter<sead::Color4f> mBacksideColor;  // 0x160
    agl::utl::Parameter<f32> mIntensity;                // 0x188
    agl::utl::Parameter<sead::Vector3f> mDirection;     // 0x1a8
    agl::utl::Parameter<bool> mViewCoordinate;          // 0x1d0
    /// The normalized direction and back side direction of the light, one entry per view.
    sead::Buffer<sead::Vector3f> mViewDirections;      // 0x1f0
    sead::Buffer<sead::Vector3f> mBacksideDirections;  // 0x200
    u8 _210[0x48];                                     // 0x210
};
KSYS_CHECK_SIZE_NX150(DirectionalLightFields, 0x258);

}  // namespace gsys

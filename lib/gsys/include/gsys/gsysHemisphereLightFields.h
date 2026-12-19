#pragma once

#include <container/seadBuffer.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Layout mirror of agl::env::HemisphereLight, whose parameters the agl header keeps private.
struct HemisphereLightFields : public agl::env::EnvObj {
    agl::utl::Parameter<sead::Color4f> mSkyColor;     // 0x110
    agl::utl::Parameter<sead::Color4f> mGroundColor;  // 0x138
    agl::utl::Parameter<f32> mIntensity;              // 0x160
    agl::utl::Parameter<sead::Vector3f> mDirection;   // 0x180
    /// The normalized direction of the light, one entry per view.
    sead::Buffer<sead::Vector3f> mViewDirections;  // 0x1a8
};
KSYS_CHECK_SIZE_NX150(HemisphereLightFields, 0x1b8);

}  // namespace gsys

#pragma once

#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <utility/aglParameter.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Layout mirror of agl::env::AmbientLight, whose parameters the agl header keeps private.
struct AmbientLightFields : public agl::env::EnvObj {
    agl::utl::Parameter<sead::Color4f> mColor;  // 0x110
    agl::utl::Parameter<f32> mIntensity;        // 0x138
};
KSYS_CHECK_SIZE_NX150(AmbientLightFields, 0x158);

}  // namespace gsys

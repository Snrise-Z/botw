#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// A searchlight placed in the world.
class SearchLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(SearchLocationalLight, LocationalLight)
public:
    SearchLocationalLight();
    ~SearchLocationalLight() override;

private:
    u32 mFlags = 0;                   // 0x5c
    agl::UniformBlock mUniformBlock;  // 0x60
    sead::Vector3f mPos;              // 0xd8
    sead::Vector3f mDir;              // 0xe4

    // Parameters supplied by the light rig.
    f32 mAngle;            // 0xf0
    f32 mLength;           // 0xf4
    f32 mIntensity;        // 0xf8
    f32 mFalloffRadius;    // 0xfc
    sead::Color4f mColor;  // 0x100
};
KSYS_CHECK_SIZE_NX150(SearchLocationalLight, 0x110);

}  // namespace ksys::gfx

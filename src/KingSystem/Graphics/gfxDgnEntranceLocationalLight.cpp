#include "KingSystem/Graphics/gfxDgnEntranceLocationalLight.h"

namespace ksys::gfx {

DgnEntranceLocationalLight::DgnEntranceLocationalLight() {
    mStart.x = 0.0f;
    mStart.y = 0.0f;
    mStart.z = 0.0f;
    mEnd.x = 0.0f;
    mEnd.y = 0.0f;
    mEnd.z = 0.0f;
    mColor.r = 5.0f;
    mColor.g = 0.0f;
    mColor.b = 0.0f;
    mColor.a = 1.0f;
    mIntensity = 0.0f;
    mRadius = 0.3f;
    mAlpha = 0.0f;
    mFalloffRadius = 1.0f;
    mPackedFalloffRadius = 1.0f;
    mEffectiveIntensity = 0.0f;
    mFalloffIntensity = 0.0f;
}

DgnEntranceLocationalLight::~DgnEntranceLocationalLight() = default;

}  // namespace ksys::gfx

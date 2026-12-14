#include "KingSystem/Graphics/gfxRingLocationalLight.h"

namespace ksys::gfx {

RingLocationalLight::RingLocationalLight() {
    mPos.x = 0.0f;
    mPos.y = 0.0f;
    mPos.z = 0.0f;
    mColor.r = 5.0f;
    mColor.g = 0.0f;
    mColor.b = 0.0f;
    mColor.a = 1.0f;
    mIntensity = 0.0f;
    mRadius = 1.5f;
    mAlpha = 0.4f;
    mFalloffRadius = 1.0f;
    mPackedFalloffRadius = 1.0f;
    mEffectiveIntensity = 0.0f;
    mFalloffIntensity = 0.0f;
}

RingLocationalLight::~RingLocationalLight() = default;

}  // namespace ksys::gfx

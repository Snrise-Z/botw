#include "KingSystem/Graphics/gfxSearchLocationalLight.h"

namespace ksys::gfx {

SearchLocationalLight::SearchLocationalLight() {
    mPos.x = 0.0f;
    mPos.y = 0.0f;
    mPos.z = 0.0f;
    mDir = -sead::Vector3f::ey;
    mAngle = 0.45f;
    mLength = 10.0f;
    mIntensity = 1.0f;
    mFalloffRadius = 0.5f;
    mColor.r = 5.0f;
    mColor.g = 0.0f;
    mColor.b = 0.0f;
    mColor.a = 1.0f;
}

SearchLocationalLight::~SearchLocationalLight() = default;

}  // namespace ksys::gfx

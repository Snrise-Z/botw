#include "KingSystem/Graphics/gfxDgnEntranceLocationalLight.h"

namespace ksys::gfx {

DgnEntranceLocationalLight::DgnEntranceLocationalLight() {
    mPos.x = 0.0f;
    mPos.y = 0.0f;
    mPos.z = 0.0f;
    _e4 = 0.0f;
    _e8 = 0.0f;
    _ec = 0.0f;
    _f0 = 5.0f;
    _f4 = 0.0f;
    _f8 = 0.0f;
    _fc = 1.0f;
    _100 = 0.0f;
    mRadius = 0.3f;
    mAlpha = 0.0f;
    _10c = 1.0f;
    _110 = 1.0f;
    _114 = 0.0f;
    _118 = 0.0f;
}

DgnEntranceLocationalLight::~DgnEntranceLocationalLight() = default;

}  // namespace ksys::gfx

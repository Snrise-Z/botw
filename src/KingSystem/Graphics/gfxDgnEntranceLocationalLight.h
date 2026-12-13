#pragma once

#include <math/seadVector.h>
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// The light that is emitted by a dungeon entrance.
class DgnEntranceLocationalLight : public LocationalLight {
    SEAD_RTTI_OVERRIDE(DgnEntranceLocationalLight, LocationalLight)
public:
    DgnEntranceLocationalLight();
    ~DgnEntranceLocationalLight() override;

private:
    u32 mState = 0;                   // 0x5c
    agl::UniformBlock mUniformBlock;  // 0x60
    sead::Vector3f mPos;              // 0xd8
    f32 _e4;                          // 0xe4
    f32 _e8;                          // 0xe8
    f32 _ec;                          // 0xec
    f32 _f0;                          // 0xf0
    f32 _f4;                          // 0xf4
    f32 _f8;                          // 0xf8
    f32 _fc;                          // 0xfc
    f32 _100;                         // 0x100
    f32 mRadius;                      // 0x104
    f32 mAlpha;                       // 0x108
    f32 _10c;                         // 0x10c
    f32 _110;                         // 0x110
    f32 _114;                         // 0x114
    f32 _118;                         // 0x118
};
KSYS_CHECK_SIZE_NX150(DgnEntranceLocationalLight, 0x120);

}  // namespace ksys::gfx

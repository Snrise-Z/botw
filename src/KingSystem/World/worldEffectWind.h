#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace phys {
class RigidBody;
}

namespace world {

/// A wind effect region that pushes actors around.
class EffectWind {
public:
    EffectWind();
    virtual ~EffectWind();

private:
    u32 mFlags = 0;                         // 0x08
    u32 _0c;                                // 0x0c
    u64 _10 = 0;                            // 0x10
    phys::RigidBody* mRigidBody = nullptr;  // 0x18
    u8 _20[0x0c];                           // 0x20
    f32 mSpeed = 10.0f;                     // 0x2c
    f32 mRange = 5.0f;                      // 0x30
    u8 _34[4];                              // 0x34
};
KSYS_CHECK_SIZE_NX150(EffectWind, 0x38);

}  // namespace world
}  // namespace ksys

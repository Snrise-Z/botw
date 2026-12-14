#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

// TODO: the real type of this object is not decompiled yet. Only the field used by
// WeaponBase is modelled.
struct WeaponGlobalSub {
    /* 0x00 */ u8 _0[0x290];
    /* 0x290 */ f32 mDropSpinAngle;
};

}  // namespace ksys::act

#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

// TODO: the real type of this global is not decompiled yet. Only the fields
// used by WeaponBase are modelled.
struct WeaponGlobalSub {
    /* 0x00 */ u8 _0[0x290];
    /* 0x290 */ f32 _290;
};

struct WeaponGlobal {
    /* 0x00 */ u8 _0[0x28];
    /* 0x28 */ WeaponGlobalSub* mSub;
};

extern WeaponGlobal* gWeaponGlobal;

}  // namespace ksys::act

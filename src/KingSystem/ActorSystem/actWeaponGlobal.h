#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actWeaponGlobalSub.h"

namespace ksys::act {

// TODO: the real type of this global is not decompiled yet. Only the fields used by
// WeaponBase are modelled.
struct WeaponGlobal {
    /* 0x00 */ u8 _0[0x28];
    /* 0x28 */ WeaponGlobalSub* mSub;
};

extern WeaponGlobal* gWeaponGlobal;

}  // namespace ksys::act

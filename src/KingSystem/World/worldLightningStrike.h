#pragma once

#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::world {

/// The shockwave sets bit 1 for a water hit on its own copy, not on the strike passed to the fire.
struct LightningStrike {
    sead::Vector3f mPosition = sead::Vector3f::zero;
    u8 mFlags = 0;
};
KSYS_CHECK_SIZE_NX150(LightningStrike, 0x10);

}  // namespace ksys::world

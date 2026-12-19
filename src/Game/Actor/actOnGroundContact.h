#pragma once

#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The world position and separating normal of one of an actor's ground contacts.
struct OnGroundContact {
    /* 0x00 */ sead::Vector3f position;
    /* 0x0c */ sead::Vector3f separatingNormal;
};
KSYS_CHECK_SIZE_NX150(OnGroundContact, 0x18);

}  // namespace uking::act

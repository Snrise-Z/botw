#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The world position and separating normal of one of an actor's ground contacts.
struct OnGroundContact {
    /* 0x00 */ sead::Vector3f position;
    /* 0x0c */ sead::Vector3f separatingNormal;
    /* 0x18 */ ksys::act::BaseProcLink link;
    /* 0x28 */ u8 _28[0x30];
};
KSYS_CHECK_SIZE_NX150(OnGroundContact, 0x58);

}  // namespace uking::act

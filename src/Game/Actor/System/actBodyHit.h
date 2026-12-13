#pragma once

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A single body hit recorded by an actor's contact collector.
struct BodyHit {
    /* 0x00 */ u8 _0[0x50];
    /* 0x50 */ ksys::act::BaseProcLink mLink;
    /* 0x60 */ u8 _60[0x50];
};
KSYS_CHECK_SIZE_NX150(BodyHit, 0xb0);

}  // namespace uking::act

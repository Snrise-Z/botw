#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/System/actHitHistory16Entry.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Hit history used by ActorAtk. The entries are owned by the surrounding attack hit list.
struct HitHistory16 {
    /* 0x00 */ u32 mLastActorId = 0xffffffff;
    /* 0x04 */ u32 _4 = 0;
    /* 0x08 */ HitHistory16Entry* mEntries = nullptr;
    /* 0x10 */ u32 mCapacity = 0;
    /* 0x14 */ u32 mHead = 0;
    /* 0x18 */ u32 mCount = 0;
    /* 0x1c */ u32 _1c = 0;
};
KSYS_CHECK_SIZE_NX150(HitHistory16, 0x20);

}  // namespace uking::act

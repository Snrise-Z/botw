#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// One entry of an actor pool: the link to the actor, the time and matrix the actor was placed at
/// and the state of the entry.
class ActorPoolEntry {
public:
    /// 0 while the entry is unused, 1 once it has been placed at a matrix and 2 once its actor is
    /// asleep at that matrix.
    enum class State : u32 {
        Free = 0,
        Placed = 1,
        Sleeping = 2,
    };

    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /* 0x10 */ f32 mRestDistTime;
    /* 0x14 */ sead::Matrix34f mMatrix;
    /* 0x44 */ u32 mState;
};
KSYS_CHECK_SIZE_NX150(ActorPoolEntry, 0x48);

}  // namespace uking::act

#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Per-actor death/disappear state. Actor::getDieInfo() returns the instance embedded in the actor
/// that has one.
struct DieInfo {
    /* 0x0 */ u32 _0;
    /// Set to 1 while the actor's death/disappear sequence is running.
    /* 0x4 */ u32 mState;
};
KSYS_CHECK_SIZE_NX150(DieInfo, 0x8);

}  // namespace ksys::act

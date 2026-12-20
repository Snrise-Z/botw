#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Per-actor death/disappear state. Actor::getDieInfo() returns the instance embedded in the actor
/// that has one.
struct DieInfo {
    /// Set while the actor's death/disappear sequence is being set up.
    /* 0x0 */ bool mIsDeathStarted = false;
    /// Set to 1 while the actor's death/disappear sequence is running.
    /* 0x4 */ u32 mState = 0;
};
KSYS_CHECK_SIZE_NX150(DieInfo, 0x8);

}  // namespace ksys::act

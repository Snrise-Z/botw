#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Timer used by the ForkLodNoCountTimer action: waits for a random frame count while the
/// camera is far enough away, then ends.
class LodNoCountTimer {
public:
    explicit LodNoCountTimer(ksys::act::Actor* actor) : mActor(actor) {}

    // 0x00
    s32 mState = -1;
    // 0x08
    ksys::act::Actor* mActor;
    // 0x10
    f32 mTimer = 0.0f;
    // 0x14: camera distance the actor has to reach before the timer is allowed to run
    f32 mCamDist = -1.0f;
    // 0x18
    s32 mMinWaitFrame = 0;
    // 0x1c
    s32 mMaxWaitFrame = 0;
};
KSYS_CHECK_SIZE_NX150(LodNoCountTimer, 0x20);

/// Advances the given LOD no-count timer and updates its state.
void updateLodNoCountTimer(LodNoCountTimer* timer);

}  // namespace uking::act

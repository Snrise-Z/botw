#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "Game/Actor/actMoveTrigger.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// The move triggers an action applies to the actors it pulls in; the triggers are sent one per
/// frame so that the pulled actors are accelerated gradually.
class MoveTriggerArray {
public:
    /// Sets up an array that holds no triggers yet.
    /// The body (0x710073e688) has not been decompiled yet; only its signature is known.
    MoveTriggerArray();
    /// Deletes the triggers.
    /// The body (0x710073e6ac) has not been decompiled yet; only its signature is known.
    ~MoveTriggerArray();

    /// Allocates @a count triggers for an array owned by @a actor.
    /// @return whether the triggers could be allocated.
    /// The body (0x710073e730) has not been decompiled yet; only its signature is known.
    bool init(sead::Heap* heap, s32 count, ksys::act::Actor* actor);

    // 0x00: the actor that owns the array
    ksys::act::Actor* mActor;
    // 0x08: maximum rate at which the target actor's velocity may change
    f32 mTargetAccRate;
    // 0x0c: maximum speed of the target actor
    f32 mTargetSpeed;
    // 0x10
    f32 mBaseWeight;
    // 0x18: the triggers, in the order they are applied
    sead::Buffer<MoveTrigger*> mTriggers;
    // 0x28: index of the next trigger to apply
    s32 mNextIndex;
};
KSYS_CHECK_SIZE_NX150(MoveTriggerArray, 0x30);

}  // namespace uking::act

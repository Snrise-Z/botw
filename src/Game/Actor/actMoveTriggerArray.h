#pragma once

#include <basis/seadTypes.h>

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
///
/// constructMoveTriggerArray sets the array up and destroyMoveTriggerArray deletes its triggers,
/// so the struct itself only reserves storage for the trigger buffer. Its constructor and
/// destructor just delegate to those functions, so that an action can hold the array as a member
/// and have it set up during member initialisation, as in the original.
class MoveTriggerArray {
public:
    MoveTriggerArray();
    ~MoveTriggerArray();

    // 0x00: the actor that owns the array
    ksys::act::Actor* mActor;
    // 0x08: maximum rate at which the target actor's velocity may change
    f32 mTargetAccRate;
    // 0x0c: maximum speed of the target actor
    f32 mTargetSpeed;
    // 0x10
    f32 mBaseWeight;
    // 0x18: the triggers, in the order they are applied, a sead::Buffer<MoveTrigger*>
    alignas(8) u8 mTriggersStorage[0x10];
    // 0x28: index of the next trigger to apply
    s32 mNextIndex;
};
KSYS_CHECK_SIZE_NX150(MoveTriggerArray, 0x30);

/// Sets @a array up so that it holds no triggers yet.
/// The body (0x710073e688) has not been decompiled yet; only its signature is known.
void constructMoveTriggerArray(MoveTriggerArray* array);

/// Deletes the triggers of @a array.
/// The body (0x710073e6ac) has not been decompiled yet; only its signature is known.
void destroyMoveTriggerArray(MoveTriggerArray* array);

/// Allocates @a count triggers for @a array, owned by @a actor.
/// @return whether the triggers could be allocated.
/// The body (0x710073e730) has not been decompiled yet; only its signature is known.
bool initMoveTriggerArray(MoveTriggerArray* array, sead::Heap* heap, s32 count,
                          ksys::act::Actor* actor);

inline MoveTriggerArray::MoveTriggerArray() {
    constructMoveTriggerArray(this);
}

inline MoveTriggerArray::~MoveTriggerArray() {
    destroyMoveTriggerArray(this);
}

}  // namespace uking::act

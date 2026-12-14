#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Runtime state for the attack bodies that are activated by an animation sequence's hold events.
class ASEvents {
    // 0x00: the actor the events belong to.
    ksys::act::Actor* mActor = nullptr;

public:
    explicit ASEvents(ksys::act::Actor* actor);
    ~ASEvents();

    // 0x08: attack attribute applied to the bodies named by the hold events.
    s32 mAttackAttr = 0;
    // 0x0c
    s32 mFlags = 0x2000;
    // 0x10: attack power applied to the bodies named by the hold events.
    s32 mAttackPower = 0;

private:
    // 0x18: names of the attacked bodies; the storage is inline below.
    sead::SafeString* mNames = nullptr;
    // 0x20
    s32 mNumNames = 2;
    // 0x28
    u64 _28 = 0;
    // 0x30: inline storage for mNames.
    sead::SafeString mNameStorage[2];
};
KSYS_CHECK_SIZE_NX150(ASEvents, 0x50);

/// Activates the attack bodies and sensors named by the hold events.
void updateAtkBodiesFromASHoldEvents(ASEvents* events);

/// Removes the attack bodies created from the hold events from the world.
void removeAtkBodiesFromASEvents(ASEvents* events);

}  // namespace uking::act

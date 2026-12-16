#pragma once

#include <container/seadRingBuffer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Runtime state for the attack bodies that are activated by an animation sequence's hold events.
struct ASEvents {
    explicit ASEvents(ksys::act::Actor* actor);
    ~ASEvents();

    // 0x00: the actor the events belong to.
    ksys::act::Actor* mActor = nullptr;
    // 0x08: attack power applied to the bodies named by the hold events.
    s32 mAttackPower = 0;
    // 0x0c: attack type applied to the bodies named by the hold events.
    s32 mAttackType = 0x2000;
    // 0x10: attack attribute applied to the bodies named by the hold events.
    s32 mAttackAttr = 0;
    // 0x18: names of the attacked bodies; the storage is inline below.
    sead::RingBuffer<sead::SafeString> mNames;
    // 0x30: inline storage for mNames.
    sead::SafeString mNameStorage[2];
};
KSYS_CHECK_SIZE_NX150(ASEvents, 0x50);

/// Activates the attack bodies and sensors named by the hold events.
void updateAtkBodiesFromASHoldEvents(ASEvents* events);

/// Removes the attack bodies created from the hold events from the world.
void removeAtkBodiesFromASEvents(ASEvents* events);

/// Loads the default attack power from the actor's attack impulse and clears the attack
/// attribute.
void initAttack(ASEvents* events);

}  // namespace uking::act

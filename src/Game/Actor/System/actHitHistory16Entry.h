#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A single entry of a hit history: the attack sensor that produced the hit, the ID of the actor it
/// belongs to and a timer that counts the entry back down.
struct HitHistory16Entry {
    /* 0x00 */ ksys::act::PhysicsUserTag* mSensor = nullptr;
    /* 0x08 */ u32 mActorId = 0;
    /* 0x0c */ f32 mTimer = 0;
};
KSYS_CHECK_SIZE_NX150(HitHistory16Entry, 0x10);

}  // namespace uking::act

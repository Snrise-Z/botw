#pragma once

#include <math/seadVector.h>

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// @return whether the actor is currently touching ground.
bool isBgGroundHit(ksys::act::Actor* actor, bool ignore);

/// @return the position of the actor's ground contact with the given index, or nullptr.
sead::Vector3f* getOnGroundContactForActor(ksys::act::Actor* actor, s32 index);

}  // namespace uking::act

namespace ksys::act {

/// Fills @a pos with the actor's world position.
/// This is Actor::x_18, which is still undecompiled and whose header is owned by another task.
bool getActorPosition(Actor* actor, sead::Vector3f* pos);

}  // namespace ksys::act

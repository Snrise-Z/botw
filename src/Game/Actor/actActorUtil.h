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

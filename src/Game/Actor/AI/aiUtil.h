#pragma once

#include <math/seadVectorFwd.h>

namespace ksys::act {
class Actor;
}

namespace uking::ai {

/// Returns whether actor spawning is currently blocked.
bool isActorSpawnBlocked();

/// Makes the actor look at the given world-space position.
void setBoneControlLookAtPos(ksys::act::Actor* actor, const sead::Vector3f& pos);

/// Makes the actor look at the given world-space position, applying the look-at offset.
void setBoneControlLookAtPosWithOffset(ksys::act::Actor* actor, const sead::Vector3f& pos);

/// Stops the actor from looking at a target.
void clearBoneControlLookAt(ksys::act::Actor* actor);

}  // namespace uking::ai

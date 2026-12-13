#include "KingSystem/World/worldActorWorldInfo.h"

#include "KingSystem/Physics/System/physRayCastForRequest.h"

namespace ksys::world {

// NON_MATCHING: clang groups the zero-initialization stores of the adjacent members differently
// than the original (wider stores), so this function is slightly smaller. Every field is
// initialized to the same value.
ActorWorldInfo::ActorWorldInfo() {
    mTemperature.value = 23.0f;
    mTemperature.prev_value = 23.0f;
}

ActorWorldInfo::~ActorWorldInfo() {
    if (mRayCast) {
        mRayCast->release();
        mRayCast = nullptr;
    }
}

}  // namespace ksys::world

#include "Game/Actor/actFootAndSpineRotationRideInfo.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

FootAndSpineRotationRideInfo::~FootAndSpineRotationRideInfo() = default;

void FootAndSpineRotationRideInfo::unbindBoneHandles() {
    FootRotationRideInfo::unbindBoneHandles();
    mOwner->unbindBoneHandle(&mSpineHandle);
}

void FootAndSpineRotationRideInfo::onUnride() {
    FootRotationRideInfo::onUnride();
    mRideState &= ~TurnSpineToTarget;
}

void FootAndSpineRotationRideInfo::stopRotation() {
    FootRotationRideInfo::stopRotation();
    mSpineHandle.getMtx() = sead::Matrix34f::ident;
    mSpineAngle = 0.0f;
    mRideState &= ~SpineRotationActive;
    mOwner->unbindBoneHandle(&mSpineHandle);
}

}  // namespace uking::act

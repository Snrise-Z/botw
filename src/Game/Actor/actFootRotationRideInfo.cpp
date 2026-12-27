#include "Game/Actor/actFootRotationRideInfo.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

FootRotationRideInfo::~FootRotationRideInfo() = default;

inline void FootRotationRideInfo::RotationHandle::unbind() {
    if (mBoneHandle.isBound())
        mOwner->unbindBoneHandle(&mBoneHandle);
}

void FootRotationRideInfo::unbindBoneHandles() {
    if (mFootRotationEnabled) {
        for (auto& foot : mRotationHandles)
            foot.unbind();
    }
}

void FootRotationRideInfo::onUnride() {
    if (mFootRotationEnabled) {
        for (auto& foot : mRotationHandles)
            foot.mState = RotationHandle::State::Returning;
    }
}

void FootRotationRideInfo::stopRotation() {
    if (mFootRotationEnabled) {
        for (auto& foot : mRotationHandles) {
            foot.mCurrentAngle = 0.0f;
            foot.unbind();
        }
    }
}

}  // namespace uking::act

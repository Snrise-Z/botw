#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"

namespace uking::action {

// NON_MATCHING: codegen only. The original merges the zero-initialisation of the target actor
// state arrays into a single memset that also covers the raw storage of the actor links before
// constructing them; this build zeroes each array with plain stores. The initialised values are
// identical.
CameraEventPolarCoordPlayer::CameraEventPolarCoordPlayer(const InitArg& arg)
    : CameraEventPolarCoord(arg) {
    for (auto& mtx : mActorMtx)
        mtx.makeZero();
}

void CameraEventPolarCoordPlayer::initParams() {
    for (s32 i = 0; i < 3; ++i) {
        const s32 idx = getTargetActorIdx(i);
        mTargetActorIdx[i] = static_cast<u32>(idx + 1) < 5 ? idx : -1;
    }

    for (s32 i = 0; i < 3; ++i) {
        const bool valid = mTargetActorIdx[i] != -1;
        mTargetActorLinkState[i] = valid;
        mTargetActorValid[i] = valid;
        mTargetActorLinks[i].reset();
    }
}

}  // namespace uking::action

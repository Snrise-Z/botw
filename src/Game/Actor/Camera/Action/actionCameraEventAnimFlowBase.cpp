#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowBase.h"

#include "KingSystem/System/Timer.h"

namespace uking::action {

// NON_MATCHING: check-fn reports a wrong function call because CameraEventAnimBase's constructor
// has no mangled name in uking_functions.csv yet, so the callee cannot be resolved by name. The
// emitted instruction calls the very same constructor; there is no other difference.
CameraEventAnimFlowBase::CameraEventAnimFlowBase(const InitArg& arg) : CameraEventAnimBase(arg) {}

void CameraEventAnimFlowBase::resetElapsedTime() {
    mElapsedTime = 0.0f;
}

void CameraEventAnimFlowBase::updateElapsedTime() {
    ksys::Timer::update(&mElapsedTime, 1.0f);
}

f32 CameraEventAnimFlowBase::getElapsedTime() const {
    return mElapsedTime;
}

}  // namespace uking::action

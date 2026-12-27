#include "Game/Actor/Camera/Action/actionCameraEventTurn.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

CameraEventTurn::CameraEventTurn(const InitArg& arg) : CameraEvent(arg) {}

CameraEventTurn::~CameraEventTurn() = default;

void CameraEventTurn::enterEventImpl_() {
    const u32 mode = u32(*mReviseModeRunning_d);
    mElapsed = 0.0f;
    mReviseMode = mode < 3 ? u8(mode) : 1;
    act::initSineEaseTimer(&mTimer, *mCount_d, 0.0f);
    if (auto* camera = act::getCamera(this))
        mInitialState = camera->getControlBlock().getState();
}

// NON_MATCHING: the redundant null test on the second lookup is absent here. Target components
// and the starting angles stay in float registers, and the revision tests are ordered differently.
void CameraEventTurn::calcEventImpl_() {
    auto* camera = act::getCamera(this);
    if (!camera)
        return;

    sead::Vector3f polar;
    act::initPolarCoordFromVector(&polar, mInitialState.mAt - mInitialState.mPos);
    act::updateSineEaseTimer(&mTimer);
    f32 rate = 1.0f;
    if (mElapsed < *mCount_d) {
        ksys::Timer::update(&mElapsed, 1.0f);
        rate = *mCushion_d + (1.0f - *mCushion_d) * mTimer.mValue;
    }

    // Both lookups follow the same action-to-actor link and check the same camera type.
    // The polar calculation and timer updates above cannot change that binding.
    const auto& reference = act::getCameraActor(this)->getControlBlock().getState();
    sead::Vector3f target(*mPosX_d, *mPosY_d, *mPosZ_d);
    if (reference.mPos == target)
        target += reference.mAt - reference.mPos;

    auto& state = camera->getControlBlock().getState();
    sead::Vector3f goal;
    act::initPolarCoordFromVector(&goal, target - state.mPos);
    auto turn = [rate](f32 from, f32 to) {
        const f32 delta = act::normalizeAngleDeg(to - from);
        return act::normalizeAngleDeg(act::normalizeAngleDeg(rate * delta) + from);
    };
    polar.y = turn(polar.y, goal.y);
    polar.z = turn(polar.z, goal.z);
    state.mAt = state.mPos + act::calcVectorFromPolarCoord(polar);
    if (*mCount_d <= mElapsed)
        setFinished();

    auto& flags = camera->getSnapshotState().mFlags;
    flags = 0;
    if (mReviseMode == 2)
        flags = 1;
    else if (mReviseMode == 0)
        flags = 2;
}

void CameraEventTurn::loadEventParamsImpl_() {
    getDynamicParam_2(&mReviseModeRunning_d, "ReviseModeRunning");
    getDynamicParam_2(&mPosX_d, "PosX");
    getDynamicParam_2(&mPosY_d, "PosY");
    getDynamicParam_2(&mPosZ_d, "PosZ");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mCushion_d, "Cushion");
}

}  // namespace uking::action

#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayerRel.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraEventPolarCoordPlayerRel::CameraEventPolarCoordPlayerRel(const InitArg& arg)
    : CameraEventPolarCoordPlayer(arg) {}

// NON_MATCHING: codegen only. The secondary (CameraAccessor) destructor the compiler emits for
// this class keeps the address of the last linked actor in a callee-saved register, whereas the
// original recomputes it right before use; the destruction order and vtable updates are the same.
CameraEventPolarCoordPlayerRel::~CameraEventPolarCoordPlayerRel() = default;

void CameraEventPolarCoordPlayerRel::loadEventParamsImpl_() {
    getDynamicParam_2(&mOtherActor_d, "OtherActor");
    getDynamicParam_2(&mAtCalcMode_d, "AtCalcMode");
    getDynamicParam_2(&mFovyCalcMode_d, "FovyCalcMode");
    getDynamicParam_2(&mReviseMode_d, "ReviseMode");
    getDynamicParam_2(&mActorIgnoringCollision_d, "ActorIgnoringCollision");
    getDynamicParam_2(&mLatOffset_d, "LatOffset");
    getDynamicParam_2(&mLngOffset_d, "LngOffset");
    getDynamicParam_2(&mRadiusOffset_d, "RadiusOffset");
    getDynamicParam_2(&mFovyParam_d, "FovyParam");
    getDynamicParam_2(&mTime_d, "Time");
    getDynamicParam_2(&mReverseOrder_d, "ReverseOrder");
    getDynamicParam(&mActorNameForOtherActor_d, "ActorNameForOtherActor");
    getDynamicParam(&mUniqueNameForOtherActor_d, "UniqueNameForOtherActor");
    getDynamicParam_2(&mAtParam_d, "AtParam");
}

void CameraEventPolarCoordPlayerRel::initParams() {
    const u32 other_actor = *mOtherActor_d;
    mOtherActorIdx = other_actor != 1 ? (other_actor < 4 ? static_cast<s32>(other_actor) : -1) : -1;

    const u32 at_calc_mode = *mAtCalcMode_d;
    mAtCalcMode = at_calc_mode < 3 ? static_cast<s32>(at_calc_mode) : 3;

    mFovyCalcMode = *mFovyCalcMode_d != 0;

    const u32 revise_mode = *mReviseMode_d;
    mReviseMode = revise_mode < 3 ? static_cast<s32>(revise_mode) : 1;

    if (mOtherActorIdx == 3) {
        const s32 idx = *mReverseOrder_d ? 0 : 1;
        mActorNames[idx] = mActorNameForOtherActor_d;
        mUniqueNames[idx] = mUniqueNameForOtherActor_d;

        if (mAtCalcMode == 1) {
            mActorNames[2] = mActorNameForOtherActor_d;
            mUniqueNames[2] = mUniqueNameForOtherActor_d;
        }
    }

    uking::act::initSineEaseTimer(&mEaseTimer, *mTime_d, 0.0f);
    CameraEventPolarCoordPlayer::initParams();
}

void CameraEventPolarCoordPlayerRel::updateTargetActors() {
    uking::act::updateSineEaseTimer(&mEaseTimer);
    CameraEventPolarCoordPlayer::updateTargetActors();
}

// NON_MATCHING: codegen only. The original keeps the camera flag offset in the first scratch
// register and the loaded flag byte in the second, while this build evaluates the bit mask first
// and materialises the offset afterwards; the camera flag update itself is identical.
void CameraEventPolarCoordPlayerRel::applyReviseModeMaybe() {
    auto* camera = uking::act::getCamera(this);
    if (!camera)
        return;

    if (mReviseMode == 2)
        camera->getSnapshotState().mFlags |= 1;
    else if (mReviseMode == 0)
        camera->getSnapshotState().mFlags |= 2;
}

f32 CameraEventPolarCoordPlayerRel::getLatitude() {
    return uking::act::clampLatitudeDeg(*mLatOffset_d);
}

f32 CameraEventPolarCoordPlayerRel::getLongitude() {
    // calcActorDir overwrites dir with the direction between the two target actors.
    sead::Vector3f dir;
    dir.x = 0.0f;
    dir.y = uking::act::normalizeAngleDeg(0.0f);
    dir.z = uking::act::normalizeAngleDeg(0.0f);
    calcActorDir(&dir);
    return uking::act::normalizeAngleDeg(*mLngOffset_d + dir.z);
}

f32 CameraEventPolarCoordPlayerRel::getRadius() {
    return uking::act::clampMinDistanceMaybe(*mRadiusOffset_d);
}

f32 CameraEventPolarCoordPlayerRel::getFovy() {
    f32 fovy = sead::Mathf::deg2rad(*mFovyParam_d);
    if (mFovyCalcMode == 0) {
        if (auto* camera = uking::act::getCameraActor(this))
            fovy += camera->getControlBlock().getState().mFovy;
    }
    return uking::act::clampFovyRad(fovy);
}

void CameraEventPolarCoordPlayerRel::getAtPos(sead::Vector3f* out) {
    if (mAtCalcMode == 0) {
        *out = *mAtParam_d;
        out->mul(mActorMtx[*mReverseOrder_d]);
    } else if (mAtCalcMode == 1) {
        *out = *mAtParam_d;
        out->mul(mActorMtx[!*mReverseOrder_d]);
    } else if (mAtCalcMode == 2) {
        auto* camera = uking::act::getCameraActor(this);
        if (camera) {
            *out = camera->getControlBlock().getState().mAt;
            out->add(*mAtParam_d);
        }
    } else {
        *out = *mAtParam_d;
    }
}

void CameraEventPolarCoordPlayerRel::getFirstActorPos(sead::Vector3f* out) {
    out->x = mActorMtx[0].m[0][3];
    out->y = mActorMtx[0].m[1][3];
    out->z = mActorMtx[0].m[2][3];
}

void CameraEventPolarCoordPlayerRel::getSecondActorPos(sead::Vector3f* out) {
    out->x = mActorMtx[1].m[0][3];
    out->y = mActorMtx[1].m[1][3];
    out->z = mActorMtx[1].m[2][3];
}

bool CameraEventPolarCoordPlayerRel::isInstant() {
    return *mTime_d <= 0.0f;
}

f32 CameraEventPolarCoordPlayerRel::getRemainingRate() {
    return 1.0f - mEaseTimer.mValue;
}

// NON_MATCHING: codegen only. The original lays the `index == 0` result blocks out the other way
// round, so it branches out to the `return 1` case instead of falling through to it; the
// comparisons, results and instruction selection are otherwise identical.
s32 CameraEventPolarCoordPlayerRel::getTargetActorIdx(s32 index) {
    if (index == 0) {
        if (!*mReverseOrder_d)
            return 1;
        return mOtherActorIdx;
    } else if (index == 1) {
        if (mAtCalcMode == 0)
            return 1;
        if (mAtCalcMode == 1)
            return mOtherActorIdx;
        return -1;
    } else if (index == 2) {
        if (*mReverseOrder_d == 1)
            return 1;
        return mOtherActorIdx;
    }

    return -1;
}

s32 CameraEventPolarCoordPlayerRel::getIgnoreCollisionActorIdx() {
    if (*mActorIgnoringCollision_d)
        return -1;
    return !*mReverseOrder_d;
}

bool CameraEventPolarCoordPlayerRel::isRefreshCachedActorMtx() {
    return false;
}

}  // namespace uking::action

#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraEventPolarCoord::CameraEventPolarCoord(const InitArg& arg)
    : CameraEvent(arg), mTargetAt(sead::Vector3f::zero), mAtOffset(sead::Vector3f::zero),
      mTargetLatitude(act::normalizeAngleDeg(0.0f)), mLatitudeOffset(act::normalizeAngleDeg(0.0f)),
      mTargetLongitude(act::normalizeAngleDeg(0.0f)),
      mLongitudeOffset(act::normalizeAngleDeg(0.0f)) {}

void CameraEventPolarCoord::enterEventImpl_() {
    initParams();
    mTargetWaitFrames = 0;
    mStarted = false;
    mInterpolating = true;
}

void CameraEventPolarCoord::initParams() {}

bool CameraEventPolarCoord::canStart() {
    return true;
}

void CameraEventPolarCoord::updateTargetActors() {}

void CameraEventPolarCoord::applyReviseModeMaybe() {}

f32 CameraEventPolarCoord::getLatitude() {
    return 0.0f;
}

f32 CameraEventPolarCoord::getLongitude() {
    return 0.0f;
}

f32 CameraEventPolarCoord::getRadius() {
    return 10.0f;
}

f32 CameraEventPolarCoord::getFovy() {
    return sead::Mathf::piHalf();
}

void CameraEventPolarCoord::getAtPos(sead::Vector3f*) {}

void CameraEventPolarCoord::calcActorDir(sead::Vector3f*) {}

bool CameraEventPolarCoord::isInstant() {
    return false;
}

f32 CameraEventPolarCoord::getRemainingRate() {
    return 1.0f;
}

ksys::act::BaseProcLink* CameraEventPolarCoord::getIgnoreCollisionActorLink() {
    return &ai::sEmptyTargetLink;
}

}  // namespace uking::action

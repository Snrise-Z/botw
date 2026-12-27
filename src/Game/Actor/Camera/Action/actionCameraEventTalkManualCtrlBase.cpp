#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlBase.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraEventTalkManualCtrlBase::CameraEventTalkManualCtrlBase(const InitArg& arg)
    : CameraEvent(arg), mTargetPos(sead::Vector3f::zero), mLatitude(act::normalizeAngleDeg(0.0f)),
      mLatitudeOffset(act::normalizeAngleDeg(0.0f)), mLongitude(act::normalizeAngleDeg(0.0f)),
      mLongitudeOffset(act::normalizeAngleDeg(0.0f)), mTargetAt(sead::Vector3f::zero),
      mAtOffset(sead::Vector3f::zero) {}

CameraEventTalkManualCtrlBase::~CameraEventTalkManualCtrlBase() = default;

void CameraEventTalkManualCtrlBase::enterEventImpl_() {
    mTargetLink.reset();
    mPendingFlags |= 1;
    mInterpolationFlags = 0;
    mElapsed = 0.0f;
    act::getCamera(this);
}

void CameraEventTalkManualCtrlBase::loadEventParamsImpl_() {
    getDynamicParam(&mHeightOffset_d, "HeightOffset");
}

bool CameraEventTalkManualCtrlBase::isTalkCamera() const {
    return true;
}

s32 CameraEventTalkManualCtrlBase::getSoundListenerMode() const {
    return 0;
}

void CameraEventTalkManualCtrlBase::calcCurrentLat(f32* out) {
    *out = act::normalizeAngleDeg(0.0f);
    if (auto* camera = act::getCameraActor(this)) {
        const auto& state = camera->getControlBlock().getState();
        sead::Vector3f polar;
        act::initPolarCoordFromVector(&polar, state.mPos - state.mAt);
        *out = polar.y;
    }
    *out = act::normalizeAngleDeg(sead::Mathf::clamp(*out, mLatMin, mLatMax));
}

void CameraEventTalkManualCtrlBase::calcCurrentLng(f32* out) {
    *out = act::normalizeAngleDeg(0.0f);
    if (auto* camera = act::getCameraActor(this)) {
        const auto& state = camera->getControlBlock().getState();
        sead::Vector3f polar;
        act::initPolarCoordFromVector(&polar, state.mPos - state.mAt);
        *out = polar.z;
    }
}

void CameraEventTalkManualCtrlBase::onParamsUpdated() {}

bool CameraEventTalkManualCtrlBase::shouldFinish() const {
    return true;
}

f32 CameraEventTalkManualCtrlBase::getLatMin() const {
    return -50.0f;
}

f32 CameraEventTalkManualCtrlBase::getLatMax() const {
    return 50.0f;
}

f32 CameraEventTalkManualCtrlBase::getLatStickScale() const {
    return 1.0f;
}

f32 CameraEventTalkManualCtrlBase::getLngStickScale() const {
    return 1.0f;
}

f32 CameraEventTalkManualCtrlBase::getDistanceMin() const {
    return 1.0f;
}

f32 CameraEventTalkManualCtrlBase::getDistanceMax() const {
    return 10.0f;
}

f32 CameraEventTalkManualCtrlBase::getRadiusNear() const {
    return 8.0f;
}

f32 CameraEventTalkManualCtrlBase::getRadiusFar() const {
    return 20.0f;
}

f32 CameraEventTalkManualCtrlBase::getFovyNear() const {
    return 0.87f;
}

f32 CameraEventTalkManualCtrlBase::getFovyFar() const {
    return 0.88f;
}

f32 CameraEventTalkManualCtrlBase::getCount() const {
    return -1.0f;
}

f32 CameraEventTalkManualCtrlBase::getConnect() const {
    return 1.0f;
}

bool CameraEventTalkManualCtrlBase::isNoConnect() const {
    return false;
}

}  // namespace uking::action

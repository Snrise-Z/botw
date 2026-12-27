#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlRet.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraEventTalkManualCtrlRet::CameraEventTalkManualCtrlRet(const InitArg& arg)
    : CameraEventTalkManualCtrlBase(arg) {}

void CameraEventTalkManualCtrlRet::loadEventParamsImpl_() {
    CameraEventTalkManualCtrlBase::loadEventParamsImpl_();
    getStaticParam(&mSavePoint_s, "SavePoint");
    getStaticParam(&mLatMin_s, "LatMin");
    getStaticParam(&mLatMax_s, "LatMax");
    getStaticParam(&mLatStickScale_s, "LatStickScale");
    getStaticParam(&mLngStickScale_s, "LngStickScale");
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mDistanceMax_s, "DistanceMax");
    getStaticParam(&mRadiusNear_s, "RadiusNear");
    getStaticParam(&mRadiusFar_s, "RadiusFar");
    getStaticParam(&mFovyNear_s, "FovyNear");
    getStaticParam(&mFovyFar_s, "FovyFar");
    getStaticParam(&mConnect_s, "Connect");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mReturn_d, "Return");
    getDynamicParam_2(&mNoConnect_d, "NoConnect");
}

void CameraEventTalkManualCtrlRet::onParamsUpdated() {
    mSavePoint = *mSavePoint_s;
    if (!act::isValidCameraSavePointIdxMaybe(mSavePoint))
        mSavePoint = 0;
}

// NON_MATCHING: the saved latitude is copied directly through a float register instead of
// passing through an integer temporary before the clamp.
void CameraEventTalkManualCtrlRet::calcCurrentLat(f32* out) {
    *out = act::normalizeAngleDeg(0.0f);
    if (*mReturn_d) {
        if (auto* camera = act::getCameraActor(this)) {
            act::CameraState saved;
            if (act::getCameraSnapshotStateMaybe(&camera->getSnapshotState(), &saved)) {
                sead::Vector3f polar;
                act::initPolarCoordFromVector(&polar, saved.mPos - saved.mAt);
                *out = polar.y;
                *out = act::normalizeAngleDeg(sead::Mathf::clamp(*out, mLatMin, mLatMax));
                return;
            }
        }
    }
    CameraEventTalkManualCtrlBase::calcCurrentLat(out);
}

void CameraEventTalkManualCtrlRet::calcCurrentLng(f32* out) {
    *out = act::normalizeAngleDeg(0.0f);
    if (*mReturn_d) {
        if (auto* camera = act::getCameraActor(this)) {
            act::CameraState saved;
            if (act::getCameraSnapshotStateMaybe(&camera->getSnapshotState(), &saved)) {
                sead::Vector3f polar;
                act::initPolarCoordFromVector(&polar, saved.mPos - saved.mAt);
                *out = polar.z;
                return;
            }
        }
    }
    CameraEventTalkManualCtrlBase::calcCurrentLng(out);
}

bool CameraEventTalkManualCtrlRet::shouldFinish() const {
    return getCount() < mElapsed;
}

f32 CameraEventTalkManualCtrlRet::getLatMin() const {
    return *mLatMin_s;
}

f32 CameraEventTalkManualCtrlRet::getLatMax() const {
    return *mLatMax_s;
}

f32 CameraEventTalkManualCtrlRet::getLatStickScale() const {
    return *mLatStickScale_s;
}

f32 CameraEventTalkManualCtrlRet::getLngStickScale() const {
    return *mLngStickScale_s;
}

f32 CameraEventTalkManualCtrlRet::getDistanceMin() const {
    return *mDistanceMin_s;
}

f32 CameraEventTalkManualCtrlRet::getDistanceMax() const {
    return *mDistanceMax_s;
}

f32 CameraEventTalkManualCtrlRet::getRadiusNear() const {
    return *mRadiusNear_s;
}

f32 CameraEventTalkManualCtrlRet::getRadiusFar() const {
    return *mRadiusFar_s;
}

f32 CameraEventTalkManualCtrlRet::getFovyNear() const {
    return *mFovyNear_s;
}

f32 CameraEventTalkManualCtrlRet::getFovyFar() const {
    return *mFovyFar_s;
}

f32 CameraEventTalkManualCtrlRet::getCount() const {
    return *mCount_d;
}

f32 CameraEventTalkManualCtrlRet::getConnect() const {
    return *mConnect_s;
}

bool CameraEventTalkManualCtrlRet::isNoConnect() const {
    return *mNoConnect_d;
}

}  // namespace uking::action

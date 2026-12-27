#include "Game/Actor/Camera/Action/actionCameraAbyss.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraAbyss::CameraAbyss(const InitArg& arg) : CameraAction(arg) {}

// NON_MATCHING: the near-plane height and the matrix Z translation are loaded in the opposite
// order and kept in different float registers until the final addition.
void CameraAbyss::enterImpl_(ksys::act::ai::InlineParamPack*) {
    mRadiusMin = act::clampMinDistanceMaybe(*mRadiusMin_s);
    mFovy = act::clampFovyRad(*mFovy_s);
    auto* camera = act::getCamera(this);
    if (!camera)
        return;

    const auto& control = camera->getControlBlock();
    const auto& state = control.getState();
    sead::Vector3f center = sead::Vector3f::zero;
    state.calcNearPlaneCenter(&center);
    sead::Vector3f polar;
    act::initPolarCoordFromVector(&polar, state.mPos - state.mAt);

    const auto& mtx = control.getCurrentMtx();
    const sead::Vector3f origin(mtx.m[0][3], center.y, mtx.m[2][3]);
    auto horizontal = polar;
    const f32 radius = act::calcCosDeg(horizontal.y) * horizontal.x;
    horizontal.x = radius < mRadiusMin ? mRadiusMin : radius;
    horizontal.y = act::normalizeAngleDeg(0.0f);
    mNearPlaneTarget = origin + act::calcVectorFromPolarCoord(horizontal);
    mHorizontalRadius = horizontal.x;
    setFinished();
}

void CameraAbyss::loadParamsImpl_() {
    getStaticParam(&mRadiusMin_s, "RadiusMin");
    getStaticParam(&mFovy_s, "Fovy");
}

}  // namespace uking::action

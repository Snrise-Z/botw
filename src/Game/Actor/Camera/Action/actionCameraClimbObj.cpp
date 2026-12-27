#include "Game/Actor/Camera/Action/actionCameraClimbObj.h"

#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraClimbObj::CameraClimbObj(const InitArg& arg)
    : CameraAction(arg), mLatitude(act::normalizeAngleDeg(0.0f)),
      mLatitudeOffset(act::normalizeAngleDeg(0.0f)), mLongitude(act::normalizeAngleDeg(0.0f)),
      mLongitudeOffset(act::normalizeAngleDeg(0.0f)),
      mTargetLongitude(act::normalizeAngleDeg(0.0f)) {}

CameraClimbObj::~CameraClimbObj() = default;

bool CameraClimbObj::initImpl_(sead::Heap*) {
    return true;
}

void CameraClimbObj::loadParamsImpl_() {
    getStaticParam(&mLat_s, "Lat");
    getStaticParam(&mLatMin_s, "LatMin");
    getStaticParam(&mLatMax_s, "LatMax");
    getStaticParam(&mLatStickScale_s, "LatStickScale");
    getStaticParam(&mLngStickScale_s, "LngStickScale");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mFovy_s, "Fovy");
}

}  // namespace uking::action

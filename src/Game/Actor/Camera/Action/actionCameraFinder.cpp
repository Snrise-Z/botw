#include "Game/Actor/Camera/Action/actionCameraFinder.h"

namespace uking::action {

CameraFinder::CameraFinder(const InitArg& arg) : CameraAction(arg) {}

CameraFinder::~CameraFinder() = default;

void CameraFinder::loadParamsImpl_() {
    getStaticParam(&mLatMin_s, "latMin");
    getStaticParam(&mLatMax_s, "latMax");
    getStaticParam(&mLatOffset_s, "LatOffset");
    getStaticParam(&mRadius_s, "radius");
    getStaticParam(&mOffsetY_s, "offsetY");
    getStaticParam(&mOffsetZ_s, "offsetZ");
    getStaticParam(&mAtCus_s, "atCus");
    getStaticParam(&mFovyMin_s, "fovyMin");
    getStaticParam(&mFovyMax_s, "fovyMax");
    getStaticParam(&mFovyCus_s, "fovyCus");
    getStaticParam(&mGyroScaleWithFovyMin_s, "GyroScaleWithFovyMin");
    getStaticParam(&mGyroScaleWithFovyMax_s, "GyroScaleWithFovyMax");
}

}  // namespace uking::action

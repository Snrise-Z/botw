#include "Game/Actor/Camera/Action/actionCameraWaterfallClimb.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraWaterfallClimb::CameraWaterfallClimb(const InitArg& arg)
    : CameraAction(arg), mLongitude(act::normalizeAngleDeg(0.0f)),
      mLongitudeOffset(act::normalizeAngleDeg(0.0f)) {}

CameraWaterfallClimb::~CameraWaterfallClimb() = default;

void CameraWaterfallClimb::updateClampedParamsAndHeightLimits() {
    mLat = act::clampLatitudeDeg(*mLat_s);
    if (mLat <= 0.0f)
        mLat = 0.1f;
    mLng = sead::Mathf::clampMin(*mLng_s, 0.0f);
    if (mLng >= 90.0f)
        mLng = 89.9f;
    mRadius = *mRadius_s <= 0.0f ? 0.01f : *mRadius_s;
    mHeightAllowance = *mHeightAllowance_s <= 0.0f ? 0.01f : *mHeightAllowance_s;
    mFovy = act::clampFovyRad(*mFovy_s);

    mTargetHorizontalRadius = sead::Mathf::tan(sead::Mathf::deg2rad(mLng)) * mRadius;
    mTargetHeight = sead::Mathf::tan(sead::Mathf::deg2rad(mLat)) * mTargetHorizontalRadius;

    // Manual control uses the original allowance, even if the automatic one was clamped.
    mManualHeightMin =
        sead::Mathf::min(*mManualHeightMin_s, -sead::Mathf::abs(*mHeightAllowance_s));
    mManualHeightMax = sead::Mathf::max3(*mManualHeightMax_s, mTargetHeight,
                                         sead::Mathf::abs(*mHeightAllowance_s));
}

void CameraWaterfallClimb::loadParamsImpl_() {
    getStaticParam(&mLat_s, "Lat");
    getStaticParam(&mLng_s, "Lng");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mHeightAllowance_s, "HeightAllowance");
    getStaticParam(&mManualHeightMin_s, "ManualHeightMin");
    getStaticParam(&mManualHeightMax_s, "ManualHeightMax");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mFovy_s, "Fovy");
}

}  // namespace uking::action

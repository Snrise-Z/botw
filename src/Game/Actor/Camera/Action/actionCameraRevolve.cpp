#include "Game/Actor/Camera/Action/actionCameraRevolve.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::action {

CameraRevolve::CameraRevolve(const InitArg& arg) : CameraAction(arg) {}

void CameraRevolve::enterImpl_(ksys::act::ai::InlineParamPack*) {
    auto* player = act::getPlayerActorFromInfo();
    if (!player)
        return;
    const auto front = player->getMtx().getBase(2);
    f32 behind = 180.0f;
    if (front.x != 0.0f || front.z != 0.0f)
        behind += sead::Mathf::rad2deg(sead::Mathf::atan2(front.x, front.z));

    auto* camera = act::getCamera(this);
    if (!camera)
        return;
    const auto& state = camera->getControlBlock().getState();
    sead::Vector3f polar;
    act::initPolarCoordFromVector(&polar, state.mPos - state.mAt);
    mTargetLongitude = act::normalizeAngleDeg(behind + *mLngTarget_s);
    mLongitudeOffset = act::normalizeAngleDeg(*mIsKeepLng_s ? 0.0f : polar.z - mTargetLongitude);
    mLongitudeCushion = *mLngCus_s;
    mStartRate = 0.0f;
    mStartPhase = -sead::Mathf::pi() * 0.5f;
    mStartPhaseStep = sead::Mathf::deg2rad(*mStartCus_s * 180.0f);
    mRadius = sead::Mathf::clamp2(*mRadiusMin_s, (state.mAt - state.mPos).length(), *mRadiusMax_s);

    if (!act::isPlayerInHorseRideState() &&
        player->mEquipmentTypeName == player->getEquipmentTypeName(1))
        mAtHorizontalCushion = *mAtHCusSword_s;
    else
        mAtHorizontalCushion = *mAtHCus_s;
}

void CameraRevolve::loadParamsImpl_() {
    getStaticParam(&mLatTarget_s, "latTarget");
    getStaticParam(&mLatCus_s, "latCus");
    getStaticParam(&mIsKeepLat_s, "isKeepLat");
    getStaticParam(&mLngTarget_s, "lngTarget");
    getStaticParam(&mLngCus_s, "lngCus");
    getStaticParam(&mIsKeepLng_s, "isKeepLng");
    getStaticParam(&mRadiusMin_s, "radiusMin");
    getStaticParam(&mRadiusMax_s, "radiusMax");
    getStaticParam(&mRadiusCus_s, "radiusCus");
    getStaticParam(&mSideOffset_s, "sideOffset");
    getStaticParam(&mSideOffsetCus_s, "sideOffsetCus");
    getStaticParam(&mWorldBaseOffset_s, "worldBaseOffset");
    getStaticParam(&mPlayerBaseOffset_s, "playerBaseOffset");
    getStaticParam(&mAtHCus_s, "atHCus");
    getStaticParam(&mAtHCusSword_s, "atHCusSword");
    getStaticParam(&mAtVCus_s, "atVCus");
    getStaticParam(&mFovy_s, "fovy");
    getStaticParam(&mFovyCus_s, "fovyCus");
    getStaticParam(&mStartCus_s, "startCus");
}

}  // namespace uking::action

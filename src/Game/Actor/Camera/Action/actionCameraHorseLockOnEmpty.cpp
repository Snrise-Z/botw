#include "Game/Actor/Camera/Action/actionCameraHorseLockOnEmpty.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::action {

namespace {

bool angleGreater(f32 a, f32 b) {
    return act::normalizeAngleDeg(a) > act::normalizeAngleDeg(b);
}

bool angleLess(f32 a, f32 b) {
    return act::normalizeAngleDeg(a) < act::normalizeAngleDeg(b);
}

}  // namespace

// NON_MATCHING: the compiler clears the six transition values separately from the pointers,
// rather than merging both groups across the pointer alignment gap.
CameraHorseLockOnEmpty::CameraHorseLockOnEmpty(const InitArg& arg) : CameraAction(arg) {}

CameraHorseLockOnEmpty::~CameraHorseLockOnEmpty() = default;

// NON_MATCHING: the negative offsets are normalized before loading their limits, and the
// heading temporary uses the normalized zero result instead of a separate zero store.
void CameraHorseLockOnEmpty::enterImpl_(ksys::act::ai::InlineParamPack*) {
    auto* camera = act::getCamera(this);
    if (!camera)
        return;
    auto* player = act::getPlayerActorFromInfo();
    if (!player)
        return;

    const auto& state = camera->getControlBlock().getState();
    sead::Vector3f current;
    act::initPolarCoordFromVector(&current, state.mPos - state.mAt);
    const auto front = player->getMtx().getBase(2);
    auto stick = sead::Vector2f::zero;
    act::getCameraStickInput(&stick);

    const f32 lat = act::normalizeAngleDeg(*mLatSlow_s);
    const f32 lat_offset = act::normalizeAngleDeg(current.y - lat);
    const f32 stick_y = act::normalizeAngleDeg(stick.y * act::getCameraStickYSign());
    const f32 range = angleGreater(stick_y, 0.0f) ? *mLatControlRangeDown_s : *mLatControlRangeUp_s;
    // Retain the old offset only when it agrees with the stick. The vertical limits differ.
    const f32 lat_input = act::normalizeAngleDeg(stick_y * range);
    if (angleGreater(lat_input, 0.0f) && angleGreater(lat_offset, 0.0f)) {
        mLatControl = angleGreater(lat_offset, *mLatControlRangeDown_s) ? *mLatControlRangeDown_s :
                                                                          lat_offset;
    } else if (angleLess(lat_input, 0.0f) && angleLess(lat_offset, 0.0f)) {
        mLatControl = angleGreater(act::normalizeAngleDeg(-lat_offset), *mLatControlRangeUp_s) ?
                          -*mLatControlRangeUp_s :
                          lat_offset;
    } else {
        mLatControl = 0.0f;
    }

    f32 heading = act::normalizeAngleDeg(0.0f);
    if (front.x != 0.0f || front.z != 0.0f)
        heading =
            act::normalizeAngleDeg(sead::Mathf::rad2deg(sead::Mathf::atan2(front.x, front.z)));
    const f32 lng = act::normalizeAngleDeg(act::getOppositeAngleDeg(heading));
    const f32 lng_offset = act::normalizeAngleDeg(current.z - lng);
    const f32 stick_x = *mLngControlRange_s * stick.x * act::getCameraStickXSign();
    const f32 lng_input = act::normalizeAngleDeg(stick_x);
    if (angleGreater(lng_input, 0.0f) && angleGreater(lng_offset, 0.0f)) {
        mLngControl =
            angleGreater(lng_offset, *mLngControlRange_s) ? *mLngControlRange_s : lng_offset;
    } else if (angleLess(lng_input, 0.0f) && angleLess(lng_offset, 0.0f)) {
        mLngControl = angleGreater(act::normalizeAngleDeg(-lng_offset), *mLngControlRange_s) ?
                          -*mLngControlRange_s :
                          lng_offset;
    } else {
        mLngControl = 0.0f;
    }

    if (mStartCus_s) {
        mStartRate = 0.0f;
        mStartPhase = 0.0f;
        mStartCushion = mStartCus_s;
        mStartPhaseStep = *mStartCus_s * sead::Mathf::pi();
    }

    sead::Vector3f from, to;
    act::initPolarCoord(&from, 1.0f, current.y, current.z);
    act::initPolarCoord(&to, 1.0f, lat, lng);
    const auto from_dir = act::calcVectorFromPolarCoord(from);
    const auto to_dir = act::calcVectorFromPolarCoord(to);
    emitMoveBackSLink(from_dir.dot(to_dir));
    mElapsed = 0.0f;
}

void CameraHorseLockOnEmpty::loadParamsImpl_() {
    getStaticParam(&mLatSlow_s, "latSlow");
    getStaticParam(&mLatFast_s, "latFast");
    getStaticParam(&mLatControlRangeUp_s, "latControlRangeUp");
    getStaticParam(&mLatControlRangeDown_s, "latControlRangeDown");
    getStaticParam(&mLatCus_s, "latCus");
    getStaticParam(&mLngControlRange_s, "lngControlRange");
    getStaticParam(&mLngCus_s, "lngCus");
    getStaticParam(&mRadiusSlow_s, "radiusSlow");
    getStaticParam(&mRadiusFast_s, "radiusFast");
    getStaticParam(&mRadiusCus_s, "radiusCus");
    getStaticParam(&mWorldBaseOffset_s, "worldBaseOffset");
    getStaticParam(&mPlayerBaseOffset_s, "playerBaseOffset");
    getStaticParam(&mAtHCus_s, "atHCus");
    getStaticParam(&mAtVCus_s, "atVCus");
    getStaticParam(&mFovySlow_s, "fovySlow");
    getStaticParam(&mFovyFast_s, "fovyFast");
    getStaticParam(&mFovyCus_s, "fovyCus");
    getStaticParam(&mStartCus_s, "startCus");
    getStaticParam(&mSpeedMin_s, "speedMin");
    getStaticParam(&mSpeedMax_s, "speedMax");
}

}  // namespace uking::action

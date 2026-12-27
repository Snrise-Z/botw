#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::action {

CameraEventLookBase::CameraEventLookBase(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventLookBase::loadEventParamsImpl_() {
    getDynamicParam_2(&mAngle_d, "Angle");
    getDynamicParam_2(&mNear_d, "Near");
    getDynamicParam_2(&mMiddle_d, "Middle");
    getDynamicParam_2(&mFar_d, "Far");
    getDynamicParam_2(&mLatMin_d, "LatMin");
    getDynamicParam_2(&mLatMax_d, "LatMax");
    getDynamicParam_2(&mFovyMin_d, "FovyMin");
    getDynamicParam_2(&mFovyMax_d, "FovyMax");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mLatMode_d, "LatMode");
    getDynamicParam_2(&mReviseMode_d, "ReviseMode");
    getDynamicParam_2(&mBaseAngleCamera_d, "BaseAngleCamera");
    getDynamicParam_2(&mBack_d, "Back");
    getDynamicParam_2(&mBgHitJump_d, "BgHitJump");
}

// NON_MATCHING: this build keeps the direction in float registers and negates the components
// there. The original toggles the sign bits in integer registers before the zero-vector check.
void CameraEventLookBase::calcGoalLatFromTargetMtx() {
    sead::Matrix34f mtx = sead::Matrix34f::ident;
    getLookTargetMtx(&mtx);
    auto dir = mtx.getBase(2);
    if (*mBack_d)
        dir = -dir;

    mGoalLat = act::normalizeAngleDeg(0.0f);
    if (dir.z != 0.0f || dir.y != 0.0f || dir.x != 0.0f) {
        const f32 horizontal = sead::Mathf::sqrt(dir.z * dir.z + dir.x * dir.x);
        mGoalLat = act::normalizeAngleDeg(sead::Mathf::atan2(dir.y, horizontal));
    }
    mGoalLat = act::normalizeAngleDeg(sead::Mathf::rad2deg(mGoalLat));
}

void CameraEventLookBase::initLookTarget() {}

void CameraEventLookBase::getLookTargetMtx(sead::Matrix34f*) {}

}  // namespace uking::action

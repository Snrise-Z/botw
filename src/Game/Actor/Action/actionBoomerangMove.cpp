#include "Game/Actor/Action/actionBoomerangMove.h"

#include <math/seadVector.h>

#include "Game/Actor/Action/actionRemainsWaterChaseBulletMove.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

void debugPrintValueAtPosMaybe(const char*, const sead::Vector3f*, const char*, ...) {}

// NON_MATCHING: the two inlined core-id temporaries are assigned to the opposite stack slots;
// the instructions, the control flow and the called functions are otherwise identical.
void lerpVec3FrameRateIndependent(sead::Vector3f* from, const sead::Vector3f* to, f32 t) {
    if ((from->x == 0.0f && from->y == 0.0f && from->z == 0.0f) ||
        (to->x == 0.0f && to->y == 0.0f && to->z == 0.0f)) {
        ksys::VFR::lerp(from, *to, t);
    } else {
        ksys::util::slerpVec3(from, to, ksys::VFR::getLerpFactor(t));
    }
}

BoomerangMove::BoomerangMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BoomerangMove::~BoomerangMove() = default;

bool BoomerangMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BoomerangMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void BoomerangMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void BoomerangMove::loadParams_() {
    getStaticParam(&mPreCurveTimer_s, "PreCurveTimer");
    getStaticParam(&mRadSpeed_s, "RadSpeed");
    getStaticParam(&mCurveSpeedRate_s, "CurveSpeedRate");
    getStaticParam(&mStraightSpeedRate_s, "StraightSpeedRate");
    getStaticParam(&mCurvePredictFrame_s, "CurvePredictFrame");
    getStaticParam(&mCurveCheckYDist_s, "CurveCheckYDist");
    getStaticParam(&mStraightPredictFrame_s, "StraightPredictFrame");
    getStaticParam(&mStraightCheckYDist_s, "StraightCheckYDist");
    getStaticParam(&mFlyLimitTime_s, "FlyLimitTime");
    getStaticParam(&mCatchAttentionName_s, "CatchAttentionName");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void BoomerangMove::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

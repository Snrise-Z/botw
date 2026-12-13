#include "Game/Actor/AI/aiWizzrobeCircleMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WizzrobeCircleMove::WizzrobeCircleMove(const InitArg& arg) : CircleMoveTarget(arg) {}

WizzrobeCircleMove::~WizzrobeCircleMove() = default;

bool WizzrobeCircleMove::init_(sead::Heap* heap) {
    return CircleMoveTarget::init_(heap);
}

void WizzrobeCircleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mRadiusTimer_s > 0.0f) {
        mTimer = ksys::Timer(*mRadiusTimer_s, *mRadiusTimer_s, -1.0f);
        mIsFinRadius = false;
    } else {
        mIsFinRadius = true;
        if (*mEndTimer_s > 0.0f) {
            mTimer = ksys::Timer(*mEndTimer_s, *mEndTimer_s, -1.0f);
        } else {
            mTimer = {};
            setFinished();
        }
    }

    CircleMoveTarget::enter_(params);
}

// NON_MATCHING: pure codegen difference. The floating-point comparisons that guard the timer
// updates are encoded with a different condition code; the behaviour is identical except for NaN.
void WizzrobeCircleMove::calc_() {
    CircleMoveTarget::calc_();

    if (mIsFinRadius) {
        if (mTimer.value > sead::Mathf::epsilon())
            mTimer.update();
        if (mTimer.value > sead::Mathf::epsilon())
            return;
    } else {
        mTimer.update();
        if (mTimer.value > sead::Mathf::epsilon())
            return;

        mIsFinRadius = true;
        if (*mEndTimer_s > 0.0f) {
            mTimer = ksys::Timer(*mEndTimer_s, *mEndTimer_s, -1.0f);
            return;
        }
        mTimer = {};
    }

    if (getCurrentChild()->isChangeable())
        setFinished();
}

void WizzrobeCircleMove::leave_() {
    CircleMoveTarget::leave_();
}

void WizzrobeCircleMove::changeToMoveChild(sead::Vector3f* pos) {
    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f att_pos;
    getCenterPos(&att_pos);
    if (!*mIsAttCentral_s)
        att_pos = *pos + (*pos - att_pos);

    pack.addVec3(att_pos, "AttPos", -1);
    pack.addVec3(*pos, "TargetPos", -1);
    changeChild("移動", &pack);
}

void WizzrobeCircleMove::updateChildTargetPos(sead::Vector3f* pos) {
    auto* child = getCurrentChild();

    sead::Vector3f att_pos;
    getCenterPos(&att_pos);
    if (!*mIsAttCentral_s)
        att_pos = *pos + (*pos - att_pos);

    child->setDynamicParam(att_pos, "AttPos");
    child->setDynamicParam(*pos, "TargetPos");
}

f32 WizzrobeCircleMove::getCircleRadius() {
    f32 radius = *mFinRadius_s;
    if (!mIsFinRadius)
        radius += (*mRadius_s - radius) * (mTimer.value / *mRadiusTimer_s);
    return radius;
}

void WizzrobeCircleMove::loadParams_() {
    CircleMoveTarget::loadParams_();
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mRadiusTimer_s, "RadiusTimer");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIsAttCentral_s, "IsAttCentral");
}

}  // namespace uking::ai

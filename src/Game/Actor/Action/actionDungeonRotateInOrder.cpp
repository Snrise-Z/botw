#include "Game/Actor/Action/actionDungeonRotateInOrder.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/System/VFR.h"

namespace uking::action {

DungeonRotateInOrder::DungeonRotateInOrder(const InitArg& arg) : DungeonRotateBase(arg) {}

bool DungeonRotateInOrder::init_(sead::Heap* heap) {
    return DungeonRotateBase::init_(heap);
}

void DungeonRotateInOrder::enter_(ksys::act::ai::InlineParamPack* params) {
    DungeonRotateBase::enter_(params);

    const f32 angle = sead::Mathf::deg2rad(*mTiltAngle_m);
    mTargetRotRad = mCurrentRotRad + (*mDgnRotDir_m == 0 ? -angle : angle);
}

void DungeonRotateInOrder::leave_() {
    DungeonRotateBase::leave_();
}

void DungeonRotateInOrder::loadParams_() {
    DungeonRotateBase::loadParams_();
    getMapUnitParam(&mDgnRotDir_m, "DgnRotDir");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
}

void DungeonRotateInOrder::calc_() {
    DungeonRotateBase::calc_();
    updateRotateSpeed();

    const f32 rate = mCurrentRotateSpeed * ksys::VFR::instance()->getDeltaFrame();
    bool done;
    if (mCurrentRotRad < mTargetRotRad) {
        const f32 next = mCurrentRotRad + rate;
        done = (next >= mTargetRotRad) | (next < mCurrentRotRad);
        mCurrentRotRad = done ? mTargetRotRad : next;
    } else if (mCurrentRotRad > mTargetRotRad) {
        const f32 next = mCurrentRotRad - rate;
        done = (next <= mTargetRotRad) | (mCurrentRotRad < next);
        mCurrentRotRad = done ? mTargetRotRad : next;
    } else {
        done = true;
    }

    if (mFieldBodyGroup)
        applyRotation(mRotationAxis * mCurrentRotRad, mTargetRotRad < mCurrentRotRad);

    if (done) {
        onRotateStop();
        setFinished();
    }
}

}  // namespace uking::action

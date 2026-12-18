#include "Game/Actor/Action/actionDungeonRotateShuttle.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/System/VFR.h"

namespace uking::action {

DungeonRotateShuttle::DungeonRotateShuttle(const InitArg& arg) : DungeonRotateBase(arg) {}

DungeonRotateShuttle::~DungeonRotateShuttle() = default;

bool DungeonRotateShuttle::init_(sead::Heap* heap) {
    return DungeonRotateBase::init_(heap);
}

void DungeonRotateShuttle::enter_(ksys::act::ai::InlineParamPack* params) {
    DungeonRotateBase::enter_(params);

    const f32 angle = sead::Mathf::deg2rad(*mTiltAngle_m);
    mTargetRotRad = mCurrentRotRad + (*mRotDir_s == 0 ? -angle : angle);
}

void DungeonRotateShuttle::leave_() {
    DungeonRotateBase::leave_();
}

void DungeonRotateShuttle::loadParams_() {
    DungeonRotateBase::loadParams_();
    getStaticParam(&mRotDir_s, "RotDir");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
}

void DungeonRotateShuttle::calc_() {
    DungeonRotateBase::calc_();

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

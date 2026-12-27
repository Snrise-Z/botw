#include "Game/Actor/Action/actionBackWalkBase.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

// NON_MATCHING: the address of the rotation speed is kept in a register across the parameter clear.
BackWalkBase::BackWalkBase(const InitArg& arg) : ActionEx(arg) {}

BackWalkBase::~BackWalkBase() = default;

void BackWalkBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->getCharacterController())
        return;

    mWalkTimer.reset(static_cast<f32>(*mTime_s));
    mBlockedTimer.reset(20.0f);
    act::getActorRotationMatrix2(&mRotationMtx, mActor);
    mRotationSpeed.value = mRotationSpeed.prev_value = mActor->getAngVelocity().length();
    mFlags.set(Flag::Changeable);
}

void BackWalkBase::leave_() {
    ActionEx::leave_();
}

void BackWalkBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDecelRatio_s, "DecelRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsCliffCheck_s, "IsCliffCheck");
}

void BackWalkBase::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action

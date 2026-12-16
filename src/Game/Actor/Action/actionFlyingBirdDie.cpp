#include "Game/Actor/Action/actionFlyingBirdDie.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

FlyingBirdDie::FlyingBirdDie(const InitArg& arg) : FlyingActorDamageBase(arg) {}

FlyingBirdDie::~FlyingBirdDie() = default;

bool FlyingBirdDie::init_(sead::Heap* heap) {
    return FlyingActorDamageBase::init_(heap);
}

void FlyingBirdDie::enter_(ksys::act::ai::InlineParamPack* params) {
    mHitGroundCheckTimer.reset(*mEnableHitGroundCheckTimer_s);
    mIsChangeStateFallOnce = false;

    FlyingActorDamageBase::enter_(params);
    uking::act::disableAttClientsAndTgtBodyContact(mActor);
}

void FlyingBirdDie::leave_() {
    FlyingActorDamageBase::leave_();
}

void FlyingBirdDie::loadParams_() {
    FlyingActorDamageBase::loadParams_();
    getStaticParam(&mEnableHitGroundCheckTimer_s, "EnableHitGroundCheckTimer");
    getStaticParam(&mIsChangeStateFallOnce_s, "IsChangeStateFallOnce");
}

void FlyingBirdDie::calc_() {
    FlyingActorDamageBase::calc_();
}

void FlyingBirdDie::onFallStart() {
    if (*mIsChangeStateFallOnce_s)
        mIsChangeStateFallOnce = true;
}

bool FlyingBirdDie::isOnGround() {
    if (mIsChangeStateFallOnce && mIsOnGround)
        return true;

    // The actor may only land once the hit ground check timer has run out.
    if (mHitGroundCheckTimer.value <= sead::Mathf::epsilon())
        return FlyingCharacterFreeFallBase::isOnGround();

    mHitGroundCheckTimer.update();
    return mHitGroundCheckTimer.value <= sead::Mathf::epsilon() &&
           FlyingCharacterFreeFallBase::isOnGround();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionFlyingCharacterBlownOff.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

FlyingCharacterBlownOff::FlyingCharacterBlownOff(const InitArg& arg)
    : FlyingCharacterFreeFallBase(arg) {}

FlyingCharacterBlownOff::~FlyingCharacterBlownOff() = default;

bool FlyingCharacterBlownOff::init_(sead::Heap* heap) {
    return FlyingCharacterFreeFallBase::init_(heap);
}

// NON_MATCHING: The launch velocity components are loaded and multiplied in a different order.
void FlyingCharacterBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingCharacterFreeFallBase::enter_(params);
    playAS("Fall", false, 0, 0, -1.0f);
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    sead::Vector3f dir{0.0f, 0.0f, 1.0f};
    auto* damage = act::getDamageMgrDerived(mActor);
    ai::getDamageImpactDir(&dir, mActor, damage);
    // The weapon is queried here, but only the two configured speeds determine the launch.
    if (damage)
        act::getAttackerWeaponImpactScale(damage);
    const auto velocity = dir * *mSpeed_s - cc->mGravityDir * *mRiseSpeed_s;
    act::setCharacterControllerFrameVelocity(cc, velocity);
}

void FlyingCharacterBlownOff::leave_() {
    FlyingCharacterFreeFallBase::leave_();
}

void FlyingCharacterBlownOff::loadParams_() {
    FlyingCharacterFreeFallBase::loadParams_();
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mFallAS_s, "FallAS");
    getStaticParam(&mOnGroundAS_s, "OnGroundAS");
}

void FlyingCharacterBlownOff::calc_() {
    FlyingCharacterFreeFallBase::calc_();
}

void FlyingCharacterBlownOff::onFallStart() {
    if (!mFallAS_s.isEmpty())
        playAS(mFallAS_s.cstr(), true, 0, 0, -1.0f);
}

void FlyingCharacterBlownOff::onLand() {
    if (!mOnGroundAS_s.isEmpty())
        playAS(mOnGroundAS_s.cstr(), true, 0, 0, -1.0f);
}

void FlyingCharacterBlownOff::calcInAir(ksys::phys::CharacterController* cc) {
    FlyingCharacterFreeFallBase::calcInAir(cc);
}

// NON_MATCHING: The ground normal and gravity fallback share storage and a single chase call.
void FlyingCharacterBlownOff::calcOnGround(ksys::phys::CharacterController* cc) {
    if (isFinishedAS(0, 0)) {
        setFinished();
        return;
    }
    if (*mIsControlRotation_s)
        alignToGround(cc);
    else
        act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatioOnGround_s);
    act::dampCharacterControllerVelocityExceptAlongDir(cc, -sead::Vector3f::ey,
                                                       *mPosReduceRatioOnGround_s);
}

}  // namespace uking::action

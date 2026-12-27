#include "Game/Actor/Action/actionFlyingActorDamageBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

FlyingActorDamageBase::FlyingActorDamageBase(const InitArg& arg)
    : FlyingCharacterFreeFallBase(arg) {}

FlyingActorDamageBase::~FlyingActorDamageBase() = default;

bool FlyingActorDamageBase::init_(sead::Heap* heap) {
    return FlyingCharacterFreeFallBase::init_(heap);
}

void FlyingActorDamageBase::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingCharacterFreeFallBase::enter_(params);
    if (auto* cc = mActor->getCharacterController()) {
        sead::Vector3f dir = sead::Vector3f::ez;
        auto* damage = act::getDamageMgrDerived(mActor);
        ai::getDamageImpactDir(&dir, mActor, damage);
        applyHitImpactVelocity(cc, dir);
    }
}

void FlyingActorDamageBase::leave_() {
    FlyingCharacterFreeFallBase::leave_();
}

void FlyingActorDamageBase::loadParams_() {
    FlyingCharacterFreeFallBase::loadParams_();
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceSmallSwordL_s, "HitImpactForceSmallSwordL");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceLargeSwordL_s, "HitImpactForceLargeSwordL");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
    getStaticParam(&mHitImpactForceSpearL_s, "HitImpactForceSpearL");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mLastSpeedRatio_s, "LastSpeedRatio");
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mIsCheckFallASFinished_s, "IsCheckFallASFinished");
    getStaticParam(&mIsIgnoreSameAS4Fall_s, "IsIgnoreSameAS4Fall");
    getStaticParam(&mIsIgnoreSameAS4OnGround_s, "IsIgnoreSameAS4OnGround");
    getStaticParam(&mFallAS_s, "FallAS");
    getStaticParam(&mOnGroundAS_s, "OnGroundAS");
}

void FlyingActorDamageBase::calc_() {
    FlyingCharacterFreeFallBase::calc_();
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }
    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Alive))
        return;

    auto* damage = act::getDamageMgrDerived(mActor);
    if (damage && act::isHitImpactForceDamageTypeMaybe(damage->getDamageType())) {
        sead::Vector3f dir;
        if (damage->getDamageDir(&dir)) {
            ai::getDamageImpactDir(&dir, mActor, damage);
            applyHitImpactVelocity(cc, dir);
        }
    }
}

// NON_MATCHING: The impact vector spills across the velocity reads instead of staying in registers.
void FlyingActorDamageBase::applyHitImpactVelocity(ksys::phys::CharacterController* cc,
                                                   const sead::Vector3f& dir) {
    sead::Vector3f impact;
    ksys::util::projectOnPlane(&impact, dir, cc->mGravityDir);
    impact.normalize();
    impact *= getHitImpactForce();
    const auto rise = cc->mGravityDir * *mRiseSpeed_s;

    sead::Vector3f velocity;
    cc->getLinearVelocity(&velocity);
    ksys::util::projectOnPlane(&velocity, velocity, cc->mGravityDir);
    velocity *= *mLastSpeedRatio_s;
    velocity -= rise * 30.0f;
    velocity += impact * 30.0f;
    cc->setVelocity(velocity);
}

// NON_MATCHING: The compiler tests reaction 2 before reaction 1 rather than the reverse.
f32 FlyingActorDamageBase::getHitImpactForce() const {
    auto* damage = act::getDamageMgrDerived(mActor);
    if (!damage)
        return *mHitImpactForceSmallSwordS_s;

    const auto type = damage->getDamageType();
    f32 force;
    switch (damage->getReactionType()) {
    case 1:
        // The original tests these reactions separately, but both use the spear settings.
        if (act::isLargeHitImpactDamageTypeMaybe(type))
            force = *mHitImpactForceSpearL_s;
        else
            force = *mHitImpactForceSpearS_s;
        break;
    case 2:
        if (act::isLargeHitImpactDamageTypeMaybe(type))
            force = *mHitImpactForceSpearL_s;
        else
            force = *mHitImpactForceSpearS_s;
        break;
    default:
        if (act::isLargeHitImpactDamageTypeMaybe(type))
            force = *mHitImpactForceSmallSwordL_s;
        else
            force = *mHitImpactForceSmallSwordS_s;
        break;
    }
    return force * act::getAttackerWeaponImpactScale(damage);
}

void FlyingActorDamageBase::calcInAir(ksys::phys::CharacterController* cc) {
    if (*mIsCheckFallASFinished_s && isFinishedAS(0, 0)) {
        setFinished();
        return;
    }
    FlyingCharacterFreeFallBase::calcInAir(cc);
}

// NON_MATCHING: The two up directions share a stack slot and the chase call is merged.
void FlyingActorDamageBase::calcOnGround(ksys::phys::CharacterController* cc) {
    if (isFinishedAS(0, 0))
        setFinished();
    if (*mIsControlRotation_s)
        alignToGround(cc);
    else
        act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatioOnGround_s);
    act::dampCharacterControllerVelocityExceptAlongDir(cc, -sead::Vector3f::ey,
                                                       *mPosReduceRatioOnGround_s);
    FlyingCharacterFreeFallBase::calcOnGround(cc);
}

void FlyingActorDamageBase::playFallAS() {
    if (!mFallAS_s.isEmpty())
        playAS(mFallAS_s.cstr(), *mIsIgnoreSameAS4Fall_s, 0, 0, -1.0f);
}

void FlyingActorDamageBase::playOnGroundAS() {
    if (!mOnGroundAS_s.isEmpty())
        playAS(mOnGroundAS_s.cstr(), *mIsIgnoreSameAS4OnGround_s, 0, 0, -1.0f);
}

}  // namespace uking::action

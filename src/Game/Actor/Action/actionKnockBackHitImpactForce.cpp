#include "Game/Actor/Action/actionKnockBackHitImpactForce.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

KnockBackHitImpactForce::KnockBackHitImpactForce(const InitArg& arg) : ActionEx(arg) {}

KnockBackHitImpactForce::~KnockBackHitImpactForce() = default;

// NON_MATCHING: Only the original zeroes an unused local velocity on the slow-time return.
// Stack slots differ; the body test comes earlier and the negated Y product is computed directly.
void KnockBackHitImpactForce::enter_(ksys::act::ai::InlineParamPack* params) {
    auto direction = sead::Vector3f::ez;
    if (auto* damage_mgr = act::getDamageMgrDerived(mActor)) {
        if (isCancelledBySlowTime() && damage_mgr->isSlowTime())
            return;
        calcImpactDir(&direction, mActor, damage_mgr);
    } else {
        direction = -mActor->getMtx().getBase(2);
    }

    auto velocity = sead::Vector3f::zero;
    auto* actor = mActor;
    uking::ai::calcVelocityPlusImpulse(&velocity, actor, &direction, getHitImpactForce());
    mVelocity.value = velocity;
    mVelocity.prev_value = velocity;

    // Actors without a character controller receive just the impulse, directed upwards.
    if (!mActor->getCharacterController()) {
        const f32 force = getHitImpactForce();
        if (auto* body = mActor->getMainBody()) {
            auto impulse = force * direction;
            if (impulse.y < 0.0f)
                impulse.y = -impulse.y;
            body->setLinearVelocity(impulse * 30.0f);
        }
    }
}

f32 KnockBackHitImpactForce::getHitImpactForce() const {
    auto* damage_mgr = act::getDamageMgrDerived(mActor);
    if (!damage_mgr)
        return *mHitImpactForceSmallSwordS_s;

    const f32* force;
    switch (damage_mgr->getReactionType()) {
    case 2:
        if (act::isLargeHitImpactDamageTypeMaybe(damage_mgr->getDamageType()))
            force = mHitImpactForceSpearL_s;
        else
            force = mHitImpactForceSpearS_s;
        break;
    case 1:
        if (act::isLargeHitImpactDamageTypeMaybe(damage_mgr->getDamageType()))
            force = mHitImpactForceLargeSwordL_s;
        else
            force = mHitImpactForceLargeSwordS_s;
        break;
    default:
        if (act::isLargeHitImpactDamageTypeMaybe(damage_mgr->getDamageType()))
            force = mHitImpactForceSmallSwordL_s;
        else
            force = mHitImpactForceSmallSwordS_s;
        break;
    }
    const f32 impact = *force;
    return impact * act::getAttackerWeaponImpactScale(damage_mgr);
}

void KnockBackHitImpactForce::calcImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                                            act::DamageManagerBase* damage_mgr) {
    uking::ai::getDamageImpactDir(dir, actor, damage_mgr);
}

bool KnockBackHitImpactForce::updateImpactDirOnHitMaybe(sead::Vector3f* dir,
                                                        act::DamageManagerBase* damage_mgr) {
    return damage_mgr && damage_mgr->getDamageDirection(dir);
}

// NON_MATCHING: The original keeps &mVelReduce_s in a saved register across the six
// weapon parameter lookups. Here its address is computed just before the lookup.
void KnockBackHitImpactForce::loadParams_() {
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceSmallSwordL_s, "HitImpactForceSmallSwordL");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceLargeSwordL_s, "HitImpactForceLargeSwordL");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
    getStaticParam(&mHitImpactForceSpearL_s, "HitImpactForceSpearL");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mHighSpeedY_s, "HighSpeedY");
    getStaticParam(&mVelReduceY_s, "VelReduceY");
}

void KnockBackHitImpactForce::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action

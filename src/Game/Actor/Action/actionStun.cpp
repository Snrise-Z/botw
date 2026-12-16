#include "Game/Actor/Action/actionStun.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

Stun::Stun(const InitArg& arg) : ksys::act::ai::Action(arg) {}

Stun::~Stun() = default;

// NON_MATCHING: the two stores that initialise the knockback speed are not combined into one
// 8-byte store and the successful-return value is materialised before the last angular velocity
// store instead of after it; the logic is otherwise identical.
bool Stun::initKnockbackFromDamage() {
    auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
    if (!damage_mgr)
        return false;

    if (!uking::act::isHitImpactForceDamageTypeMaybe(damage_mgr->getDamageType()))
        return false;

    sead::Vector3f dir = sead::Vector3f::zero;
    if (!damage_mgr->getDamageDirection(&dir))
        return false;

    damage_mgr = uking::act::getDamageMgrDerived(mActor);
    const float* force_s;
    if (damage_mgr) {
        const s32 reaction_type = damage_mgr->getReactionType();
        if (reaction_type == 2)
            force_s = mHitImpactForceSpearS_s;
        else if (reaction_type == 1)
            force_s = mHitImpactForceSpearS_s;
        else
            force_s = mHitImpactForceSmallSwordS_s;
    } else {
        force_s = mHitImpactForceSmallSwordS_s;
    }
    dir *= *force_s;
    dir += mActor->getVelocity();

    if (auto* cc = mActor->getCharacterController()) {
        const f32 speed = dir.normalize();
        mSpeed.value = mSpeed.prev_value = speed;
        uking::act::setCharacterControllerFrontDir(cc, dir);
    }

    const sead::Vector3f& ang_velocity = mActor->getAngVelocity();
    mAngularVelocity.value = ang_velocity;
    mAngularVelocity.prev_value = ang_velocity;

    return true;
}

void Stun::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("Stun", true, 0, 0, -1.0f);
    mTimer.reset(static_cast<f32>(*mTime_s), -1.0f);

    if (!initKnockbackFromDamage()) {
        sead::Vector3f dir = mActor->getVelocity();
        if (auto* cc = mActor->getCharacterController()) {
            const f32 speed = dir.normalize();
            mSpeed.value = mSpeed.prev_value = speed;
            uking::act::setCharacterControllerFrontDir(cc, dir);
        }

        const sead::Vector3f& ang_velocity = mActor->getAngVelocity();
        mAngularVelocity.value = ang_velocity;
        mAngularVelocity.prev_value = ang_velocity;
    }

    mState = 0;
    mFlags.set(Flag::Changeable);
}

void Stun::leave_() {
    ksys::act::ai::Action::leave_();
}

void Stun::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
}

void Stun::calc_() {
    switch (mState) {
    case 0:
        if (!initKnockbackFromDamage())
            mSpeed *= 0.75f;
        mAngularVelocity *= 0.75f;
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon()) {
            playAS("StunRecover", false, 0, 0, -1.0f);
            mState = 1;
        }
        break;
    case 1:
        mAngularVelocity *= 0.75f;
        mSpeed *= 0.78f;
        if (isFinishedAS(0, 0))
            setFinished();
        break;
    default:
        setFailed();
        break;
    }

    mAngularVelocity.updateStats();
    mSpeed.updateStats();

    if (auto* cc = mActor->getCharacterController()) {
        cc->setSpeed(mSpeed.value * 30.0f);
        cc->setAngularVelocity(mAngularVelocity.value * 30.0f);
    }
}

}  // namespace uking::action

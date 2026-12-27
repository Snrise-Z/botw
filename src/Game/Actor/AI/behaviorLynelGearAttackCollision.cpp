#include "Game/Actor/AI/behaviorLynelGearAttackCollision.h"

namespace uking::behavior {

LynelGearAttackCollision::LynelGearAttackCollision(const InitArg& arg) : Behavior(arg) {}

bool LynelGearAttackCollision::init_(sead::Heap*) {
    return true;
}

void LynelGearAttackCollision::enter() {
    mFlags.makeAllZero();
    mLastGear = 0;
    mActivationDelay.reset(20.0f);
}

void LynelGearAttackCollision::leave() {}

void LynelGearAttackCollision::loadParams() {
    getS32(&mAttackIntensity, "AttackIntensity");
    getF32(&mDamageScaleGear[0], "DamageScaleGear0");
    getF32(&mDamageScaleGear[1], "DamageScaleGear1");
    getF32(&mDamageScaleGear[2], "DamageScaleGear2");
    getF32(&mDamageScaleGear[3], "DamageScaleGear3");
    getF32(&mDamageScaleGear[4], "DamageScaleGearTop");
    getBool(&mIsGuardPierce, "IsGuardPierce");
    getBool(&mIsForceGuardBreak, "IsForceGuardBreak");
    getBool(&mIsInvinciblePierce, "IsIniviciblePierce");
    getString(&mAttackRigidName, "AttackRigidName");
}

}  // namespace uking::behavior

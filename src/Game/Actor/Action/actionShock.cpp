#include "Game/Actor/Action/actionShock.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

Shock::Shock(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void Shock::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void Shock::leave_() {
    ksys::act::ai::Action::leave_();
}

// NON_MATCHING: Clang computes the KnockBackTime destination at the third lookup instead of
// keeping it in a saved register across the first two lookups, reducing the stack frame.
void Shock::loadParams_() {
    getStaticParam(&mHitImpactForce_s, "HitImpactForce");
    getStaticParam(&mVelReduce_s, "VelReduce");
    getStaticParam(&mKnockBackTime_s, "KnockBackTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mASSlot_s, "ASSlot");
}

void Shock::calc_() {
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }

    if (mTimer.value <= sead::Mathf::epsilon()) {
        controller->setSpeed(0.0f);
        uking::act::dampCharacterControllerAngularVelocity(controller, *mVelReduce_s);
    } else {
        uking::act::dampCharacterControllerLinearVelocity(controller, *mVelReduce_s);
        uking::act::dampCharacterControllerAngularVelocity(controller, *mVelReduce_s);
        mTimer.update();
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

bool Shock::canDropWeapon() {
    if (*mWeaponIdx_s < 0)
        return false;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    return enemy && enemy->hasAnyWeaponAttackInfo();
}

void Shock::dropWeapon(const sead::Vector3f* velocity) {
    uking::ai::combatActorDropWeapon(mActor, velocity, *mWeaponIdx_s, true, false, nullptr, false);
}

}  // namespace uking::action

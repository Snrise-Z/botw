#include "Game/Actor/AI/aiLandHumEnemyThrowWeapon.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LandHumEnemyThrowWeapon::LandHumEnemyThrowWeapon(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LandHumEnemyThrowWeapon::~LandHumEnemyThrowWeapon() = default;

void LandHumEnemyThrowWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToWeaponThrowChild();
}

void LandHumEnemyThrowWeapon::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LandHumEnemyThrowWeapon::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("武器投げ")) {
            mTimer.reset(static_cast<f32>(*mWaitTimeMax_s));

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("待機", &pack);
            return;
        }
    }

    child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("武器取得") || isCurrentChild("怒り")) {
            setFinished();
            return;
        }
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("待機")) {
        mTimer.update();

        if (isThrownWeaponHeldByPlayerMaybe()) {
            changeToAngerChild();
            return;
        }

        if (hasThrownWeaponSettledMaybe()) {
            setFinished();
            return;
        }

        if (!changeToAcquireWeaponChild()) {
            auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
            if (enemy) {
                ksys::act::BaseProcLink& link = enemy->getWeaponSlotLink(*mWeaponIdx_s);
                if (link.hasProc()) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&link, &accessor);

                    sead::Vector3f pos;
                    ksys::act::acc::getMtxPos(accessor, &pos);
                    setBoneControlLookAtPosWithOffset(mActor, pos);
                }
            }
        }
    } else if (isCurrentChild("怒り")) {
        const sead::Vector3f pos = *mTargetPos_d;
        setBoneControlLookAtPosWithOffset(mActor, pos);
    }

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void LandHumEnemyThrowWeapon::changeToWeaponThrowChild() {
    mIsWeaponThrown = isWeaponThrown();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("武器投げ", &pack);
}

void LandHumEnemyThrowWeapon::changeToAngerChild() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy) {
        const s32 weapon_idx = *mWeaponIdx_s;
        enemy->getWeaponSlotLink(weapon_idx).reset();
        enemy->resetEquippedWeaponSlotMaybe(weapon_idx);
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("怒り", &pack);
}

// NON_MATCHING: the original reads the actor and weapon positions and the near distance in a
// different order and keeps the actor pointer alive in another stack slot; the checks and calls
// are identical.
bool LandHumEnemyThrowWeapon::changeToAcquireWeaponChild() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(
        enemy->getWeaponSlotLink(*mWeaponIdx_s).getProc(nullptr, nullptr));
    if (!weapon || !weapon->isCalc())
        return false;

    if (!sead::DynamicCast<uking::act::Weapon>(weapon))
        return false;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const sead::Vector3f weapon_pos = weapon->getMtx().getTranslation();
    const f32 dx = actor_pos.x - weapon_pos.x;
    const f32 dz = actor_pos.z - weapon_pos.z;
    const f32 near_dist = *mThrowWeaponNearDist_s;
    if (dx * dx + dz * dz <= near_dist * near_dist) {
        ksys::act::ai::InlineParamPack pack;
        pack.acquireActor(weapon, "TargetWeapon", -1);
        changeChild("武器取得", &pack);
        return true;
    }

    return false;
}

// NON_MATCHING: the original keeps the runtime type info pointer and its guard alive in other
// stack slots, giving a smaller stack frame; the cast, the null check and the tail call are
// identical.
bool LandHumEnemyThrowWeapon::isWeaponThrown() const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(
        enemy->getWeaponSlotLink(*mWeaponIdx_s).getProc(nullptr, nullptr));
    if (!weapon)
        return false;
    if (!sead::DynamicCast<uking::act::Weapon>(weapon))
        return false;

    return weapon->isThrowingWeapon();
}

// NON_MATCHING: the original materialises the boolean results with separate branches to the
// return sites instead of a shared epilogue; the weapon slot checks are identical.
bool LandHumEnemyThrowWeapon::isThrownWeaponHeldByPlayerMaybe() const {
    if (!mIsWeaponThrown)
        return false;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(
        enemy->getWeaponSlotLink(*mWeaponIdx_s).getProc(nullptr, nullptr));
    if (!weapon)
        return !enemy->getWeaponSlotLink(*mWeaponIdx_s).hasProc();

    if (!weapon->isCalc())
        return true;

    if (!sead::DynamicCast<uking::act::Weapon>(weapon))
        return false;

    if (static_cast<ksys::act::WeaponBase*>(weapon)->hasParentActor() && weapon->isParentPlayer())
        return true;

    return false;
}

bool LandHumEnemyThrowWeapon::hasThrownWeaponSettledMaybe() const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy) {
        auto* weapon = sead::DynamicCast<uking::act::Weapon>(
            enemy->getWeaponSlotLink(*mWeaponIdx_s).getProc(nullptr, nullptr));
        if (weapon && weapon->isCalc()) {
            if (sead::DynamicCast<uking::act::Weapon>(weapon)) {
                if (weapon->isWeaponOnGround())
                    return true;
                if (static_cast<ksys::act::WeaponBase*>(weapon)->hasParentActor() &&
                    !weapon->isParentPlayer())
                    return true;
                if (weapon->mMagneComponent && weapon->mMagneComponent->isMagneGrabbed())
                    return true;
                if (weapon->getInWater())
                    return true;
            }
        }
    }

    return mTimer.value <= sead::Mathf::epsilon();
}

bool LandHumEnemyThrowWeapon::isChangeable() const {
    return false;
}

void LandHumEnemyThrowWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mThrowWeaponNearDist_s, "ThrowWeaponNearDist");
    getStaticParam(&mWaitTimeMax_s, "WaitTimeMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai

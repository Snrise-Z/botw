#include "Game/Actor/AI/aiEnemyBaseArrowAttack.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyBaseArrowAttack::EnemyBaseArrowAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyBaseArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToPrepare();
}

void EnemyBaseArrowAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void EnemyBaseArrowAttack::changeToPrepare() {
    auto* actor = mActor;
    const s32 weapon_idx = *mWeaponIdx_s;
    {
        uking::act::Weapon::ActionRequest request;
        request.action = 2;
        request.user_data = 0;
        uking::ai::requestEquippedWeaponAction(actor, weapon_idx, request);
    }

    const sead::Vector3f target_pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("準備", &params);
}

void EnemyBaseArrowAttack::changeToReloadChild() {
    const sead::Vector3f target_pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("リロード", &params);
}

void EnemyBaseArrowAttack::changeToAttackChild() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        enemy->mGlobalNoAtkTimer.reset(
            uking::act::getRandomAttackInterval(*mIntervalIntensity_s, &enemy->mAttackInterval));
    }

    const sead::Vector3f target_pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("攻撃", &params);
}

void EnemyBaseArrowAttack::updateChildTargetPos() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void EnemyBaseArrowAttack::updateExtraMaybe() {}

void EnemyBaseArrowAttack::calc_() {
    updateChildTargetPos();
    updateExtraMaybe();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("リロード")) {
            changeToAttackChild();
            return;
        }
        if (isCurrentChild("攻撃")) {
            setFinished();
            return;
        }
    }

    if (!isCurrentChild("準備"))
        return;
    if (!getCurrentChild()->isChangeable())
        return;
    if (!isEquippedWeaponPreparedMaybe(mActor, *mWeaponIdx_s))
        return;
    changeToReloadChild();
}

bool EnemyBaseArrowAttack::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyBaseArrowAttack::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!getCurrentChild()->isFinished())
        return false;
    return isCurrentChild("攻撃");
}

}  // namespace uking::ai

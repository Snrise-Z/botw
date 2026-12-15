#include "Game/Actor/AI/aiEnemySkyArrowAttack.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemySkyArrowAttack::EnemySkyArrowAttack(const InitArg& arg) : EnemyBaseArrowAttack(arg) {}

EnemySkyArrowAttack::~EnemySkyArrowAttack() = default;

bool EnemySkyArrowAttack::init_(sead::Heap* heap) {
    return EnemyBaseArrowAttack::init_(heap);
}

void EnemySkyArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseArrowAttack::enter_(params);
}

void EnemySkyArrowAttack::leave_() {
    EnemyBaseArrowAttack::leave_();
}

void EnemySkyArrowAttack::loadParams_() {
    EnemyBaseArrowAttack::loadParams_();
}

void EnemySkyArrowAttack::calc_() {
    EnemyBaseArrowAttack::calc_();
}

void EnemySkyArrowAttack::changeToReloadChild() {
    EnemyBaseArrowAttack::changeToReloadChild();
}

void EnemySkyArrowAttack::changeToAttackChild() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        enemy->mGlobalNoAtkTimer.reset(
            uking::act::getRandomAttackInterval(*mIntervalIntensity_s, &enemy->mAttackInterval));
    }

    sead::Vector3f target_pos = *mTargetPos_d;
    target_pos.y += 100.0f;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    params.addActor(*uking::ai::getEnemyTargetLinkOrEmpty(mActor), "TargetActor", -1);
    changeChild("攻撃", &params);
}

}  // namespace uking::ai

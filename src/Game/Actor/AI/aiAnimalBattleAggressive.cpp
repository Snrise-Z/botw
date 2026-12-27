#include "Game/Actor/AI/aiAnimalBattleAggressive.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

AnimalBattleAggressive::AnimalBattleAggressive(const InitArg& arg) : EnemyBattle(arg) {}

AnimalBattleAggressive::~AnimalBattleAggressive() = default;

bool AnimalBattleAggressive::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

inline void AnimalBattleAggressive::resetAttackTimers() {
    resetAttackIntervalTimer();
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mGlobalNoAtkTimer.rate = -1.0f;
}

void AnimalBattleAggressive::enter_(ksys::act::ai::InlineParamPack* params) {
    resetAttackTimers();
    mForceAttackTimer.reset(static_cast<f32>(*mForceAttackTimer_s));
    mCounterAttackTimer.reset(static_cast<f32>(*mCounterAttackTimer_s));

    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle))
        changeToAfterDamage();
    else if (isTargetInAttackAngle() && isReadyToAttack())
        changeToBattleAttack();
    else
        changeToBattlePrepare();
}

void AnimalBattleAggressive::leave_() {
    EnemyBattle::leave_();
}

void AnimalBattleAggressive::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mForceAttackTimer_s, "ForceAttackTimer");
    getStaticParam(&mCounterAttackTimer_s, "CounterAttackTimer");
    getStaticParam(&mForceAttackRange_s, "ForceAttackRange");
    getStaticParam(&mCounterAttackRange_s, "CounterAttackRange");
    getAITreeVariable(&mAnimalEnableCounterFlag_a, "AnimalEnableCounterFlag");
}

void AnimalBattleAggressive::changeToBattlePrepare() {
    mForceAttackTimer.reset(static_cast<f32>(*mForceAttackTimer_s));
    EnemyBattle::changeToBattlePrepare();
}

void AnimalBattleAggressive::changeToAfterDamage() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mGlobalNoAtkTimer.rate = 0.0f;
    mCounterAttackTimer.reset(static_cast<f32>(*mCounterAttackTimer_s) * 0.5f);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("ダメージ後", &params);
}

void AnimalBattleAggressive::changeToCounterAttack() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mGlobalNoAtkTimer.rate = 0.0f;
    mCounterAttackTimer.reset(static_cast<f32>(*mCounterAttackTimer_s));
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("カウンター攻撃", &params);
}

bool AnimalBattleAggressive::isTargetInAttackAngle() {
    return EnemyBattle::isTargetInAttackAngle() &&
           act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, getEnemyTargetPos(mActor),
                                                           nullptr, -1);
}

}  // namespace uking::ai

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyDefaultReaction::EnemyDefaultReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyDefaultReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyDefaultReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyDefaultReaction::beginReaction() {
    mFirstFrame = true;
    mReportGuardedAttack = false;
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsWigReaction);
}

void EnemyDefaultReaction::changeToJustGuard(ksys::act::ai::InlineParamPack*) {
    const u32 min = u32(*mJustGuardTimesMin_s);
    const u32 max = u32(*mJustGuardTimesMax_s);
    mJustGuardsRemaining = s32(min + sead::GlobalRandom::instance()->getU32(max - min + 1));
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsPlayerLargeAttackJustGuard);

    ksys::act::ai::InlineParamPack params;
    if (hasEnemyTarget(mActor))
        params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    else
        params.addVec3(sead::Vector3f::zero, "TargetPos", -1);
    changeChild("ジャストガード", &params);
}

bool EnemyDefaultReaction::handleDamageWithoutFlinch(s32 damage_type) {
    return false;
}

bool EnemyDefaultReaction::isDead() {
    return isCurrentChild("死亡");
}

void EnemyDefaultReaction::loadParams_() {
    getStaticParam(&mJustGuardTimesMin_s, "JustGuardTimesMin");
    getStaticParam(&mJustGuardTimesMax_s, "JustGuardTimesMax");
    getStaticParam(&mSmallDamageCancelTimes_s, "SmallDamageCancelTimes");
    getStaticParam(&mInComboSmallDamageNoCancel_s, "InComboSmallDamageNoCancel");
}

bool EnemyDefaultReaction::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai

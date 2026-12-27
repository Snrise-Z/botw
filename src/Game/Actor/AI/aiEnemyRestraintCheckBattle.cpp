#include "Game/Actor/AI/aiEnemyRestraintCheckBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

EnemyRestraintCheckBattle::EnemyRestraintCheckBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRestraintCheckBattle::~EnemyRestraintCheckBattle() = default;

void EnemyRestraintCheckBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    using ksys::act::ai::RootAiFlag2;
    if (!testRootAiFlag2(RootAiFlag2::InBattle) && !testRootAiFlag2(RootAiFlag2::Guarding) &&
        !testRootAiFlag2(RootAiFlag2::Reacting)) {
        mCheckInterval.reset(0.0f);
        mTimeInRangeRemaining.reset(0.0f);
    }

    if (shouldStartRestraint()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("牽制", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("戦闘", &pack);
    }
}

void EnemyRestraintCheckBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyRestraintCheckBattle::loadParams_() {
    getStaticParam(&mCheckInterval_s, "CheckInterval");
    getStaticParam(&mCheckRandTime_s, "CheckRandTime");
    getStaticParam(&mCheckDist_s, "CheckDist");
    getStaticParam(&mCheckVmin_s, "CheckVmin");
    getStaticParam(&mCheckVmax_s, "CheckVmax");
    getStaticParam(&mCheckAngle_s, "CheckAngle");
    getStaticParam(&mIsResetInterval_s, "IsResetInterval");
}

bool EnemyRestraintCheckBattle::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return isCurrentChild("戦闘") && getCurrentChild()->isFinished();
}

bool EnemyRestraintCheckBattle::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return isCurrentChild("戦闘") && getCurrentChild()->isFailed();
}

// NON_MATCHING: Clang reloads the target height after the horizontal distance check instead
// of keeping it in a second saved register across the square root.
bool EnemyRestraintCheckBattle::isTargetInRestraintRange() const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy || !uking::act::isEnemyInCombatStateMaybe(enemy, false))
        return false;

    const auto target = *getEnemyTargetPos(enemy);
    if (!uking::act::isPosInMtxFrontConeHorizontal(target, enemy->getMtx(), *mCheckAngle_s))
        return false;

    const auto pos = enemy->getMtx().getTranslation();
    if (sead::Mathf::sqrt(ksys::util::sqXZDistance(target, pos)) > *mCheckDist_s)
        return false;
    const f32 height = target.y - pos.y;
    if (height < *mCheckVmin_s || height > *mCheckVmax_s)
        return false;
    return true;
}

}  // namespace uking::ai

#include "Game/Actor/AI/aiEnemyFeintBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyFeintBattle::EnemyFeintBattle(const InitArg& arg) : EnemyBattle(arg) {}

EnemyFeintBattle::~EnemyFeintBattle() = default;

void EnemyFeintBattle::calc_() {
    auto* child = getCurrentChild();
    const bool isPrepareChildDone =
        (child->isFinished() || child->isFailed()) && isCurrentChild("戦闘準備");
    child = getCurrentChild();

    if (isPrepareChildDone) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild("フェイント", &pack);
        return;
    }

    if ((child->isFinished() || child->isFailed()) && isCurrentChild("フェイント")) {
        changeToBattleAttack();
        return;
    }

    child = getCurrentChild();
    const bool isAttackChildDone =
        (child->isFinished() || child->isFailed()) && isCurrentChild("戦闘攻撃") && *mIsAttackEnd_s;
    child = getCurrentChild();

    if (isAttackChildDone) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (child->isChangeable() && isCurrentChild("戦闘準備")) {
        if (sead::IsDerivedFrom<uking::act::CombatActor>(mActor) && canAttack()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
            changeChild("フェイント", &pack);
        }
        return;
    }

    EnemyBattle::calc_();
}

bool EnemyFeintBattle::isFinished() const {
    if (*mIsAttackEnd_s) {
        auto* child = getCurrentChild();
        if (child->isFinished() && isCurrentChild("戦闘攻撃"))
            return true;
    }

    return ActionBase::isFinished();
}

bool EnemyFeintBattle::isFailed() const {
    if (*mIsAttackEnd_s) {
        auto* child = getCurrentChild();
        if (child->isFailed() && isCurrentChild("戦闘攻撃"))
            return true;
    }

    return ActionBase::isFailed();
}

void EnemyFeintBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mIsAttackEnd_s, "IsAttackEnd");
}

}  // namespace uking::ai

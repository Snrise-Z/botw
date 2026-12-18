#include "Game/Actor/AI/aiIceEnemyFeintBattle.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

IceEnemyFeintBattle::IceEnemyFeintBattle(const InitArg& arg) : EnemyFeintBattle(arg) {}

IceEnemyFeintBattle::~IceEnemyFeintBattle() = default;

namespace {

/// Returns the chemical element state of the actor referenced by @a link, or 0 if there is no
/// such actor.
s32 getTargetElementState(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (!accessor.hasProc())
        return 0;
    return accessor.getChemicalElementState(-1);
}

}  // namespace

void IceEnemyFeintBattle::calc_() {
    auto* child = getCurrentChild();
    const bool isFollowAttackDone =
        (child->isFinished() || child->isFailed()) && isCurrentChild("追撃ち攻撃");
    child = getCurrentChild();

    if (isFollowAttackDone) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        resetAttackIntervalTimer();
        changeToBattlePrepare();
        return;
    }

    // The follow-up attack is only possible when the target's chemical element is in state 1.
    if (child->isChangeable() && isCurrentChild("戦闘準備")) {
        if (auto* link = getEnemyTargetLink(mActor)) {
            if (getTargetElementState(link) == 1 && tryStartGlobalNoAtkTime()) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
                changeChild("追撃ち攻撃", &pack);
                return;
            }
        }
    }

    EnemyFeintBattle::calc_();
}

void IceEnemyFeintBattle::loadParams_() {
    EnemyFeintBattle::loadParams_();
}

}  // namespace uking::ai

#include "Game/Actor/AI/aiForestGiantStoneShootBattle.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "math/seadVector.h"

namespace uking::ai {

ForestGiantStoneShootBattle::ForestGiantStoneShootBattle(const InitArg& arg)
    : StoneShootEnemyBattle(arg) {}

ForestGiantStoneShootBattle::~ForestGiantStoneShootBattle() {
    ;
}

bool ForestGiantStoneShootBattle::init_(sead::Heap* heap) {
    return StoneShootEnemyBattle::init_(heap);
}

void ForestGiantStoneShootBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    StoneShootEnemyBattle::enter_(params);
}

// NON_MATCHING: pure codegen difference. The temporary SafeString built for the isCurrentChild
// calls writes its two words with a single paired store instead of two separate stores, and the
// components of the target position are loaded in a different order. The behaviour is identical.
void ForestGiantStoneShootBattle::calc_() {
    if (isCurrentChild("戦闘準備")) {
        if (getCurrentChild()->isChangeable()) {
            const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
            const sead::Vector3f target_pos = *getEnemyTargetPos(mActor);
            const f32 distance = (actor_pos - target_pos).length();
            if (distance <= *mForceAttackArea_s) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
                changeChild("近接攻撃", &pack);
                return;
            }
        }
    }

    if (isCurrentChild("近接攻撃")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            if (getCurrentChild()->isFailed()) {
                setFailed();
                return;
            }
            resetAttackIntervalTimer();
            changeToBattlePrepare();
            return;
        }
    }

    StoneShootEnemyBattle::calc_();
}

void ForestGiantStoneShootBattle::requestCreateShootActor(ksys::act::BaseProcHandle* handle,
                                                          ksys::act::InstParamPack* pack) {
    const f32 chance = sead::GlobalRandom::instance()->getF32() * 100.0f;
    if (chance < static_cast<f32>(*mShootItemRate1_s))
        ksys::act::ActorCreator::instance()->requestCreateActor(
            mShootItemName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            handle, pack, nullptr, 1);
    else
        ksys::act::ActorCreator::instance()->requestCreateActor(
            mShootItemName2_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            handle, pack, nullptr, 1);
}

bool ForestGiantStoneShootBattle::isReadyToAttack() {
    return true;
}

void ForestGiantStoneShootBattle::leave_() {
    StoneShootEnemyBattle::leave_();
}

void ForestGiantStoneShootBattle::loadParams_() {
    StoneShootEnemyBattle::loadParams_();
    getStaticParam(&mShootItemRate1_s, "ShootItemRate1");
    getStaticParam(&mForceAttackArea_s, "ForceAttackArea");
    getStaticParam(&mShootItemName2_s, "ShootItemName2");
}

}  // namespace uking::ai

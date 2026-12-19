#include "Game/Actor/AI/aiInvincibleHiddenOctarock.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

InvincibleHiddenOctarock::InvincibleHiddenOctarock(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InvincibleHiddenOctarock::~InvincibleHiddenOctarock() = default;

bool InvincibleHiddenOctarock::init_(sead::Heap* heap) {
    return true;
}

void InvincibleHiddenOctarock::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* damage_mgr = mActor->getDamageMgr();
    if (damage_mgr)
        damage_mgr->addDamageCallback(4, &mDamageCallback);
    changeChild("待機", params);
}

void InvincibleHiddenOctarock::calc_() {
    auto* child = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild());
    if (uking::act::hasSensorAttackOfType(mActor) ||
        (child && uking::act::hasSensorAttackOfType(child))) {
        changeChild("リアクション", nullptr);
        return;
    }

    auto* current = getCurrentChild();
    if (current->isFinished() || current->isFailed()) {
        if (isCurrentChild("待機"))
            setFinished();
        else
            changeChild("待機", nullptr);
    } else {
        // The original also queries the child's changeable state and ignores the result.
        current->isChangeable();
    }
}

void InvincibleHiddenOctarock::leave_() {
    auto* damage_mgr = mActor->getDamageMgr();
    if (damage_mgr)
        damage_mgr->removeDamageCallback(&mDamageCallback);
}

void InvincibleHiddenOctarock::loadParams_() {}

}  // namespace uking::ai

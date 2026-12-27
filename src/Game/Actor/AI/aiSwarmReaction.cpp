#include "Game/Actor/AI/aiSwarmReaction.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actSwarm.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

SwarmReaction::SwarmReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwarmReaction::~SwarmReaction() = default;

bool SwarmReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwarmReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm) {
        setFailed();
        return;
    }

    swarm->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsWigReaction);
    mJustEntered = true;
    *mActor->getLife() = mActor->getMaxHp();
    changeToDamageReaction();
}

void SwarmReaction::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mJustEntered) {
        mJustEntered = false;
    } else if (isDamaged()) {
        *mActor->getLife() = mActor->getMaxHp();
        changeToDamageReaction();
    }

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("死亡") || isCurrentChild("ビタロック")) {
        if (auto* info = mActor->getDieInfo()) {
            info->mIsDeathStarted = true;
            info->mState = 0;
        }
        mActor->deleteEx(ksys::act::Actor::DeleteType::FadeOut,
                         ksys::act::BaseProc::DeleteReason::Normal);
        return;
    }

    // The swarm measures damage in released units rather than the actor's current life.
    auto* swarm = static_cast<act::Swarm*>(mActor);
    if (swarm->mNumActiveUnits == 0) {
        swarm->deleteAndEmit(ksys::act::BaseProc::DeleteReason::InitFailed);
    } else if (swarm->mUnits.size() - swarm->mNumActiveUnits >= swarm->getMaxHp()) {
        changeToDeath();
    } else {
        setRootAiFlag(static_cast<ksys::act::ai::RootAiFlag>(0));
        setFinished();
    }
}

void SwarmReaction::leave_() {
    *mActor->getLife() = mActor->getMaxHp();
    // Like BeeSwarmReaction, the swarm sets this flag on both entry and exit.
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsWigReaction);
}

void SwarmReaction::loadParams_() {}

void SwarmReaction::changeToDeath() {
    changeChild("死亡");
}

bool SwarmReaction::isDamaged() {
    auto* damage_mgr = act::getDamageMgrDerived(mActor);
    if (damage_mgr && damage_mgr->getDamageType() != -1)
        return true;
    return false;
}

// NON_MATCHING: The compiler checks for disappearance before fire rather than grouping all three
// elemental damage types. It places the shared changeChild call after the Stasis case instead of
// the normal damage case. The selected children and the order of calls are unchanged.
void SwarmReaction::changeToDamageReaction() {
    auto* swarm = static_cast<act::Swarm*>(mActor);
    if (swarm->mNumActiveUnits == 0) {
        swarm->deleteAndEmit(ksys::act::BaseProc::DeleteReason::InitFailed);
        return;
    }

    if (swarm->mIsStasised) {
        changeChild("ビタロック");
        return;
    }

    if (auto* damage_mgr = act::getDamageMgrDerived(mActor)) {
        switch (damage_mgr->getDamageType()) {
        case 3:     // Freeze
        case 4:     // Electric
        case 0x12:  // Fire
            changeChild("ケミカルダメージ");
            return;
        case 0x22:
            changeChild("消滅");
            return;
        }

        switch (damage_mgr->getReactionType()) {
        case 3:
            changeChild("矢ダメージ");
            return;
        case 4:
            changeChild("範囲ダメージ");
            return;
        }
    }
    changeChild("通常ダメージ");
}

}  // namespace uking::ai

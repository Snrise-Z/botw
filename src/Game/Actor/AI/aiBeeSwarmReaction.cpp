#include "Game/Actor/AI/aiBeeSwarmReaction.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

BeeSwarmReaction::BeeSwarmReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BeeSwarmReaction::~BeeSwarmReaction() = default;

bool BeeSwarmReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BeeSwarmReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm) {
        setFailed();
        return;
    }

    swarm->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsWigReaction);
    mJustEntered = true;
    *mActor->getLife() = mActor->getMaxHp();
    changeToDamageReactionChild();
}

inline void BeeSwarmReaction::disableCollisionAndAttention() {
    act::Swarm::removeTargetBodiesFromWorld(mActor);
    act::disableAttClientsAndTgtBodyContact(mActor);
}

static act::SwarmUnitBase* findNearestActiveUnit(act::Swarm* swarm, const sead::Vector3f& pos) {
    act::SwarmUnitBase* closest = nullptr;
    f32 min_dist_sq = sead::Mathf::infinity();
    const s32 num_units = swarm->mUnits.size();
    for (s32 i = 0; i < num_units; ++i) {
        auto* unit = swarm->mUnits[i];
        if (!unit || unit->isReleased())
            continue;

        const f32 dist_sq = (pos - unit->mLocalMtx.getTranslation()).squaredLength();
        if (dist_sq < min_dist_sq) {
            closest = unit;
            min_dist_sq = dist_sq;
        }
    }
    return closest;
}

// NON_MATCHING: The nearest-unit search loads the hit position before the unit buffer pointer
// instead of after it. The iteration order and strict distance comparison are unchanged.
void BeeSwarmReaction::changeToDamageReactionChild() {
    if (hasChemicalContact()) {
        disableCollisionAndAttention();
        changeChild("ケミカル接触");
        return;
    }

    auto* swarm = static_cast<act::Swarm*>(mActor);
    auto* damage_mgr = act::getDamageMgrDerived(swarm);
    if (damage_mgr) {
        const s32 count = act::getDamageRateForAttackType(swarm, damage_mgr->getReactionType());
        sead::Vector3f pos;
        if (!damage_mgr->getPosition(&pos))
            swarm->getMtx().getTranslation(pos);

        for (s32 i = 0; i < count; ++i) {
            auto* unit = findNearestActiveUnit(swarm, pos);
            if (!unit)
                break;
            unit->release();
        }
    }

    if (swarm->mNumActiveUnits == 0) {
        swarm->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        return;
    }
    if (swarm->mUnits.size() - swarm->mNumActiveUnits >= swarm->getMaxHp()) {
        disableCollisionAndAttention();
        changeChild("死亡");
        return;
    }

    if (damage_mgr) {
        const auto damage = damage_mgr->getDamageType();
        if (damage == 0x22) {
            changeChild("消滅");
            return;
        }
        if (damage == 0x1e || damage == 0x1f) {
            disableCollisionAndAttention();
            changeChild("死亡");
            return;
        }
        if (damage == 0x14) {
            disableCollisionAndAttention();
            changeChild("突風");
            return;
        }
        if (damage_mgr->getReactionType() == 4) {
            changeChild("範囲ダメージ");
            return;
        }
    }
    changeChild("通常ダメージ");
}

inline bool BeeSwarmReaction::isDamaged() {
    if (auto* chemical = mActor->getChemicalStuff()) {
        if ((chemical->mStatusFlags & 0x84) | (chemical->mVanishFlags & 2))
            return true;
    }
    auto* damage_mgr = act::getDamageMgrDerived(mActor);
    return damage_mgr && damage_mgr->getDamageType() != -1 && s32(damage_mgr->getDamage()) > 0 &&
           act::getDamageRateForAttackType(mActor, damage_mgr->getReactionType()) != 0;
}

// NON_MATCHING: Chemical exposes the status and vanish flags as two bytes. The compiler masks
// them separately rather than testing the same bits in one halfword.
void BeeSwarmReaction::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mJustEntered) {
        mJustEntered = false;
    } else if (isDamaged()) {
        *mActor->getLife() = mActor->getMaxHp();
        changeToDamageReactionChild();
    }

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("死亡")) {
        mActor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                         ksys::act::BaseProc::DeleteReason::Normal);
        return;
    }
    const bool vanished = isCurrentChild("消滅");
    auto* swarm = static_cast<act::Swarm*>(mActor);
    if (vanished || swarm->mNumActiveUnits == 0) {
        swarm->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    } else if (swarm->mUnits.size() - swarm->mNumActiveUnits >= swarm->getMaxHp()) {
        disableCollisionAndAttention();
        changeChild("死亡");
    } else {
        setRootAiFlag(static_cast<ksys::act::ai::RootAiFlag>(0));
        setFinished();
    }
}

void BeeSwarmReaction::leave_() {
    *mActor->getLife() = mActor->getMaxHp();
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsWigReaction);
}

void BeeSwarmReaction::loadParams_() {}

bool BeeSwarmReaction::hasChemicalContact() {
    if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
        if (actor->hasElementState(3) || actor->hasElementState(4) || actor->hasElementState(2))
            return true;
    }
    auto* damage_mgr = mActor->getDamageMgr();
    if (!damage_mgr)
        return false;

    const auto damage = damage_mgr->getDamageType();
    const auto reaction = damage_mgr->getReactionType();
    return damage == 3 || damage == 4 || damage == 0x12 || (reaction >= 9 && reaction <= 11);
}

}  // namespace uking::ai

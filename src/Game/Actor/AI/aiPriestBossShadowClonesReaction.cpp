#include "Game/Actor/AI/aiPriestBossShadowClonesReaction.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

PriestBossShadowClonesReaction::PriestBossShadowClonesReaction(const InitArg& arg)
    : EnemyDefaultReaction(arg) {}

PriestBossShadowClonesReaction::~PriestBossShadowClonesReaction() = default;

bool PriestBossShadowClonesReaction::init_(sead::Heap* heap) {
    return EnemyDefaultReaction::init_(heap);
}

void PriestBossShadowClonesReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyDefaultReaction::enter_(params);
    isInShockChildForDamage();
}

void PriestBossShadowClonesReaction::calc_() {
    EnemyDefaultReaction::calc_();
}

void PriestBossShadowClonesReaction::leave_() {
    EnemyDefaultReaction::leave_();
}

void PriestBossShadowClonesReaction::loadParams_() {
    EnemyDefaultReaction::loadParams_();
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

// NON_MATCHING: pure codegen difference. The compiler assigns the temporaries that hold the tested
// flag indices to stack slots of its own choosing instead of reusing the slot of the child name
// temporary, so the loads and stores of those temporaries use different frame offsets. Every call,
// branch and stored value is identical.
void PriestBossShadowClonesReaction::isInShockChildForDamage() {
    mIsInShockChildForDamage = false;

    auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
        *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
    if (!unit)
        return;

    using Flag = uking::act::PriestBossMetaAIUnit::Flag;
    if (!unit->mFlags.isOnBit(Flag(Flag::IsSyncMode)))
        return;

    const s32 entry_index = unit->findEntryIndexByActor(mActor);
    if (unit->getEntrySearchSlotState(entry_index) != 4)
        return;

    if (!isCurrentChild("ショック") && !isCurrentChild("超ショック"))
        return;

    // Only the player's electricity damage can put the clone into the reaction that this flag
    // reports.
    auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
    if (!damage_mgr)
        return;

    if (damage_mgr->getDamageType() != 7 && damage_mgr->getDamageType() != 8)
        return;

    if (!ksys::act::isPlayerProfile(damage_mgr->getAttacker()))
        return;

    // Bit 15 of the unit's flags is set by
    // PriestBossMetaAIRoot::notifyUnitAndEntriesOnPlayerValueChange from a player state.
    mIsInShockChildForDamage = unit->mFlags.isOnBit(Flag(15));
}

bool PriestBossShadowClonesReaction::handleDamageInCurrentState(
    uking::act::DamageManagerBase* damage_mgr, s32 damage_type) {
    if (!EnemyDefaultReaction::handleDamageInCurrentState(damage_mgr, damage_type))
        return false;

    isInShockChildForDamage();
    return true;
}

}  // namespace uking::ai

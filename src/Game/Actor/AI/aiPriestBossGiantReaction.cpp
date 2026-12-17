#include "Game/Actor/AI/aiPriestBossGiantReaction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

PriestBossGiantReaction::PriestBossGiantReaction(const InitArg& arg) : EnemyDefaultReaction(arg) {}

PriestBossGiantReaction::~PriestBossGiantReaction() = default;

bool PriestBossGiantReaction::init_(sead::Heap* heap) {
    return EnemyDefaultReaction::init_(heap);
}

void PriestBossGiantReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyDefaultReaction::enter_(params);
    *mPriestBossUrbosasFuryEShock_a = false;
}

void PriestBossGiantReaction::leave_() {
    EnemyDefaultReaction::leave_();

    if (mEffect.isValid())
        mEffect.fadeXLink();
}

void PriestBossGiantReaction::loadParams_() {
    EnemyDefaultReaction::loadParams_();
    getAITreeVariable(&mPriestBossUrbosasFuryEShock_a, "PriestBossUrbosasFuryEShock");
}

void PriestBossGiantReaction::calc_() {
    EnemyDefaultReaction::calc_();

    // The damage manager only reports the attack that is being processed for a single frame, so
    // the shock flag is latched as soon as Urbosa's Fury damage shows up.
    if (!mIsUrbosasFuryShock) {
        if (auto* damage_mgr =
                sead::DynamicCast<uking::act::DamageManagerBase>(mActor->getDamageMgr())) {
            if (static_cast<s32>(damage_mgr->getDamage()) >= 1 &&
                damage_mgr->checkDamageFlags(0x16))
                mIsUrbosasFuryShock = true;
        }
    }

    if (mIsUrbosasFuryShock && *mPriestBossUrbosasFuryEShock_a) {
        if (!mEffect.isValid()) {
            ksys::xlink::xlinkSearchAndEmit(mActor, "ElectricShock", ksys::xlink::SearchType::Both,
                                            &mEffect);
        }
    } else if (mEffect.isValid()) {
        mEffect.fadeXLink();
    }
}

bool PriestBossGiantReaction::handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                                         s32 damage_type) {
    return false;
}

void PriestBossGiantReaction::changeToDamageReaction(uking::act::DamageManagerBase* damage_mgr,
                                                     s32 damage_type, bool is_silent_kill,
                                                     ksys::act::ai::InlineParamPack* params) {
    if (damage_mgr->checkDamageFlags(0x16)) {
        mIsUrbosasFuryShock = true;
        changeChild("ウルボザの怒り", params);
    } else {
        mIsUrbosasFuryShock = false;
        EnemyDefaultReaction::changeToDamageReaction(damage_mgr, damage_type, is_silent_kill,
                                                     params);
    }
}

}  // namespace uking::ai

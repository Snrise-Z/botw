#include "Game/Actor/AI/aiPriestBossNormalReaction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "Game/Actor/actRagdollHelper.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The compiler emits the zero-initialisation of the
// ElectricShock effect member as four separate 8- and 4-byte stores instead of the original's two
// 16-byte stores, which makes the constructor four bytes larger; the same member initialisers and
// the same values are stored in both.
PriestBossNormalReaction::PriestBossNormalReaction(const InitArg& arg)
    : EnemyDefaultReaction(arg) {}

PriestBossNormalReaction::~PriestBossNormalReaction() = default;

bool PriestBossNormalReaction::init_(sead::Heap* heap) {
    return EnemyDefaultReaction::init_(heap);
}

void PriestBossNormalReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyDefaultReaction::enter_(params);

    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->addDamageCallback(0, &mDamageCallback);

    mIsQuickRecoverEnabled = false;
    *mPriestBossUrbosasFuryEShock_a = false;
}

void PriestBossNormalReaction::leave_() {
    EnemyDefaultReaction::leave_();

    if (mEffect.isValid())
        mEffect.fadeXLink();

    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->removeDamageCallback(&mDamageCallback);
}

void PriestBossNormalReaction::loadParams_() {
    EnemyDefaultReaction::loadParams_();
    getStaticParam(&mIsUseQuickRecover_s, "IsUseQuickRecover");
    getAITreeVariable(&mPriestBossUrbosasFuryEShock_a, "PriestBossUrbosasFuryEShock");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

// NON_MATCHING: pure codegen difference. The compiler assigns the temporary that holds the tested
// flag index (16) to a different stack slot, so the load and store of that temporary use a frame
// offset relative to the frame pointer instead of the stack pointer. Every call, branch and stored
// value is identical.
void PriestBossNormalReaction::calc_() {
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

    // Bit 16 of the boss unit's shared flags allows the boss to quick recover; the phase AIs set
    // it while the boss should be able to get back up.
    using Flag = uking::act::PriestBossMetaAIUnit::Flag;
    if (sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
            *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a))) {
        if (sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
                *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a))
                ->mFlags.isOnBit(Flag(16)))
            mIsQuickRecoverEnabled = true;
    }

    if (!*mIsUseQuickRecover_s || !mIsQuickRecoverEnabled)
        return;

    if (!isCurrentChild("小ダメージ") && !isCurrentChild("ふっとび"))
        return;

    auto* dynamic_actor = sead::DynamicCast<uking::act::DynamicActor>(mActor);
    auto* ragdoll_helper = dynamic_actor->mRagdollHelper;

    if (uking::act::isFullRagdollActive(ragdoll_helper)) {
        // The boss can only get up once its ragdoll has settled.
        if (!uking::act::isRagdollAtRest(ragdoll_helper))
            return;

        mIsQuickRecoverEnabled = false;
        ksys::act::ai::InlineParamPack params;
        params.addBool(true, "IsFromRagdoll", -1);
        changeChild("クイック復帰", &params);
    } else if (mActor->getASList()->getCurrentASName(0, 0) == "LargeDamageLoop") {
        mIsQuickRecoverEnabled = false;
        ksys::act::ai::InlineParamPack params;
        params.addBool(false, "IsFromRagdoll", -1);
        changeChild("クイック復帰", &params);
    }
}

bool PriestBossNormalReaction::handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                                          s32 damage_type) {
    return false;
}

void PriestBossNormalReaction::changeToDamageReaction(uking::act::DamageManagerBase* damage_mgr,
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

bool PriestBossNormalReaction::shouldDie() {
    return false;
}

}  // namespace uking::ai

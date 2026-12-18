#include "Game/Actor/AI/aiPreyReaction.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

PreyReaction::PreyReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mJustEntered = true;
}

PreyReaction::~PreyReaction() = default;

bool PreyReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PreyReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    startReactionMaybe();
    mJustEntered = true;
}

bool PreyReaction::isFinished() const {
    auto* child = getCurrentChild();
    bool finished = false;
    if (child->isFinished() || child->isFailed())
        finished = true;
    return finished;
}

// NON_MATCHING: pure codegen differences. The compiler assigns the temporaries and members to
// different registers, lays out the branches of the freeze/death condition with the opposite
// polarity, and evaluates the life pointer with a different instruction order. Every call, branch
// target and stored value is identical.
void PreyReaction::calc_() {
    // While one of the reaction states is active, tell the root AI that the actor is reacting.
    if (isCurrentChild("ダメージ") || isCurrentChild("炎上") || isCurrentChild("凍結") ||
        isCurrentChild("痺れ")) {
        setRootAiFlag(static_cast<ksys::act::ai::RootAiFlag>(0));
    }

    if (mJustEntered) {
        mJustEntered = false;
        return;
    }

    auto* actor = mActor;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor);
    auto* damage_mgr = uking::act::getDamageMgrDerived(actor);
    if (!enemy || !damage_mgr)
        return;

    const s32 damage_type = damage_mgr->getDamageType();

    // Damage types that always map to a fixed reaction.
    if (damage_type == 0x22 && !isCurrentChild("消滅")) {
        if (auto* life = mActor->getLife())
            *life = 0;
        changeChild("消滅");
        return;
    }

    if (damage_type == 0x21) {
        if (!isCurrentChild("溶岩"))
            changeChild("溶岩");
        return;
    }

    // Status effects take priority over the damage-based reactions.
    if (enemy->hasElementState(10)) {
        if (!isCurrentChild("溶岩"))
            changeChild("溶岩");
        return;
    }

    if (enemy->hasElementState(11)) {
        if (!isCurrentChild("怨念"))
            changeChild("怨念");
        return;
    }

    // An actor that is still alive keeps its current reaction child.
    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Alive))
        return;

    // Death damage and actors without life play the death reaction; everything else can still
    // freeze or become paralysed.
    auto* life = mActor->getLife();
    if (static_cast<u32>(damage_type - 0x1d) < 5 || (life && *life < 1)) {
        if (auto* life2 = mActor->getLife())
            *life2 = 0;
        changeChild("死亡");
        return;
    }

    if (isCurrentChild("凍結")) {
        if (damage_type != 0x17)
            return;
        changeChild("ダメージ");
        return;
    }

    if (isCurrentChild("痺れ")) {
        if (!enemy->hasElementState(3))
            return;

        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsEnableThrowOffAttack", -1);
        changeChild("凍結", &pack);
        return;
    }

    if (!changeToDamageReaction())
        mJustEntered = false;
}

void PreyReaction::startReactionMaybe() {
    if (changeToDamageReaction())
        return;

    // Nothing matched: log the actor and fall back to the generic damage reaction. The damage
    // manager getters are still called even though their results are unused.
    if (auto* damage_mgr = uking::act::getDamageMgrDerived(mActor)) {
        damage_mgr->getReactionType();
        damage_mgr->getDamageType();
    }

    sead::FixedSafeString<128> msg;
    msg.format("%s：分岐条件が設定されていないリアクションです。", mActor->getName().cstr());
    setFailed();
    changeChild("ダメージ");
}

// NON_MATCHING: pure codegen differences. The compiler lays out the branches of the freeze/death
// condition with the opposite polarity, reads the counter-state flag with a different load width,
// and schedules the final damage-child check before the generic damage-type comparisons instead of
// after them. Every call, branch target and stored value is identical.
bool PreyReaction::changeToDamageReaction() {
    auto* actor = mActor;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor);
    auto* damage_mgr = static_cast<uking::act::DamageMgr*>(uking::act::getDamageMgrDerived(actor));
    if (!enemy || !damage_mgr) {
        setFailed();
        return false;
    }

    const s32 damage_type = damage_mgr->getDamageType();

    // Damage types that always map to a fixed reaction.
    switch (damage_type) {
    case 0x22:
        if (auto* life = mActor->getLife())
            *life = 0;
        changeChild("消滅");
        return true;
    case 0x21:
        changeChild("溶岩");
        return true;
    default:
        break;
    }

    if (enemy->hasElementState(10)) {
        changeChild("溶岩");
        return true;
    }

    if (enemy->hasElementState(11)) {
        changeChild("怨念");
        return true;
    }

    auto* life = mActor->getLife();
    if (static_cast<u32>(damage_type - 0x1d) < 5 || (life && *life < 1)) {
        if (auto* life2 = mActor->getLife())
            *life2 = 0;
        changeChild("死亡");
        return true;
    }

    if (enemy->hasElementState(3)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsEnableThrowOffAttack", -1);
        changeChild("凍結", &pack);
        return true;
    }

    if (enemy->hasElementState(4)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsEnableThrowOffAttack", -1);
        changeChild("痺れ", &pack);
        return true;
    }

    // The enemy's faint reaction can also be forced by the interest target flags.
    if (!isCurrentChild("気絶") && enemy->mInterestTargetFlags.isOnBit(3)) {
        changeChild("気絶");
        return true;
    }

    if (damage_type == 0x12) {
        changeChild("炎上");
        return true;
    }

    if (static_cast<u32>(damage_type - 0xf) > 0xb && !damage_mgr->isCounterState())
        return false;

    if (damage_type == 0x10 || isCurrentChild("ダメージ") || damage_type == 0x13)
        return false;

    changeChild("ダメージ");
    return true;
}

void PreyReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PreyReaction::loadParams_() {}

}  // namespace uking::ai

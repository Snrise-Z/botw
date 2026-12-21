#include "Game/Actor/AI/aiGuardianMiniFinalBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBoneControlSpine.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardianMini.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

/// Sent by the line beam when it hits the player. The final battle counts the hits.
constexpr u32 cLineBeamHitMessageType = 0x08000043;

}  // namespace

GuardianMiniFinalBattle::GuardianMiniFinalBattle(const InitArg& arg)
    : EnemyBattle(arg), mDamageCallbackA(this), mDamageCallbackB(this) {}

GuardianMiniFinalBattle::~GuardianMiniFinalBattle() = default;

void GuardianMiniFinalBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsPreAttackMove_s)
        changeToBattleSignMoveChild();
    else
        changeToBattleOmenStart();
}

void GuardianMiniFinalBattle::leave_() {
    removeDamageCallbackTiming(mActor, &mDamageCallbackA);
    removeDamageCallbackTiming(mActor, &mDamageCallbackB);
    EnemyBattle::leave_();
}

void GuardianMiniFinalBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mAttackHitNum_s, "AttackHitNum");
    getStaticParam(&mIsPreAttackMove_s, "IsPreAttackMove");
    getStaticParam(&mRotNeckRate_s, "RotNeckRate");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

void GuardianMiniFinalBattle::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘予兆開始")) {
        playFinalModeColorAS();
        changeChild("戦闘予兆点滅", nullptr);
        EnemyBattle::calc_();
        return;
    }

    child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘予兆移動")) {
        changeToBattleOmenStart();
        return;
    }

    child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘開始")) {
        changeToBattleAttack();
        return;
    }

    child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘攻撃")) {
        changeToBattleAttack();
        return;
    }

    child = getCurrentChild();
    if (child->isChangeable() && isCurrentChild("戦闘予兆点滅")) {
        auto* as_list = mActor->getASList();
        if (as_list && as_list->getCurrentASName(0, 1) != "FlashShader" &&
            as_list->isASFinished(0, 2)) {
            changeChild("戦闘開始", nullptr);
            return;
        }
        EnemyBattle::calc_();
        return;
    }

    child = getCurrentChild();
    if (child->isChangeable() && isCurrentChild("戦闘攻撃") &&
        mAttackHitCount >= *mAttackHitNum_s) {
        changeToBattleAttack();
        return;
    }

    EnemyBattle::calc_();
}

bool GuardianMiniFinalBattle::isChangeable() const {
    return false;
}

void GuardianMiniFinalBattle::changeToBattleAttack() {
    mIsBattleAttackStarted = true;
    resetArmPartialAnims();

    mActor->getDamageMgr();
    addDamageCallback(mActor, 4, &mDamageCallbackA);
    mActor->getDamageMgr();
    addDamageCallback(mActor, 5, &mDamageCallbackB);
    mAttackHitCount = 0;

    if (auto* spine = getActorBoneControlSpine(mActor)) {
        spine->setSpineRotRateUD(mRotNeckRate_s);
        spine->setSpineRetRotRateUD(mRotNeckRate_s);
    }

    EnemyBattle::changeToBattleAttack();
}

bool GuardianMiniFinalBattle::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cLineBeamHitMessageType)
        ++mAttackHitCount;
    return false;
}

void GuardianMiniFinalBattle::changeToBattleSignMoveChild() {
    mActor->getHomePos(&mHomePos);
    mHomePos.y = mActor->getMtx()(1, 3);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘予兆移動", &params);
}

void GuardianMiniFinalBattle::changeToBattleOmenStart() {
    resetArmPartialAnims();

    mActor->getDamageMgr();
    addDamageCallback(mActor, 4, &mDamageCallbackA);
    mActor->getDamageMgr();
    addDamageCallback(mActor, 5, &mDamageCallbackB);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘予兆開始", &params);
}

void GuardianMiniFinalBattle::resetArmPartialAnims() {
    auto* actor = mActor;
    if (!actor)
        return;

    if (!actor->getModel())
        return;

    if (!actor->getASList())
        return;

    actor->getASList()->resetSequence(*mASSlotRight_s, 0, true);
    actor->getASList()->resetSequence(*mASSlotLeft_s, 0, true);
    actor->getASList()->resetSequence(*mASSlotBack_s, 0, true);
    actor->getASList()->applyPartialAnmBoneTargets();
    actor->getASList()->applyBasePartialAnmBoneTargets(true);
}

void GuardianMiniFinalBattle::playFinalModeColorAS() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    as_list->startAnimationMaybe(-1.0f, -1.0f, "FlashShader", 0, 1, true);

    const auto* guardian_mini = mActor->getParam()->getRes().mGParamList->getGuardianMini();
    if (!guardian_mini)
        return;

    if (guardian_mini->mColorType.ref() != 0)
        as_list->startAnimationMaybe(-1.0f, -1.0f, "FinalModeGrudgeColor", 0, 2, true);
    else
        as_list->startAnimationMaybe(-1.0f, -1.0f, "FinalModeColor", 0, 2, true);
}

// NON_MATCHING: pure codegen difference. The compiler reuses the stack slot of the first child
// name temporary for the second one, which shrinks the frame by 16 bytes; the computed damage
// type and both isCurrentChild calls are identical.
void GuardianMiniFinalBattle::DamageCallbackA::call(u32* damage, s32* impulse, u32* min_damage,
                                                    u32* reaction_type, u32* damage_type,
                                                    u64 damage_info) {
    // -1 means the damage type was cleared, i.e. the hit is already being ignored.
    if (*damage_type == static_cast<u32>(-1))
        return;

    u32 type;
    if (!mOwner)
        type = 2;
    else if (mOwner->isCurrentChild("戦闘予兆点滅"))
        type = 1;
    else
        type = mOwner->isCurrentChild("戦闘攻撃") ? 1 : 2;

    *damage_type = type;
}

// NON_MATCHING: pure codegen difference. The compiler reuses the stack slot of the first child
// name temporary for the second one, which shrinks the frame by 16 bytes; the cleared minimum
// damage, the computed damage type and both isCurrentChild calls are identical.
void GuardianMiniFinalBattle::DamageCallbackB::call(u32* damage, s32* impulse, u32* min_damage,
                                                    u32* reaction_type, u32* damage_type,
                                                    u64 damage_info) {
    if (*reaction_type - 9 > 2)
        return;

    *min_damage = 0;

    u32 type;
    if (!mOwner)
        type = 2;
    else if (mOwner->isCurrentChild("戦闘予兆点滅"))
        type = 1;
    else
        type = mOwner->isCurrentChild("戦闘攻撃") ? 1 : 2;

    *damage_type = type;
}

}  // namespace uking::ai

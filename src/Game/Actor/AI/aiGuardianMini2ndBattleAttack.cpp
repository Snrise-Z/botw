#include "Game/Actor/AI/aiGuardianMini2ndBattleAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

GuardianMini2ndBattleAttack::GuardianMini2ndBattleAttack(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mDamageCallbackA(this), mDamageCallbackB(this) {}

GuardianMini2ndBattleAttack::~GuardianMini2ndBattleAttack() {
    if (mAscendingCurrentLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mAscendingCurrentLink, &accessor);
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        mAscendingCurrentLink.reset();
    }
}

bool GuardianMini2ndBattleAttack::init_(sead::Heap* heap) {
    createLinkedActor();
    return true;
}

void GuardianMini2ndBattleAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(0.0f);
    setupDamageCallbacksAndChangeToBattleSignChild();
}

void GuardianMini2ndBattleAttack::leave_() {
    removeDamageCallbackTiming(mActor, &mDamageCallbackA);

    if (auto* actor = mActor) {
        removeDamageCallbackTiming(actor, &mDamageCallbackB);

        if (auto* chemical = actor->getChemicalStuff()) {
            chemical->setElementActiveMaybe(false);
            chemical->setImmune(false);
            chemical->setElementEnergyDisabled(false);
        }
    }

    if (mAscendingCurrentLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mAscendingCurrentLink, &accessor);
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }
}

void GuardianMini2ndBattleAttack::calc_() {
    if (isCurrentChild("戦闘予兆")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            changeChild("戦闘予兆終了", nullptr);
        return;
    }

    if (isCurrentChild("戦闘予兆終了")) {
        const f32 angle_lr = getBoneControlTotalOffsetAngleLRMaybe(mActor);
        setBoneControlLookAnglesMaybe(mActor, angle_lr, 0.0f);

        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return;

        mTimer.reset(static_cast<f32>(*mAscendingCurrentTime_s));
        changeChild("戦闘攻撃", nullptr);
        return;
    }

    if (isCurrentChild("戦闘攻撃")) {
        // Once the attack timer has run out, move the linked actor to this actor's transform.
        if (!(mTimer.value <= sead::Mathf::epsilon())) {
            mTimer.update();
            if (mTimer.value <= sead::Mathf::epsilon() && mAscendingCurrentLink.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mAscendingCurrentLink, &accessor);
                accessor.setProperties(mActor->getMtx(), nullptr, nullptr, nullptr, false, 0, -1);
            }
        }

        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return;

        if (mAscendingCurrentLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mAscendingCurrentLink, &accessor);
            accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
        changeChild("戦闘攻撃終了", nullptr);
        return;
    }

    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘攻撃終了"))
        setFinished();
}

void GuardianMini2ndBattleAttack::loadParams_() {
    getStaticParam(&mAscendingCurrentName_s, "AscendingCurrentName");
    getStaticParam(&mAscendingCurrentTime_s, "AscendingCurrentTime");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

void GuardianMini2ndBattleAttack::createLinkedActor() {
    if (mAscendingCurrentName_s.isEmpty())
        return;

    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        mAscendingCurrentName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        nullptr, true, false);

    if (auto* proc = sead::DynamicCast<ksys::act::BaseProc>(actor))
        mAscendingCurrentLink.acquire(proc, false);
}

void GuardianMini2ndBattleAttack::setupDamageCallbacksAndChangeToBattleSignChild() {
    // The damage manager is looked up before each callback is registered, as in the original.
    mActor->getDamageMgr();
    addDamageCallback(mActor, 4, &mDamageCallbackA);

    if (auto* actor = mActor) {
        actor->getDamageMgr();
        addDamageCallback(actor, 5, &mDamageCallbackB);

        if (auto* chemical = actor->getChemicalStuff()) {
            chemical->setElementActiveMaybe(true);
            chemical->setImmune(true);
            chemical->setElementEnergyDisabled(true);
        }
    }

    mActor->getHomePos(&mHomePos);
    mHomePos.y = mActor->getMtx()(1, 3);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘予兆", &params);
}

}  // namespace uking::ai

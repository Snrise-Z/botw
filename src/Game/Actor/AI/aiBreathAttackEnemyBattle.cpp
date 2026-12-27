#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actEnemyAttackInterval.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::ai {

BreathAttackEnemyBattle::BreathAttackEnemyBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BreathAttackEnemyBattle::~BreathAttackEnemyBattle() = default;

bool BreathAttackEnemyBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BreathAttackEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsUpdateNoticeState_s) {
        // Clear the stale alert bit and mark the actor as fully aware.
        auto& flags = mActor->getActorFlags2();
        flags.reset(ksys::act::Actor::ActorFlag2::IsAlert);
        flags.set(ksys::act::Actor::ActorFlag2::IsAware);
    }

    createBreathActor();
    mBreathActorLink.reset();

    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::Guarding) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle))
        setRandomAttackInterval();

    changeToBattlePrepare();
}

void BreathAttackEnemyBattle::changeToBattlePrepare() {
    ksys::act::ai::InlineParamPack params;

    sead::Vector3f target_pos;
    getTargetActorPos(&target_pos);
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("戦闘準備", &params);
}

void BreathAttackEnemyBattle::changeToAttack() {
    prepareAttack();

    ksys::act::ai::InlineParamPack params;
    params.addPointer(&mBreathHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);

    sead::Vector3f target_pos = getTargetPos();
    params.addVec3(target_pos, "TargetPos", -1);

    auto* proc = mBreathHandle.getProc();
    mBreathActorLink.acquire(sead::DynamicCast<ksys::act::BaseProc>(proc), false);

    changeChild("戦闘攻撃", &params);
}

void BreathAttackEnemyBattle::calc_() {
    updateBreathActorCreation();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘準備")) {
            child = getCurrentChild();
            if (child->isFailed())
                setFailed();
            else if (canStartAttack())
                changeToAttack();
            return;
        }

        if (isCurrentChild("戦闘攻撃")) {
            child = getCurrentChild();
            if (child->isFailed()) {
                setFailed();
            } else if (*mIsEndAfterAttack_s) {
                setFinished();
            } else {
                setRandomAttackInterval();
                changeToBattlePrepare();
            }

            if (*mIsDeleteBreath_s) {
                auto* proc = mBreathActorLink.getProc(nullptr, nullptr);
                if (sead::DynamicCast<ksys::act::BaseProc>(proc))
                    proc->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            }
        }
        return;
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("戦闘準備")) {
        if (!mActor) {
            setFailed();
            return;
        }
        if (canStartAttack()) {
            changeToAttack();
            return;
        }
    }

    sead::Vector3f target_pos;
    getTargetActorPos(&target_pos);
    getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
}

void BreathAttackEnemyBattle::leave_() {
    mBreathHandle.deleteProc();

    if (*mIsDeleteBreath_s) {
        auto* proc = mBreathActorLink.getProc(nullptr, nullptr);
        if (sead::DynamicCast<ksys::act::BaseProc>(proc))
            proc->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

void BreathAttackEnemyBattle::getTargetActorPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&getTargetLink(), &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

void BreathAttackEnemyBattle::setRandomAttackInterval() {
    auto* enemy = static_cast<uking::act::Enemy*>(mActor);
    if (!enemy)
        return;

    enemy->mGlobalNoAtkTimer.reset(
        uking::act::getRandomAttackInterval(*mAttackIntervalIntensity_s, &enemy->mAttackInterval));
}

void BreathAttackEnemyBattle::setAttackInterval(s32 seconds) {
    if (seconds < 0)
        return;

    auto* enemy = static_cast<uking::act::Enemy*>(mActor);
    if (!enemy)
        return;

    enemy->mGlobalNoAtkTimer.reset(static_cast<f32>(seconds));
}

bool BreathAttackEnemyBattle::isNoAttackTimeOverMaybe() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    return enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon();
}

bool BreathAttackEnemyBattle::isTargetInAttackAngle() {
    sead::Vector3f target_pos;
    getTargetActorPos(&target_pos);

    if (!isNoAttackTimeOverMaybe())
        return false;

    return uking::act::isPosInMtxFrontConeHorizontal(target_pos, mActor->getMtx(), *mAttackAngle_s);
}

bool BreathAttackEnemyBattle::canStartAttack() {
    if (!isTargetInAttackAngle())
        return false;

    if (!mBreathHandle.isProcReady())
        return false;

    // A negative "global no attack time" always allows the attack.
    if (*mGlobalNoAtkTime_s >= 0 && ksys::act::isPlayerProfile(&getTargetLink())) {
        return uking::act::tryStartEnemyAttackPermitInterval(
            &uking::act::DamageInfoMgr::instance()->getEnemyNoticeLimitList(), mActor,
            *mGlobalNoAtkTime_s);
    }

    return true;
}

// NON_MATCHING: codegen only - the compiler writes the parameter object's vtable pointer twice
// instead of coalescing it, and register allocation/instruction scheduling differ; the object and
// logic are identical.
void BreathAttackEnemyBattle::createBreathActor() {
    uking::act::ActorInstParams params;
    auto* actor = mActor;
    params->addPosition(actor->getMtx().getTranslation());

    const s32 attack_power = static_cast<s32>(
        static_cast<f32>(actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref()) *
        *mAttackRatio_s);
    params->add(attack_power, "AttackPower");
    params->add(static_cast<f32>(*mEnlargeTime_s), "ScaleTime");
    params->add(actor->getParam()->getRes().mGParamList->getAttack()->mRange.ref(), "Range");
    ksys::act::ActorCreator::addScale(params, *mBreathSize_s);
    ksys::act::ActorCreator::setCreatePriorityState1(params, actor);

    ksys::act::ActorCreator::instance()->requestCreateActor(
        getBreathName()->cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mBreathHandle, &params, nullptr, 1);
}

void BreathAttackEnemyBattle::updateBreathActorCreation() {
    if (mBreathHandle.hasProcCreationFailed())
        mBreathHandle.deleteProcIfFailed();

    if (!mBreathHandle.isAllocatedOrFailed())
        createBreathActor();
}

bool BreathAttackEnemyBattle::isBreathActorReady() {
    return mBreathHandle.isProcReady();
}

ksys::act::BaseProcLink& BreathAttackEnemyBattle::getTargetLink() {
    auto* link = uking::ai::getEnemyTargetLink(mActor);
    if (!link)
        return ksys::act::getDummyBaseProcLink();
    return *link;
}

const sead::Vector3f& BreathAttackEnemyBattle::getTargetPos() {
    return *uking::ai::getEnemyTargetPos(mActor);
}

const sead::SafeString* BreathAttackEnemyBattle::getBreathName() {
    return &mBreathName_s;
}

void BreathAttackEnemyBattle::prepareAttack() {}

void BreathAttackEnemyBattle::loadParams_() {
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mGlobalNoAtkTime_s, "GlobalNoAtkTime");
    getStaticParam(&mIsEndAfterAttack_s, "IsEndAfterAttack");
    getStaticParam(&mIsDeleteBreath_s, "IsDeleteBreath");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
}

}  // namespace uking::ai

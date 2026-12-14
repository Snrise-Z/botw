#include "Game/Actor/AI/aiSandwormBattle.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The zero-initialisation stores of the static parameter
// pointers are emitted in a different order; the same bytes are written either way.
SandwormBattle::SandwormBattle(const InitArg& arg)
    : Ai(arg), mAttackIntervalTimer(mActor), mBattleFailTimer(mActor) {
    mAttackIntervalTimer.reset(0.0f, 0.0f);
    mBattleFailTimer.reset(0.0f, 0.0f);
}

SandwormBattle::~SandwormBattle() = default;

bool SandwormBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SandwormBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto& flags = mActor->getActorFlags2();
    flags.reset(ksys::act::Actor::ActorFlag2::IsAlert);
    flags.set(ksys::act::Actor::ActorFlag2::IsAware);

    changeToBattleAttackOrPrepare();
}

void SandwormBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SandwormBattle::loadParams_() {
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mAttackIntervalRand_s, "AttackIntervalRand");
    getStaticParam(&mBattleFailTimer_s, "BattleFailTimer");
}

void SandwormBattle::getTargetPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    auto* link = uking::ai::getEnemyTargetLink(mActor);
    if (!link)
        link = &ksys::act::getDummyBaseProcLink();
    ksys::act::acquireActor(link, &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

bool SandwormBattle::isTargetTakingLargeDamage() {
    ksys::act::ActorLinkConstDataAccess accessor;
    auto* link = uking::ai::getEnemyTargetLink(mActor);
    if (!link)
        link = &ksys::act::getDummyBaseProcLink();
    ksys::act::acquireActor(link, &accessor);
    return uking::act::PlayerBase::isLargeDamageActive(accessor);
}

bool SandwormBattle::isTargetInFrontAndReachable() {
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    if (!uking::act::isPosInMtxFrontConeHorizontal(target_pos, mActor->getMtx(), *mAttackAngle_s))
        return false;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    return uking::act::checkNavMeshLineOfSightFromPosToTargetSimple(mActor, actor_pos, target_pos,
                                                                    nullptr);
}

void SandwormBattle::changeToBattleAttack() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("戦闘攻撃", &pack);
}

void SandwormBattle::changeToBattlePrepare() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("戦闘準備", &pack);
}

void SandwormBattle::changeToBattleAttackOrPrepare() {
    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle)) {
        mAttackIntervalTimer.reset(
            *mAttackInterval_s + *mAttackIntervalRand_s * sead::GlobalRandom::instance()->getF32());
        mBattleFailTimer.reset(*mBattleFailTimer_s);
        changeToBattlePrepare();
        return;
    }

    if (mAttackIntervalTimer.getValue() <= sead::Mathf::epsilon() && !isTargetTakingLargeDamage() &&
        isTargetInFrontAndReachable()) {
        changeToBattleAttack();
        return;
    }

    mBattleFailTimer.reset(*mBattleFailTimer_s);
    changeToBattlePrepare();
}

// NON_MATCHING: pure codegen difference. The temporary SafeString built for the
// isCurrentChild("戦闘準備") call in the changeable-child branch is kept in a different stack slot;
// every instruction, branch and value is otherwise identical.
void SandwormBattle::calc_() {
    // A timer that has not expired yet is advanced; a NaN timer is not treated as expired.
    if (!(mAttackIntervalTimer.getValue() <= sead::Mathf::epsilon()))
        mAttackIntervalTimer.update();
    if (!(mBattleFailTimer.getValue() <= sead::Mathf::epsilon()))
        mBattleFailTimer.update();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘準備")) {
            if (child->isFailed()) {
                setFailed();
                return;
            }

            if (mAttackIntervalTimer.getValue() <= sead::Mathf::epsilon() &&
                !isTargetTakingLargeDamage() && isTargetInFrontAndReachable())
                changeToBattleAttack();
            else
                changeToBattlePrepare();
            return;
        }

        if (isCurrentChild("戦闘攻撃")) {
            if (child->isFailed()) {
                setFailed();
                return;
            }

            mAttackIntervalTimer.reset(*mAttackInterval_s +
                                       *mAttackIntervalRand_s *
                                           sead::GlobalRandom::instance()->getF32());
            mBattleFailTimer.reset(*mBattleFailTimer_s);
            changeToBattlePrepare();
        }
        return;
    }

    if (child->isChangeable() && isCurrentChild("戦闘準備") &&
        mAttackIntervalTimer.getValue() <= sead::Mathf::epsilon() && !isTargetTakingLargeDamage() &&
        isTargetInFrontAndReachable()) {
        changeToBattleAttack();
        return;
    }

    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    child->setDynamicParam(target_pos, "TargetPos");

    if (isCurrentChild("戦闘準備") && mBattleFailTimer.getValue() <= sead::Mathf::epsilon())
        setFailed();
}

}  // namespace uking::ai

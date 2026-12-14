#include "Game/Actor/AI/aiEnemySomeIgniteBattle.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemySomeIgniteBattle::EnemySomeIgniteBattle(const InitArg& arg)
    : BreathAttackEnemyBattle(arg), mIgniteHandles() {}

EnemySomeIgniteBattle::~EnemySomeIgniteBattle() = default;

void EnemySomeIgniteBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    BreathAttackEnemyBattle::enter_(params);
}

void EnemySomeIgniteBattle::calc_() {
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘攻撃")) {
        for (s32 i = 0; i < *mIgniteNum_s; ++i) {
            auto& handle = mIgniteHandles[i];
            if (handle.isAllocatedOrFailed())
                handle.deleteProcIfFailed();
        }
    }

    BreathAttackEnemyBattle::calc_();
}

void EnemySomeIgniteBattle::leave_() {
    for (s32 i = 0; i < *mIgniteNum_s; ++i)
        mIgniteHandles[i].deleteProc();

    BreathAttackEnemyBattle::leave_();
}

void EnemySomeIgniteBattle::loadParams_() {
    BreathAttackEnemyBattle::loadParams_();
    getStaticParam(&mIgniteNum_s, "IgniteNum");
}

// NON_MATCHING: identical instruction sequence; only the register allocation differs (the
// compiler keeps one extra value live across the type checks).
void EnemySomeIgniteBattle::changeToAttack() {
    prepareAttack();

    if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(mIgniteHandles[0].getProc()))
        bullet->setOwner(getActor());

    if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(mIgniteHandles[1].getProc()))
        bullet->setOwner(getActor());

    if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(mIgniteHandles[2].getProc()))
        bullet->setOwner(getActor());

    ksys::act::ai::InlineParamPack pack;
    pack.addPointer(&mIgniteHandles[0], "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
    pack.addPointer(&mIgniteHandles[1], "IgniteHandle2", ksys::AIDefParamType::BaseProcHandle, -1);
    pack.addPointer(&mIgniteHandles[2], "IgniteHandle3", ksys::AIDefParamType::BaseProcHandle, -1);
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("戦闘攻撃", &pack);
}

// NON_MATCHING: the compiler does not coalesce the base InstParamPack vtable pointer store with
// the ActorInstParams one, so the vtable pointer is stored twice; the resulting object is
// identical.
void EnemySomeIgniteBattle::createBreathActor() {
    uking::act::ActorInstParams inst;
    addExplosionInstParams(this, &inst);

    for (s32 i = 0; i < *mIgniteNum_s; ++i) {
        ksys::act::ActorCreator::instance()->requestCreateActor(
            getBreathName()->cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &mIgniteHandles[i], &inst, nullptr, 1);
    }
}

void EnemySomeIgniteBattle::updateBreathActorCreation() {
    for (s32 i = 0; i < *mIgniteNum_s; ++i) {
        if (mIgniteHandles[i].hasProcCreationFailed())
            mIgniteHandles[i].deleteProcIfFailed();
    }

    for (s32 i = 0; i < *mIgniteNum_s; ++i) {
        if (mIgniteHandles[i].isAllocatedOrFailed())
            return;
    }
}

bool EnemySomeIgniteBattle::isBreathActorReady() {
    for (s32 i = 0; i < *mIgniteNum_s; ++i) {
        if (!mIgniteHandles[i].isProcReady())
            return false;
    }
    return true;
}

bool EnemySomeIgniteBattle::canStartAttack() {
    if (!isTargetInAttackAngle())
        return false;
    return isBreathActorReady();
}

}  // namespace uking::ai

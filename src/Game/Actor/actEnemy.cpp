#include "Game/Actor/actEnemy.h"

#include <heap/seadHeap.h>
#include <new>

#include "Game/Actor/Damage/actCommonDamageStatus.h"
#include "Game/Actor/Damage/actEnemyDamageStatus.h"
#include "Game/Actor/actEnemyNavCostModifier.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace uking::act {

namespace {
/// Forces the compiler to emit the out-of-line copy of the inline getPartsActorList(), which
/// other translation units inline (as in the original). The copy is needed because Enemy has no
/// key function yet: its constructor and destructor are not decompiled.
using GetPartsActorListFn = ksys::act::ActorParts* (Enemy::*)();
[[maybe_unused]] const GetPartsActorListFn cGetPartsActorList = &Enemy::getPartsActorList;
}  // namespace

EnemyNavCostModifier::~EnemyNavCostModifier() = default;

void Enemy::requestNoticeUIState(s32 state, f32 duration) {
    if (mRequestedNoticeUIState > state)
        return;

    mRequestedNoticeUIState = state;
    mRequestedNoticeUIDuration = duration;
}

s32 Enemy::getNoticeUIState() const {
    return mNoticeUIState;
}

FootRotationRideInfo* Enemy::getRideInfo() {
    return mRideInfo;
}

void* Enemy::getElementState(u32 state) {
    return mDamageStatus;
}

bool Enemy::isForceSmallRagdoll() {
    return mFlags.isOnBit(9);
}

bool Enemy::usesHorseRiderParams() const {
    return mInterestTargetFlags.isOnBit(13);
}

void Enemy::modifyDamageReactionInfo() {}

Enemy* Enemy::construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Enemy(arg);
}

// NON_MATCHING: the compiler keeps the constructor's virtual table and owner stores at the
// allocation site instead of sinking them into the non-prey branch, and swaps two registers;
// the calls and the control flow are identical.
EnemyNavCostModifier* Enemy::createNavCostModifier(sead::Heap* heap) {
    const bool is_prey = ksys::act::isPreyOrSwarm(this);

    auto* modifier = new (heap, 8) EnemyNavCostModifier(this);
    if (is_prey)
        initPreyNavCostModifier(modifier);

    return modifier;
}

DamageStatus* Enemy::createDamageStatus(sead::Heap* heap) {
    if (hasAnyStatusDamageParam(this))
        return new (heap, 8) EnemyDamageStatus(this);

    return new (heap, 8) CommonDamageStatus(this);
}

void Enemy::deleteAndCreateDropAndEmit(s32 delete_reason) {
    if (auto* mgr = ksys::PlayReportMgr::instance())
        mgr->reportDebug("KillEnemy", getName().cstr());

    incrementDefeatedCount();
    Actor::deleteAndCreateDropAndEmit(delete_reason);
}

}  // namespace uking::act

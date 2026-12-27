#include "Game/Actor/Action/actionSwarmChemicalDamaged.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actSwarmDamageStatus.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmBodyLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

SwarmChemicalDamaged::SwarmChemicalDamaged(const InitArg& arg)
    : SwarmDamaged(arg), mResetTimer(mActor, 0.0f, 0.0f) {}

SwarmChemicalDamaged::~SwarmChemicalDamaged() = default;

bool SwarmChemicalDamaged::init_(sead::Heap* heap) {
    return SwarmDamaged::init_(heap);
}

void SwarmChemicalDamaged::enter_(ksys::act::ai::InlineParamPack* params) {
    initDamageState();
    SwarmDamaged::enter_(params);
}

static act::SwarmDamageStatus* getSwarmDamageStatus(act::Swarm* swarm) {
    auto* status = static_cast<act::DamageStatus*>(swarm->getElementState(0));
    return sead::DynamicCast<act::SwarmDamageStatus>(status);
}

// NON_MATCHING: The shared element-state getter takes an unused argument, which our build
// zeroes. The two equal values in the reset timer are also stored in the opposite order.
void SwarmChemicalDamaged::initDamageState() {
    auto* swarm = static_cast<act::Swarm*>(mActor);
    mElementState = -1;
    mCollisionSlot = -1;
    mPendingChemicalReset = false;

    auto* damage_mgr = act::getDamageMgrDerived(swarm);
    auto* status = getSwarmDamageStatus(swarm);
    if (damage_mgr && status) {
        if (damage_mgr->getDamageType() == 0x12) {
            mElementState = 2;
            mCollisionSlot = status->mFireSlot;
        } else if (damage_mgr->getDamageType() == 3) {
            mElementState = 3;
            mCollisionSlot = status->mFreezeSlot;
        } else if (damage_mgr->getDamageType() == 4) {
            mElementState = 4;
            mCollisionSlot = status->mElectricSlot;
        }
    }

    if (mElementState != -1)
        mPendingChemicalReset = true;
    if (*mResetChemicalTimer_s > 0.0f)
        mResetTimer.reset(*mResetChemicalTimer_s);
    else
        clearChemicalStatusDamage();
}

void SwarmChemicalDamaged::calc_() {
    if (!(mResetTimer.getValue() <= sead::Mathf::epsilon())) {
        mResetTimer.update();
        if (mResetTimer.getValue() <= sead::Mathf::epsilon())
            clearChemicalStatusDamage();
    }
    SwarmDamaged::calc_();
}

// NON_MATCHING: The element-state getter ignores its state argument. Our call explicitly
// passes zero; the original supplies no argument before the same status cast and clear calls.
void SwarmChemicalDamaged::clearChemicalStatusDamage() {
    if (!mPendingChemicalReset)
        return;
    mPendingChemicalReset = false;
    if (auto* status = getSwarmDamageStatus(static_cast<act::Swarm*>(mActor))) {
        if (*mIsResetAllObject_s)
            status->clearChemicalStatusDamageAll(mElementState);
        else
            status->clearChemicalStatusDamage(mElementState, mCollisionSlot);
    }
}

void SwarmChemicalDamaged::leave_() {
    SwarmDamaged::leave_();
    clearChemicalStatusDamage();
}

inline void SwarmChemicalDamaged::getDropPosition(sead::Vector3f* pos,
                                                  act::DamageManagerBase* damage_mgr,
                                                  s32 slot) const {
    if (auto* swarm = static_cast<act::Swarm*>(mActor)) {
        if (auto* body = swarm->mTargetBodies[slot].mMotion.body) {
            body->getPosition(pos);
            return;
        }
    }
    damage_mgr->getPosition(pos);
}

// NON_MATCHING: The unslotted path checks the total budget before the per-body limit and
// spills the body count later. The same three offsets are sampled in order for each attempt.
void SwarmChemicalDamaged::createSwarmDropActors(act::Swarm* swarm) {
    if (!swarm)
        return;

    if (mCollisionSlot != -1) {
        auto* damage_mgr = act::getDamageMgrDerived(swarm);
        if (!damage_mgr || damage_mgr->getDamageType() == -1)
            return;

        sead::Vector3f pos, dir;
        calcDropSpawnPosAndDir(damage_mgr, &pos, &dir);
        for (s32 i = 0; i < *mDeadSubActorMax_s; ++i) {
            auto* unit = act::findNearestSwarmUnitToPos(swarm, pos);
            if (unit && !isUnitPendingDropCreation(unit))
                requestCreateDropActor(unit, mElementState);
            pos += dir;
        }
        return;
    }

    // Divide the budget by all target slots, but only sample bodies that are in the world.
    auto* damage_mgr = act::getDamageMgrDerived(swarm);
    if (!damage_mgr || damage_mgr->getDamageType() == -1)
        return;
    const s32 num_bodies = swarm->mTargetBodies.size();
    if (num_bodies <= 0)
        return;
    const s32 max_drops = *mDeadSubActorMax_s;
    if (max_drops <= 0)
        return;

    const s32 drops_per_body = sead::Mathi::max(1, max_drops / num_bodies);
    sead::Vector3f dir;
    ai::getDamageImpactDir(&dir, mActor, damage_mgr);
    s32 num_drops = 0;
    for (s32 i = 0; i < num_bodies && num_drops < max_drops; ++i) {
        auto* body = swarm->mTargetBodies[i].mMotion.body;
        if (!body || !body->isAddedToWorld())
            continue;

        sead::Vector3f pos;
        getDropPosition(&pos, damage_mgr, i);
        for (s32 j = 0; j < drops_per_body; ++j) {
            if (num_drops >= max_drops)
                break;
            sead::Vector3f offset;
            offset.x = sead::GlobalRandom::instance()->getF32Range(-3.0f, 3.0f);
            offset.y = sead::GlobalRandom::instance()->getF32Range(-3.0f, 3.0f);
            offset.z = sead::GlobalRandom::instance()->getF32Range(-3.0f, 3.0f);
            auto* unit = act::findNearestSwarmUnitToPos(swarm, pos + offset);
            if (unit && !isUnitPendingDropCreation(unit)) {
                requestCreateDropActor(unit, mElementState);
                ++num_drops;
            }
            pos += dir;
        }
    }
}

void SwarmChemicalDamaged::calcDropSpawnPosAndDir(act::DamageManagerBase* damage_mgr,
                                                  sead::Vector3f* pos, sead::Vector3f* dir) {
    if (mCollisionSlot == -1) {
        SwarmDamaged::calcDropSpawnPosAndDir(damage_mgr, pos, dir);
        return;
    }
    getDropPosition(pos, damage_mgr, mCollisionSlot);
    ai::getDamageImpactDir(dir, mActor, damage_mgr);
}

void SwarmChemicalDamaged::loadParams_() {
    SwarmDamaged::loadParams_();
    getStaticParam(&mResetChemicalTimer_s, "ResetChemicalTimer");
    getStaticParam(&mIsResetAllObject_s, "IsResetAllObject");
}

}  // namespace uking::action

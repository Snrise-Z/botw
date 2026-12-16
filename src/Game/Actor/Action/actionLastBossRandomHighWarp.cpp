#include "Game/Actor/Action/actionLastBossRandomHighWarp.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

LastBossRandomHighWarp::LastBossRandomHighWarp(const InitArg& arg) : LastBossNormalWarp(arg) {}

LastBossRandomHighWarp::~LastBossRandomHighWarp() = default;

bool LastBossRandomHighWarp::init_(sead::Heap* heap) {
    if (!LastBossNormalWarp::init_(heap))
        return false;

    mWarpCounter = 0;
    return true;
}

void LastBossRandomHighWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    rollHighWarpChance();
    LastBossNormalWarp::enter_(params);
}

void LastBossRandomHighWarp::leave_() {
    LastBossNormalWarp::leave_();

    if (auto* cc = mActor->getCharacterController()) {
        if (auto* rb = cc->getRigidBody()) {
            if (auto* physics = mActor->getPhysics()) {
                rb->setContactLayerAndHandler(ksys::phys::ContactLayer::EntityHitOnlyGround,
                                              physics->getAssignedSystemGroupHandler(0));
            }
        }
    }
}

void LastBossRandomHighWarp::loadParams_() {
    LastBossNormalWarp::loadParams_();
    getStaticParam(&mHighPosWarpRate_s, "HighPosWarpRate");
    getStaticParam(&mRandomRate_s, "RandomRate");
    getStaticParam(&mHighOffsetY_s, "HighOffsetY");
    getStaticParam(&mLifeCondition_s, "LifeCondition");
}

void LastBossRandomHighWarp::calc_() {
    LastBossNormalWarp::calc_();
}

bool LastBossRandomHighWarp::shouldSnapWarpPosToGround() {
    if (mIsHighPosWarp)
        return false;
    return *mIsWarpAtGround_s;
}

// NON_MATCHING: semantically identical; only the way the select between the two offset
// pointers is materialised differs.
f32 LastBossRandomHighWarp::getWarpPosHeightOffset() {
    if (mIsHighPosWarp)
        return *mHighOffsetY_s;
    return *mOffsetY_s;
}

void LastBossRandomHighWarp::rollHighWarpChance() {
    ++mWarpCounter;

    const s32 high_pos_warp_rate = *mHighPosWarpRate_s;
    const s32 random_rate = *mRandomRate_s;
    const s32 warp_rate_min = high_pos_warp_rate - random_rate;
    const s32 warp_rate_max = high_pos_warp_rate + random_rate;

    auto* boss = static_cast<uking::act::LastBoss*>(mActor);
    if (boss->isLifeAtOrBelowMaxRatio(*mLifeCondition_s)) {
        mIsHighPosWarp = false;
        mWarpCounter = 0;
        return;
    }

    if (mWarpCounter < warp_rate_min) {
        mIsHighPosWarp = false;
        return;
    }

    if (mWarpCounter >= warp_rate_max) {
        mIsHighPosWarp = true;
        mWarpCounter = 0;
        return;
    }

    const s32 chance = (1 - warp_rate_min + mWarpCounter) * (100 / (*mRandomRate_s * 2 + 1));
    if (static_cast<s32>(sead::GlobalRandom::instance()->getU32(100)) < chance) {
        mIsHighPosWarp = true;
        mWarpCounter -= *mHighPosWarpRate_s;
    } else {
        mIsHighPosWarp = false;
    }
}

}  // namespace uking::action

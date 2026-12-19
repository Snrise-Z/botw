#include "Game/Actor/AI/aiItemOnTree.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actPhysicsConstraints.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
/// Message sent by the tree the item is attached to when it is hit; the user data points to the
/// power of the hit.
constexpr u32 cHitMessageType = 0x0800001c;
}  // namespace

ItemOnTree::ItemOnTree(const InitArg& arg) : ItemRoot(arg) {}

ItemOnTree::~ItemOnTree() = default;

bool ItemOnTree::init_(sead::Heap* heap) {
    return ItemRoot::init_(heap);
}

void ItemOnTree::enter_(ksys::act::ai::InlineParamPack* params) {
    mHitPower = 0;
    mFallTimer = 0.0f;
    mFallInterval = 0.0f;
    mHasNewHitPower = false;
    mIsFalling = false;
    ItemRoot::enter_(params);
}

// NON_MATCHING: codegen only. The same calls, constants, branches and field updates are used, but
// this build merges the "already breaking off" flag with the result of the fall timer update
// before it stores the chased timer and then tests that merged flag for its low bit, whereas the
// original merges the two conditions only after the store and tests the merged value for being
// one; the basic-block layout of the tail differs accordingly.
void ItemOnTree::calc_() {
    ItemRoot::calc_();
    auto* actor = getActor();
    if (!isCurrentChild("通常"))
        return;

    bool should_break_off = false;

    sead::Vector3f velocity = sead::Vector3f::zero;
    if (auto* body = actor->getMainBody()) {
        body->getLinearVelocity(&velocity);
        if (velocity.length() >= *mFallCheckSpeedTh_s * 30.0f)
            should_break_off = true;
    }

    if (mIsHit) {
        should_break_off = true;
    } else if (mHasNewHitPower && !mIsFalling) {
        const s32 hit_power = mHitPower;
        if (hit_power >= *mFallPowerMin_s) {
            const f32 ratio = static_cast<f32>(*mFallOddsMax_s - *mFallOddsMin_s) /
                              static_cast<f32>(*mFallPowerMax_s - *mFallPowerMin_s);
            const f32 min_odds =
                static_cast<f32>(*mFallOddsMin_s) - static_cast<f32>(*mFallPowerMin_s) * ratio;
            const s32 rand = sead::GlobalRandom::instance()->getU32(100);
            const s32 odds = static_cast<s32>(min_odds + static_cast<f32>(hit_power) * ratio);

            if (odds > rand) {
                mFallInterval = *mFallIntervalRange_s * sead::GlobalRandom::instance()->getF32();
                mIsFalling = true;
            } else {
                mIsFalling = false;
            }
        }
        mHitPower = 0;
        mHasNewHitPower = false;
    }

    if (mIsFalling) {
        const f32 delta = ksys::VFR::instance()->getDeltaFrame();
        should_break_off =
            sead::Mathf::chase(&mFallTimer, mFallInterval, delta) || should_break_off;
    }

    if (!should_break_off)
        return;

    if (auto* map_obj = actor->getMapObject()) {
        map_obj->setFlags0(ksys::map::Object::Flag0::LinkRevival);
        map_obj->setRevivalFlagValueIf(ksys::map::ActorData::Flag::RevivalEnable, true);
    }

    changeToBreakOff();
}

void ItemOnTree::leave_() {
    ItemRoot::leave_();
}

void ItemOnTree::changeToInitialState() {
    auto* actor = getActor();
    if (!actor->getMapObject()) {
        changeToBreakOff();
        return;
    }

    if (*mInitMotionStatus_m != 1)
        changeToNormal();
    else
        changeToBreakOff();
}

void ItemOnTree::changeToNormal() {
    auto* actor = getActor();
    ksys::act::enableAttClient(actor, mAttOnTree_s);
    ksys::act::disableAttClient(actor, mAttOnGround_s);
    changeChild("通常", nullptr);
}

void ItemOnTree::changeToBreakOff() {
    auto* actor = getActor();
    if (auto* body = actor->getMainBody()) {
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
        actor->getConstraints().enable();
    }

    uking::act::setAITreeVarIsPlayerPut(actor, true);
    ksys::act::disableAttClient(actor, mAttOnTree_s);
    ksys::act::enableAttClient(actor, mAttOnGround_s);
    changeChild("もげる", nullptr);
}

bool ItemOnTree::handleMessage_(const ksys::Message& message) {
    if (isCurrentChild("通常") && message.getType().value == cHitMessageType) {
        if (message.getUserData())
            mHitPower = *static_cast<const s32*>(message.getUserData());
        mHasNewHitPower = true;
    }
    return false;
}

void ItemOnTree::loadParams_() {
    ItemRoot::loadParams_();
    getStaticParam(&mFallPowerMin_s, "FallPowerMin");
    getStaticParam(&mFallPowerMax_s, "FallPowerMax");
    getStaticParam(&mFallOddsMin_s, "FallOddsMin");
    getStaticParam(&mFallOddsMax_s, "FallOddsMax");
    getStaticParam(&mFallIntervalRange_s, "FallIntervalRange");
    getStaticParam(&mFallCheckSpeedTh_s, "FallCheckSpeedTh");
    getStaticParam(&mAttOnTree_s, "AttOnTree");
    getStaticParam(&mAttOnGround_s, "AttOnGround");
}

}  // namespace uking::ai

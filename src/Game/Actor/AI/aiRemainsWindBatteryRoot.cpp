#include "Game/Actor/AI/aiRemainsWindBatteryRoot.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiIsPlayerOrNpcActorFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actEnemyNoticeLimitEntry.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

RemainsWindBatteryRoot::RemainsWindBatteryRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RemainsWindBatteryRoot::~RemainsWindBatteryRoot() = default;

bool RemainsWindBatteryRoot::init_(sead::Heap*) {
    const auto* actor = mActor;
    if (actor->getModel()) {
        mHeadBone.search(actor->getModel(), "Head");
        mNeckBone.search(actor->getModel(), "Neck");
    }
    return true;
}

void RemainsWindBatteryRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void RemainsWindBatteryRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RemainsWindBatteryRoot::loadParams_() {}

// NON_MATCHING: the compiler shares the target-valid flag store between the player and tracking
// paths, moves the filter cleanup block and pairs the X/Y stores of the newly acquired target.
void RemainsWindBatteryRoot::updateAimTargetPos() {
    auto* actor = mActor;
    auto* awareness = actor->getAwareness();
    if (!awareness) {
        mHasAimTarget = false;
        return;
    }

    // The battery still consumes the three spread samples even though its spread is zero.
    constexpr f32 spread = 0.0f;
    const sead::Vector3f offset{sead::GlobalRandom::instance()->getF32() * spread,
                                sead::GlobalRandom::instance()->getF32() * spread,
                                sead::GlobalRandom::instance()->getF32() * spread};
    if (auto* player = act::PlayerInfo::instance();
        player && player->getLifeFromPlayerActor() <= 0) {
        resetEnemyTarget(actor);
        mHasAimTarget = false;
        return;
    }

    constexpr f32 aim_offset_y = -0.4f;
    if (hasEnemyTarget(actor)) {
        auto pos = *getEnemyTargetAttentionPos(actor);
        f32 distance;
        sead::Vector3f direction;
        if (hasLineOfSightToActorInView(getEnemyTargetLink(actor), &distance, &direction)) {
            pos.y += aim_offset_y;
            ksys::VFR::lerp(&mAimTargetPos, pos, 0.9f);
            mHasAimTarget = true;
        } else {
            resetEnemyTarget(actor);
            mHasAimTarget = false;
        }
        return;
    }

    auto* damage_mgr = act::getDamageMgrDerived(mActor);
    if (!damage_mgr)
        return;

    switch (damage_mgr->getDamageType()) {
    case -1:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5: {
        IsPlayerOrNpcActorFilter filter;
        auto* sensor = awareness->mSightSensor;
        auto* source = sensor ? sensor->getSourcePool().getNextSource(&filter) : nullptr;
        if (!source) {
            mHasAimTarget = false;
            return;
        }
        if (!hasLineOfSightToActorInView(&source->getTargetLink(), nullptr, nullptr))
            return;

        setEnemyTarget(actor, &source->getTargetLink(), &source->getMtx(), nullptr);
        mHasAimTarget = true;
        mAimTargetPos = *getEnemyTargetPos(actor) + offset;
        mAimTargetPos.y += aim_offset_y;

        // A notice-limit entry is prepared but not submitted to the list.
        act::EnemyNoticeLimitEntry entry;
        entry.mLink.acquire(actor, false);
        entry.mDistance = (actor->getMtx().getTranslation() - source->getLastPos()).length();
        break;
    }
    default:
        mAimTargetPos = act::PlayerInfo::instance()->getPlayerPos();
        mAimTargetPos.y += aim_offset_y;
        mHasAimTarget = true;
        break;
    }
}

}  // namespace uking::ai

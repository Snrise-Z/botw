#include "Game/Actor/AI/aiEnemyTimelineAI.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

EnemyTimelineAI::EnemyTimelineAI(const InitArg& arg) : TimelineAI(arg) {}

EnemyTimelineAI::~EnemyTimelineAI() = default;

bool EnemyTimelineAI::init_(sead::Heap* heap) {
    return TimelineAI::init_(heap);
}

void EnemyTimelineAI::enter_(ksys::act::ai::InlineParamPack* params) {
    TimelineAI::enter_(params);
    // (Re-)entering the timeline clears the alert and aware flags of the actor.
    auto& flags = mActor->getActorFlags2();
    flags.reset(ksys::act::Actor::ActorFlag2::IsAlert);
    flags.reset(ksys::act::Actor::ActorFlag2::IsAware);
}

void EnemyTimelineAI::calc_() {
    TimelineAI::calc_();
    // Pass the AI's central position to the current child action.
    getCurrentChild()->setDynamicParam(*mCentralPos_d, "CentralPos");
    getCurrentChild()->setDynamicParam(*mCentralPos_d, "TargetPos");
}

void EnemyTimelineAI::leave_() {
    TimelineAI::leave_();
    // Sensor 0 is the sight sensor; it is enabled again once the enemy returns to the timeline.
    if (auto* awareness = mActor->getAwareness())
        awareness->enableSensor(0);
}

void EnemyTimelineAI::loadParams_() {
    TimelineAI::loadParams_();
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

bool EnemyTimelineAI::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool EnemyTimelineAI::isFinished() const {
    return getCurrentChild()->isFinished();
}

const sead::SafeString& EnemyTimelineAI::getTimelineName() const {
    const sead::SafeString& name = TimelineAI::getTimelineName();

    // Bit 24 of the enemy's interest target flags suppresses the sleep timeline, in which case
    // the idle timeline is played instead.
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy && enemy->mInterestTargetFlags.isOnBit(24) && name == "Sleep") {
        static const sead::SafeString idle("Idle");
        return idle;
    }

    return name;
}

bool EnemyTimelineAI::canPlayTimeline(const sead::SafeString& name) const {
    if (name != "Sleep")
        return true;

    auto* world_mgr = ksys::world::Manager::instance();
    if (world_mgr && world_mgr->isAocField())
        return false;

    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    if (placement_mgr && placement_mgr->mTeraSystem) {
        bool is_below = false;
        f32 height = 0.0f;
        ksys::tera::queryWaterSurfaceHeight(&is_below, &height, placement_mgr->mTeraSystem,
                                            *mCentralPos_d);
        return !is_below;
    }

    return true;
}

void EnemyTimelineAI::addTimelineParams(const sead::SafeString& name,
                                        ksys::act::ai::InlineParamPack* params) const {
    params->addVec3(*mCentralPos_d, "CentralPos", -1);
    params->addVec3(*mCentralPos_d, "TargetPos", -1);
}

}  // namespace uking::ai

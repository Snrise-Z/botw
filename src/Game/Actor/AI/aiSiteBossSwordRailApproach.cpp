#include "Game/Actor/AI/aiSiteBossSwordRailApproach.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::ai {

SiteBossSwordRailApproach::SiteBossSwordRailApproach(const InitArg& arg)
    : SiteBossSwordApproachRoot(arg) {}

SiteBossSwordRailApproach::~SiteBossSwordRailApproach() = default;

bool SiteBossSwordRailApproach::init_(sead::Heap* heap) {
    if (!SiteBossSwordApproachRoot::init_(heap))
        return false;

    mRailPointIndex = -1;
    mIsRailPointChosen = false;
    return true;
}

void SiteBossSwordRailApproach::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossSwordApproachRoot::enter_(params);
    if (*mIsResetOldMoveIdx_d)
        mRailPointIndex = -1;
    mIsRailPointChosen = false;
}

void SiteBossSwordRailApproach::calc_() {
    SiteBossSwordApproachRoot::calc_();
}

void SiteBossSwordRailApproach::leave_() {
    SiteBossSwordApproachRoot::leave_();
}

void SiteBossSwordRailApproach::loadParams_() {
    SiteBossSwordApproachRoot::loadParams_();
    getDynamicParam(&mIsResetOldMoveIdx_d, "IsResetOldMoveIdx");
}

void SiteBossSwordRailApproach::getTargetPos(sead::Vector3f* pos) {
    ksys::act::Actor* actor = mActor;
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();

    ksys::map::Object* map_object = actor->getMapObject();
    if (!map_object) {
        *pos = actor_pos;
        return;
    }
    if (!map_object->getRails_0()) {
        *pos = actor_pos;
        return;
    }
    ksys::map::Rail* rail = static_cast<ksys::map::Rail**>(map_object->getRails_0())[0];
    if (!rail) {
        *pos = actor_pos;
        return;
    }

    // The point is picked once per approach and reused until the boss re-enters the action.
    if (mIsRailPointChosen) {
        *pos = rail->getPointTranslate(mRailPointIndex);
        return;
    }

    const s32 num_points = rail->getNumPoints();
    // Pick a random point of the rail, but not the one that was approached before.
    const s32 num_candidates = num_points - (mRailPointIndex != -1);
    s32 idx = sead::GlobalRandom::instance()->getU32(num_candidates);
    if (idx >= mRailPointIndex)
        ++idx;
    if (idx >= num_points)
        idx -= num_points;

    *pos = rail->getPointTranslate(idx);
    mRailPointIndex = idx;
    mIsRailPointChosen = true;
}

}  // namespace uking::ai

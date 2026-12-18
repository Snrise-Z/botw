#include "Game/Actor/AI/aiHorseLoopTarget.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

// NON_MATCHING: the pool free list is built with the same links in the same memory order, but the
// compiler schedules the store that links the second candidate later than the others and keeps the
// address of the following candidate in a different register.
HorseLoopTarget::HorseLoopTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseLoopTarget::~HorseLoopTarget() = default;

void HorseLoopTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    // Move every candidate that is still in use back into the pool's free list.
    for (s32 i = 0; i < mTargetPosList.mCandidates.size(); ++i) {
        auto* candidate = mTargetPosList.mCandidates.unsafeAt(i);
        candidate->mNext = mTargetPosList.mFreeList;
        mTargetPosList.mFreeList = candidate;
    }
    mTargetPosList.mCandidates.clear();

    mRailPointIndex = 0;
    mRailPointDirection = 1;
    initRailPointIndexNearestToActor(this);

    if (auto* nav_mesh = mActor->getNavMeshCharacter()) {
        nav_mesh->setGoalDistance(2.0f);
        nav_mesh->setGoalDistanceTolerance(nav_mesh->getSearchRadius() *
                                           nav_mesh->getSearchRadiusScale());
    }

    changeChild("待機", nullptr);
}

void HorseLoopTarget::calc_() {
    if (!mRail)
        return;

    if (isCurrentChild("待機")) {
        advanceRailPointIndex(this);
        ksys::act::ai::InlineParamPack params;
        params.addVec3(getCurrentRailPointPos(), "TargetPos", -1);
        changeChild("指定位置に移動", &params);
    } else if (isCurrentChild("指定位置に移動")) {
        if (getCurrentChild()->isFinished()) {
            advanceRailPointIndex(this);
            ksys::act::ai::InlineParamPack params;
            params.addVec3(getCurrentRailPointPos(), "TargetPos", -1);
            changeChild("指定位置に移動", &params);
        } else if (getCurrentChild()->isFailed()) {
            advanceRailPointIndex(this);
            ksys::act::ai::InlineParamPack params;
            params.addVec3(getCurrentRailPointPos(), "TargetPos", -1);
            changeChild("指定位置に移動", &params);
        }
    }
}

sead::Vector3f HorseLoopTarget::getCurrentRailPointPos() {
    return mRail->getPointTranslate(mRailPointIndex);
}

ksys::map::Rail* HorseLoopTarget::getRail() {
    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return nullptr;
    if (!map_object->getRails_0())
        return nullptr;
    return *static_cast<ksys::map::Rail**>(map_object->getRails_0());
}

void HorseLoopTarget::loadParams_() {
    getStaticParam(&mTargetName_s, "TargetName");
    getStaticParam(&mIsFlip_s, "IsFlip");
}

}  // namespace uking::ai

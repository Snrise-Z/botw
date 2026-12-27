#include "Game/Actor/Horse/Action/actionHorseSwimAction.h"
#include "Game/Actor/Horse/Action/actionHorseSwimLandSearchQuery.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshGoalQuery.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

HorseSwimAction::HorseSwimAction(const InitArg& arg) : HorseSwim(arg) {}

HorseSwimAction::~HorseSwimAction() = default;

bool HorseSwimAction::init_(sead::Heap* heap) {
    return HorseSwim::init_(heap);
}

inline void HorseSwimAction::startLandSearch(ksys::phys::NavMeshCharacter* nav_mesh) {
    if ((nav_mesh->getNavMeshInfo() & 0xffff) == 0x17 || nav_mesh->mQueryRequest)
        return;

    auto* heap = ksys::phys::HavokAI::instance()->getQueryRequestPool()->getHeap();
    void* buffer = heap->alloc(sizeof(HorseSwimLandSearchQuery), 8);
    if (!buffer) {
        nav_mesh->mQueryRequest = nullptr;
        return;
    }

    auto* query = new (buffer) HorseSwimLandSearchQuery(nav_mesh);
    nav_mesh->mQueryRequest = query;
    query->mMinArea = *mLandSearchMinArea_s;
    query->mNormalCos = *mLandSearchNormalCos_s;
    query->mRadius = *mLandSearchRadius_s;
    query->mUseFilter = false;
    nav_mesh->submitQuery();
    mLandSearchActive = true;
}

void HorseSwimAction::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseSwim::enter_(params);
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh) {
        setFailed();
        return;
    }

    startLandSearch(nav_mesh);
    nav_mesh->resetSearchResult();
    mLandSearchTimer = 0.0f;
}

void HorseSwimAction::calc_() {
    HorseSwim::calc_();
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh) {
        setFailed();
        return;
    }

    if (mLandSearchActive) {
        if (!mQuery)
            requestNavMeshQuery(nav_mesh);
    } else if (mQuery) {
        applyNavMeshQueryResult(nav_mesh);
    } else if (mLandSearchTimer > *mLandSearchIntervalFrames_s) {
        startLandSearch(nav_mesh);
        mLandSearchTimer = 0.0f;
    } else {
        ksys::Timer::update(&mLandSearchTimer, 1.0f);
    }
}

// NON_MATCHING: Loads of the goal query pointer are reordered with type and radius parameter loads.
bool HorseSwimAction::requestNavMeshQuery(ksys::phys::NavMeshCharacter* nav_mesh) {
    // While mLandSearchActive is set this action owns the character's outstanding query.
    auto* search = sead::DynamicCast<HorseSwimLandSearchQuery>(nav_mesh->mQueryRequest);
    if (!search->isFinished())
        return false;
    if (!search->mResult.isValid()) {
        nav_mesh->releaseQuery();
        mLandSearchActive = false;
        return false;
    }

    auto* heap = ksys::phys::HavokAI::instance()->getQueryRequestPool()->getHeap();
    void* buffer = heap->alloc(sizeof(ksys::phys::NavMeshGoalQuery), 8);
    if (!buffer) {
        mQuery = nullptr;
        return false;
    }

    mQuery = new (buffer) ksys::phys::NavMeshGoalQuery;
    sead::Vector3f pos;
    ksys::phys::getNavMeshFaceCentroid(&search->mResult, &pos);
    mQuery->mCharacterType = nav_mesh->mCharacterType;
    mQuery->mPosition = pos;
    mQuery->mRadius = nav_mesh->getSearchRadius() * nav_mesh->getSearchRadiusScale() *
                      *mResolvePenetrationRadiusScale_s;
    mQuery->mMaxDistance = *mResolvePenetrationSearchRadius_s;
    ksys::phys::HavokAI::instance()->submitQuery(mQuery);
    nav_mesh->releaseQuery();
    mLandSearchActive = false;
    return true;
}

void HorseSwimAction::leave_() {
    HorseSwim::leave_();
    if (mLandSearchActive) {
        if (auto* nav_mesh = mActor->getNavMeshCharacter())
            nav_mesh->releaseQuery();
        mLandSearchActive = false;
    }
    if (mQuery) {
        ksys::phys::HavokAI::instance()->destroyQuery(mQuery);
        mQuery = nullptr;
    }
}

void HorseSwimAction::loadParams_() {
    HorseSwim::loadParams_();
    getStaticParam(&mLandSearchRadius_s, "LandSearchRadius");
    getStaticParam(&mLandSearchNormalCos_s, "LandSearchNormalCos");
    getStaticParam(&mLandSearchMinArea_s, "LandSearchMinArea");
    getStaticParam(&mLandSearchIntervalFrames_s, "LandSearchIntervalFrames");
    getStaticParam(&mResolvePenetrationRadiusScale_s, "ResolvePenetrationRadiusScale");
    getStaticParam(&mResolvePenetrationSearchRadius_s, "ResolvePenetrationSearchRadius");
}

}  // namespace uking::action

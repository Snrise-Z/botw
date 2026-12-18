#include "Game/Actor/Action/actionHorseMoveToSafePos.h"

#include <limits>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequest.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPool.h"
#include "KingSystem/Physics/NavMesh/physSafePosNavMeshQuery.h"

namespace uking::action {

HorseMoveToSafePos::HorseMoveToSafePos(const InitArg& arg) : AnimalMoveGuidedBase(arg) {}

HorseMoveToSafePos::~HorseMoveToSafePos() = default;

bool HorseMoveToSafePos::init_(sead::Heap* heap) {
    return AnimalMoveGuidedBase::init_(heap);
}

// NON_MATCHING: clang merges the *mSetEndIfCurrentFaceIsSafe_s and the nav-mesh-type guards into
// a single comparison, and schedules the stores that initialise the inlined safe-position query
// in a different order (resetting the query's two state bytes with two byte stores instead of
// one); the logic and the constructed object are identical.
void HorseMoveToSafePos::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalMoveGuidedBase::enter_(params);

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (nav_mesh == nullptr || (nav_mesh->mNavMeshInfo & 0xffff) == 0x17) {
        setFailed();
        return;
    }

    const u16 nav_mesh_type = nav_mesh->mNavMeshInfo & 0xffff;
    if (*mSetEndIfCurrentFaceIsSafe_s && nav_mesh_type != 0x17) {
        bool is_safe;
        if (nav_mesh->mFaceFilter) {
            is_safe = nav_mesh->mFaceFilter->checkFace(nav_mesh, nav_mesh_type, false, nullptr);
        } else {
            const f32 value =
                ksys::phys::getNavMeshFaceValueMaybe(nav_mesh->mCharacterType, nav_mesh_type);
            is_safe = !(sead::Mathf::abs(value) > std::numeric_limits<f32>::max());
        }
        if (is_safe) {
            setFinished();
            return;
        }
    }

    if (nav_mesh->mQueryRequest) {
        setFailed();
        return;
    }

    auto* heap = ksys::phys::HavokAI::instance()->getQueryRequestPool()->getHeap();
    void* buffer = heap->alloc(sizeof(ksys::phys::SafePosNavMeshQuery), 8);
    if (!buffer) {
        nav_mesh->mQueryRequest = nullptr;
        setFailed();
        return;
    }

    auto* query = new (buffer) ksys::phys::SafePosNavMeshQuery(nav_mesh);
    nav_mesh->mQueryRequest = reinterpret_cast<ksys::phys::NavMeshQueryRequest*>(query);
    query->mAreaThreshold = *mAreaThreshold_s;
    query->mRadius = *mSearchRadius_s;
    nav_mesh->submitQuery();
    mSafePosQueryActive = true;
}

void HorseMoveToSafePos::leave_() {
    AnimalMoveGuidedBase::leave_();

    if (mSafePosQueryActive) {
        if (auto* nav_mesh = mActor->getNavMeshCharacter())
            nav_mesh->releaseQuery();
        mSafePosQueryActive = false;
    }

    if (mQuery) {
        ksys::phys::HavokAI::instance()->destroyQuery(
            reinterpret_cast<ksys::phys::NavMeshQueryRequest*>(mQuery));
        mQuery = nullptr;
    }
}

void HorseMoveToSafePos::loadParams_() {
    AnimalMoveGuidedBase::loadParams_();
    getStaticParam(&mSearchRadius_s, "SearchRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mResolvePenetrationRadiusScale_s, "ResolvePenetrationRadiusScale");
    getStaticParam(&mResolvePenetrationSearchRadius_s, "ResolvePenetrationSearchRadius");
    getStaticParam(&mSetEndIfCurrentFaceIsSafe_s, "SetEndIfCurrentFaceIsSafe");
}

void HorseMoveToSafePos::calc_() {
    auto* nav_mesh = mActor->getNavMeshCharacter();

    // Bits of NavMeshCharacter::mFlags that require the base implementation to be used instead.
    static constexpr u32 cBlockingNavMeshFlags = 0x41000;

    if (!isFinished() && !isFailed() && nav_mesh != nullptr &&
        !(nav_mesh->mFlags & cBlockingNavMeshFlags)) {
        if (mSafePosQueryActive) {
            if (!mQuery && !submitNavMeshGoalQuery(this, nav_mesh))
                setFailed();
        } else {
            if (!mQuery)
                return AnimalMoveGuidedBase::calc_();

            if (mQuery->mState == 2) {
                nav_mesh->setGoalPos(mQuery->mPosition);
                ksys::phys::HavokAI::instance()->destroyQuery(
                    reinterpret_cast<ksys::phys::NavMeshQueryRequest*>(mQuery));
                mQuery = nullptr;
            }
        }

        mActor->getASList()->setObjectValue(1, 0, 0.0f);
        mActor->getASList()->setObjectValue(2, 0, 0.0f);
        mActor->getASList()->setObjectValue(9, 0, 0.0f);

        uking::act::updateAnimalMotionFromAS(mActor->getRideableUnchecked(), mActor->getASList(),
                                             mActor->getCharacterController());
        return;
    }

    AnimalMoveGuidedBase::calc_();
}

}  // namespace uking::action

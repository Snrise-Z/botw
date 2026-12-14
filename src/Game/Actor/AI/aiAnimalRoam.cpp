#include "Game/Actor/AI/aiAnimalRoam.h"

#include <limits>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {
/// Bits of NavMeshCharacter::mFlags that are set while a nav mesh query is pending.
constexpr u32 cNavMeshQueryPendingFlags = 0x1000 | 0x40000;
}  // namespace

// NON_MATCHING: the compiler initialises the wait timer's rate before its value and previous value.
AnimalRoam::AnimalRoam(const InitArg& arg) : AnimalRndMove(arg) {}

AnimalRoam::~AnimalRoam() = default;

bool AnimalRoam::init_(sead::Heap* heap) {
    return AnimalRndMove::init_(heap);
}

// NON_MATCHING: the compiler groups two of the three start position components into one store and
// schedules the group differently; every component is written with the same value.
void AnimalRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalRndMove::enter_(params);

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh) {
        setFailed();
        return;
    }

    mStartPos.set(mActor->getMtx().getTranslation());
    nav_mesh->resetSearchResult();
    changeToWait();
}

void AnimalRoam::leave_() {
    AnimalRndMove::leave_();
}

void AnimalRoam::loadParams_() {
    AnimalRndMove::loadParams_();
    getStaticParam(&mFinishChangeCount_s, "FinishChangeCount");
    getStaticParam(&mLimitRadius_s, "LimitRadius");
    getStaticParam(&mChangeWaitRate_s, "ChangeWaitRate");
    getStaticParam(&mFramesStuckOnTerrainAction_s, "FramesStuckOnTerrainAction");
    getStaticParam(&mIsSendGoalPos_s, "IsSendGoalPos");
    getStaticParam(&mCheckValidStartPos_s, "CheckValidStartPos");
    getStaticParam(&mCheckLOS_s, "CheckLOS");
}

void AnimalRoam::calc_() {
    AnimalRndMove::calc_();

    if (shouldRequestMove())
        requestMoveInDir(nullptr);

    if (!(mWaitTimer.value <= sead::Mathf::epsilon()))
        mWaitTimer.update();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (shouldStartMove()) {
            if (sead::GlobalRandom::instance()->getF32() < *mChangeWaitRate_s)
                changeToWait();
            else
                changeToMove();
            mSearchRetryCount = 0;
        } else {
            changeToWait();
        }
    } else {
        child->isChangeable();
    }
}

// NON_MATCHING: the compiler reorders the nav mesh info comparison and select and inverts the
// branch layout; the condition is the same.
void AnimalRoam::changeToWait() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    auto* nav_mesh_info = mActor->getNavMeshCharacter();
    f32 search_radius = 150.0f;
    if (nav_mesh_info && (nav_mesh_info->getNavMeshInfo() & 0xffff) != 0x17)
        search_radius = 10.0f;

    mWaitTimer.reset(search_radius);

    if (!hasPathToGoal() || *mIsSendGoalPos_s)
        nav_mesh->resetSearchResult();

    changeChild("待機");
}

void AnimalRoam::changeToMove() {
    sead::Vector3f target_pos;
    if (*mIsSendGoalPos_s)
        getMoveTargetPos(&target_pos);
    else
        target_pos.set(std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                       std::numeric_limits<f32>::quiet_NaN());

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("移動", &params);
}

bool AnimalRoam::shouldRequestMove() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh || !(mWaitTimer.value <= sead::Mathf::epsilon()))
        return false;

    if (!hasPathToGoal() && (nav_mesh->mFlags.load() & cNavMeshQueryPendingFlags) == 0) {
        if (isCurrentChild("待機"))
            return true;
    }

    const f32 frames = mFramesStuckOnTerrain_a ? *mFramesStuckOnTerrain_a : -1.0f;
    if (frames >= *mFramesStuckOnTerrainAction_s) {
        nav_mesh->resetSearchResult();
        return true;
    }

    return false;
}

bool AnimalRoam::hasPathToGoal() {
    if (!AnimalRndMove::hasPathToGoal())
        return false;

    if (!*mCheckLOS_s)
        return true;

    return uking::act::checkNavMeshLineOfSightForCharacterMaybe(
        nullptr, mActor->getNavMeshCharacter(), mActor->getNavMeshCharacter()->getSearchGoalPos(),
        10.0f);
}

// NON_MATCHING: the compiler clears the 32-bit flag argument with a narrower write; the argument
// value is unchanged.
bool AnimalRoam::shouldStartMove() {
    if (!isCurrentChild("待機"))
        return false;

    if (!hasPathToGoal())
        return false;

    if (!*mCheckValidStartPos_s)
        return true;

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    sead::Vector3f pos = mActor->getMtx().getTranslation();
    return uking::act::isNavMeshFaceTraversableAtPos(
        nav_mesh->getSearchRadius() * nav_mesh->getSearchRadiusScale(), 0, nav_mesh, &pos);
}

bool AnimalRoam::getMoveTargetPos(sead::Vector3f* out) {
    if (!out)
        return false;

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    nav_mesh->mCS.lock();
    out->set(nav_mesh->getSearchGoalPos());
    nav_mesh->mCS.unlock();
    return true;
}

// NON_MATCHING: register allocation and operand order in the inlined vector rotation and
// normalisation differ; the computed directions are identical.
bool AnimalRoam::requestMoveInDir(const sead::Vector3f*) {
    auto* rideable = mActor->getRideableUnchecked();
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const sead::Vector3f forward = mActor->getMtx().getBase(2);

    const f32 dx = mStartPos.x - actor_pos.x;
    const f32 dz = mStartPos.z - actor_pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    sead::Vector3f dir;
    if (dist > *mLimitRadius_s * 0.9f) {
        dir.set(mStartPos.x - actor_pos.x, 0.0f, mStartPos.z - actor_pos.z);
        dir.normalize();
    } else if (dist > *mLimitRadius_s * 0.55f) {
        sead::Vector3f to_start(mStartPos.x - actor_pos.x, 0.0f, mStartPos.z - actor_pos.z);
        to_start.normalize();

        sead::Vector3f blended(to_start.x + forward.x, 0.0f, to_start.z + forward.z);
        blended.normalize();

        if (blended.isNan() || blended == sead::Vector3f(0.0f, 0.0f, 0.0f)) {
            const f32 angle = sead::Mathf::deg2rad(mSearchRetryCount * 15.0f + 45.0f);
            const f32 rand_angle = 2.0f * angle * sead::GlobalRandom::instance()->getF32() - angle;

            sead::Matrix33f rot;
            rot.makeR(sead::Vector3f(0.0f, rand_angle, 0.0f));
            dir = rot * to_start;
            dir.normalize();
        } else {
            dir = blended;
        }
    } else {
        const f32 angle = sead::Mathf::deg2rad(mSearchRetryCount * 30.0f + 60.0f);
        const f32 rand_angle = 2.0f * angle * sead::GlobalRandom::instance()->getF32() - angle;

        sead::Matrix33f rot;
        rot.makeR(sead::Vector3f(0.0f, rand_angle, 0.0f));
        dir = rot * forward;
        dir.normalize();
    }

    if (rideable)
        rideable->mMoveDir = dir;

    auto* nav_mesh = mActor->getNavMeshCharacter();
    f32 search_radius = 150.0f;
    if (nav_mesh && (nav_mesh->getNavMeshInfo() & 0xffff) != 0x17)
        search_radius = 10.0f;
    mWaitTimer.reset(search_radius);

    return AnimalRndMove::requestMoveInDir(&dir);
}

}  // namespace uking::ai

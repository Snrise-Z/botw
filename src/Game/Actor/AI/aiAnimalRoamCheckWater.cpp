#include "Game/Actor/AI/aiAnimalRoamCheckWater.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {
/// Bits of NavMeshCharacter::mFlags that are set while a nav mesh query is pending.
constexpr u32 cNavMeshQueryPendingFlags = 0x1000 | 0x40000;

/// The nav mesh search has completed and produced a result.
constexpr u8 cSearchResultState = 1;

/// How far above the position the ground check ray starts.
constexpr f32 cGroundCheckRayStartHeight = 3.0f;
/// How far below the start point the ground check ray reaches.
constexpr f32 cGroundCheckRayLength = 7.0f;
/// The terrain height used when no terrain height could be determined.
constexpr f32 cDefaultTerrainHeight = -10000.0f;
/// How much the goal position may move before the target position is considered stale.
constexpr f32 cTargetPosTolerance = 0.01f;
}  // namespace

AnimalRoamCheckWater::AnimalRoamCheckWater(const InitArg& arg) : AnimalRoam(arg) {}

AnimalRoamCheckWater::~AnimalRoamCheckWater() = default;

bool AnimalRoamCheckWater::init_(sead::Heap* heap) {
    return AnimalRoam::init_(heap);
}

void AnimalRoamCheckWater::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalRoam::enter_(params);
    mIsTargetPosValid = false;
}

void AnimalRoamCheckWater::leave_() {
    AnimalRoam::leave_();
}

void AnimalRoamCheckWater::loadParams_() {
    AnimalRoam::loadParams_();
    getStaticParam(&mWaterLevelLimitLower_s, "WaterLevelLimitLower");
    getStaticParam(&mWaterLevelLimitUpper_s, "WaterLevelLimitUpper");
}

void AnimalRoamCheckWater::calc_() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (mIsTargetPosValid) {
        const sead::Vector3f& goal_pos = nav_mesh->getSearchGoalPos();
        if (!goal_pos.isNan() && !goal_pos.equals(mTargetPos, cTargetPosTolerance)) {
            mIsTargetPosValid = false;
            mActor->getNavMeshCharacter()->resetSearchResult();
            mActor->getNavMeshCharacter()->resetSearchPositions();
        }
    }

    AnimalRoam::calc_();
}

bool AnimalRoamCheckWater::requestMoveInDir(const sead::Vector3f* dir) {
    mIsTargetPosValid = false;
    mActor->getNavMeshCharacter()->resetSearchResult();
    mActor->getNavMeshCharacter()->resetSearchPositions();
    return AnimalRoam::requestMoveInDir(dir);
}

bool AnimalRoamCheckWater::shouldRequestMove() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    if (AnimalRoam::shouldRequestMove()) {
        mIsTargetPosValid = false;
        return true;
    }

    if (!hasPathToGoal())
        return false;

    if (mIsTargetPosValid)
        return false;

    const f32 height =
        getWaterOrGroundHeightAtPos(nav_mesh->getSearchGoalPos(), cGroundCheckRayLength);
    if (*mWaterLevelLimitLower_s <= height && *mWaterLevelLimitUpper_s >= height) {
        mIsTargetPosValid = true;
        mTargetPos = nav_mesh->getSearchGoalPos();
        return false;
    }

    mIsTargetPosValid = false;
    return true;
}

f32 AnimalRoamCheckWater::getWaterOrGroundHeightAtPos(const sead::Vector3f& pos, f32 ray_length) {
    f32 water_height = 0.0f;
    if (!uking::act::getWaterHeight(&water_height, pos))
        return 0.0f;

    const sead::Vector3f from = pos + sead::Vector3f(0.0f, cGroundCheckRayStartHeight, 0.0f);
    const sead::Vector3f to = from - sead::Vector3f(0.0f, ray_length, 0.0f);

    sead::Vector3f hit_pos;
    f32 ground_height;
    if (uking::act::raycastEntityGroundWithYOffset(from, to, 0, &hit_pos, nullptr, nullptr, 0.0f)) {
        ground_height = hit_pos.y;
    } else {
        f32 terrain_height = cDefaultTerrainHeight;
        uking::act::getTerrainHeight(&terrain_height, pos);
        ground_height = sead::Mathf::max(pos.y, terrain_height);
    }

    return water_height - ground_height;
}

bool AnimalRoamCheckWater::shouldStartMove() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    if (!AnimalRoam::shouldStartMove())
        return false;

    if (nav_mesh->mFlags.load() & cNavMeshQueryPendingFlags)
        return false;

    return mIsTargetPosValid;
}

bool AnimalRoamCheckWater::getMoveTargetPos(sead::Vector3f* out) {
    if (!out)
        return false;

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    if (nav_mesh->getState() != cSearchResultState)
        return false;

    out->set(mTargetPos);
    return true;
}

}  // namespace uking::ai

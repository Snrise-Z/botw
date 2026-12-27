#include "Game/Actor/AI/aiAnimalRndMove.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadQuat.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

AnimalRndMove::AnimalRndMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalRndMove::~AnimalRndMove() = default;

bool AnimalRndMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AnimalRndMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mSearchRetryCount = 0;
    mUseTerritory = true;
    if (auto* nav_mesh = mActor->getNavMeshCharacter())
        nav_mesh->setGoalDistanceTolerance(0.5f);
}

void AnimalRndMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalRndMove::calc_() {}

void AnimalRndMove::loadParams_() {
    getStaticParam(&mSearchNextPathRadius_s, "SearchNextPathRadius");
    getStaticParam(&mRadiusLimit_s, "RadiusLimit");
    getStaticParam(&mForwardDirDistCoefficient_s, "ForwardDirDistCoefficient");
    getStaticParam(&mDirRandomMinRatio_s, "DirRandomMinRatio");
    getStaticParam(&mDirRangeAngle_s, "DirRangeAngle");
    getStaticParam(&mRejectDistRatio_s, "RejectDistRatio");
    getStaticParam(&mContinueAddSearchAngle_s, "ContinueAddSearchAngle");
    getStaticParam(&mContinueReduceDistRatio_s, "ContinueReduceDistRatio");
    getStaticParam(&mContinueReduceRejectDistRatio_s, "ContinueReduceRejectDistRatio");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getMapUnitParam(&mEnableNoEntryAreaCheck_m, "EnableNoEntryAreaCheck");
    getAITreeVariable(&mFramesStuckOnTerrain_a, "FramesStuckOnTerrain");
    getAITreeVariable(&mIsStuckOnTerrain_a, "IsStuckOnTerrain");
}

namespace {

// Bias the direction home towards the animal's facing by at most 60 degrees. The cross
// product is scaled by the ratio of the sines before constructing the half-angle rotation.
void biasHomeDirection(sead::Vector3f& dir, const sead::Vector3f& forward) {
    const f32 dot = dir.dot(forward);
    if (dot + 1.0f <= sead::Mathf::epsilon())
        return;

    constexpr f32 cos_limit = 0.49999997f;
    constexpr f32 sin_limit = 0.86602545f;
    constexpr f32 cos_half_limit = 0.8660254f;
    const auto axis = dir.cross(forward);
    f32 scale;
    f32 w;
    if (dot < cos_limit) {
        constexpr f32 inv_length = 1.0f / (2.0f * cos_half_limit);
        scale = (sin_limit / sead::Mathf::sqrt(1.0f - dot * dot)) * inv_length;
        w = cos_half_limit;
    } else {
        const f32 length = sead::Mathf::sqrt(2.0f * (dot + 1.0f));
        scale = 1.0f / length;
        w = length * 0.5f;
    }
    auto rotated = dir;
    rotated.rotate(sead::Quatf(w, axis.x * scale, axis.y * scale, axis.z * scale));
    rotated.y = 0.0f;
    if (rotated.normalize() != 0.0f)
        dir = rotated;
}

}  // namespace

// NON_MATCHING: The compiler combines the two state comparisons and keeps the fallback
// home direction in floating-point registers through the limited rotation.
bool AnimalRndMove::requestMoveInDir(const sead::Vector3f* dir) {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    f32 radius = *mRadiusLimit_s;
    f32 angle = *mDirRangeAngle_s;
    f32 reject_ratio = *mRejectDistRatio_s;
    if (mSearchRetryCount > 0) {
        if (nav_mesh->getState() == 2)
            mSearchRetryCount = 0;
        angle += *mContinueAddSearchAngle_s * mSearchRetryCount;
        if (angle > sead::Mathf::pi2())
            angle = sead::Mathf::pi2();
        radius *= sead::Mathf::pow(*mContinueReduceDistRatio_s, mSearchRetryCount);
        reject_ratio *= sead::Mathf::pow(*mContinueReduceRejectDistRatio_s, mSearchRetryCount);
    }
    ++mSearchRetryCount;

    auto direction = mActor->getMtx().getBase(2);
    if (dir)
        direction = *dir;
    const u8 state = nav_mesh->getState();
    if (state == 4 || state == 5)
        nav_mesh->setGoalPosFlag();

    if (*mTerritoryArea_m > 0.0f && mUseTerritory) {
        sead::Vector3f home;
        mActor->getHomePos(&home);
        const auto pos = mActor->getMtx().getTranslation();
        const sead::Vector2f delta(home.x - pos.x, home.z - pos.z);
        if (delta.length() > *mTerritoryArea_m * 0.7f) {
            auto home_dir = home - pos;
            home_dir.y = 0.0f;
            if (home_dir.normalize() == 0.0f) {
                home_dir = mActor->getMtx().getBase(2);
                home_dir.y = 0.0f;
                if (home_dir.normalize() == 0.0f)
                    home_dir = sead::Vector3f::ez;
            }
            biasHomeDirection(home_dir, mActor->getMtx().getBase(2));
            direction = home_dir;
            reject_ratio = 0.6f;
            angle = sead::Mathf::deg2rad(150.0f);
        }
        radius = sead::Mathf::min(radius, *mTerritoryArea_m);
    }
    return act::setRandomNavMeshMoveTargets(angle, radius, *mDirRandomMinRatio_s,
                                            *mForwardDirDistCoefficient_s, reject_ratio, mActor,
                                            &direction);
}

bool AnimalRndMove::hasPathToGoal() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (nav_mesh && nav_mesh->getState() == 1)
        return true;
    return false;
}

// NON_MATCHING: The compiler squares the home radius after the distance calculation
// instead of interleaving the two calculations under the lock.
bool AnimalRndMove::isGoalOutsideHomeRadiusOrNearSelf() const {
    f32 radius = *mSearchNextPathRadius_s;
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (radius < sead::Mathf::epsilon() || !nav_mesh)
        return false;

    const f32 territory = *mTerritoryArea_m;
    if (territory > 0.0f && mUseTerritory) {
        sead::Vector3f home;
        mActor->getHomePos(&home);
        nav_mesh->mCS.lock();
        const auto& goal = nav_mesh->getSearchGoalPos();
        if (goal.isNan()) {
            nav_mesh->mCS.unlock();
            return true;
        }
        const bool inside = (goal - home).squaredLength() < sead::Mathf::square(territory * 1.1f);
        nav_mesh->mCS.unlock();
        if (!inside)
            return true;
        radius = sead::Mathf::min(radius, territory * 0.4f);
    }

    const auto pos = mActor->getMtx().getTranslation();
    nav_mesh->mCS.lock();
    const auto& goal = nav_mesh->getSearchGoalPos();
    const bool near = !goal.isNan() && (goal - pos).squaredLength() < radius * radius;
    nav_mesh->mCS.unlock();
    return near;
}

bool AnimalRndMove::isInNoEntryArea(const sead::Vector3f& pos) const {
    return *mEnableNoEntryAreaCheck_m && act::isNonDomesticNonAutoPlacementAnimalMaybe(mActor, pos);
}

}  // namespace uking::ai

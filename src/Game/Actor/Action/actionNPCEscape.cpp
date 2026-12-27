#include "Game/Actor/Action/actionNPCEscape.h"

#include <limits>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

NPCEscape::NPCEscape(const InitArg& arg) : RandomMoveAction(arg) {}

NPCEscape::~NPCEscape() = default;

bool NPCEscape::init_(sead::Heap* heap) {
    mNPC = sead::DynamicCast<act::NPC>(mActor);
    return true;
}

void NPCEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 max_distance = *mMaxDistance_s;
    const f32 min_distance = *mMinDistance_s;
    const f32 angular_range = *mAngularRange_s;
    RandomMoveAction::enter_(params);
    mEscapeTimer.reset(300.0f);
    mActor->getMtx().getTranslation(mStartPos);

    auto away = mStartPos - *mTargetPos_d;
    away.y = 0.0f;
    away.normalize();
    const auto relative_velocity = *mTargetVel_d - mActor->getVelocity();
    sead::Vector3f approach;
    ksys::util::projectOnNormal(&approach, relative_velocity, away);
    approach.y = 0.0f;
    const f32 dot = approach.dot(away);
    const f32 angle = sead::Mathf::atan2(approach.cross(away).length(), dot);
    bool found = false;
    if (angle < sead::Mathf::deg2rad(90.0f) && approach.length() > *mVerticalEscapeSpeed_s) {
        // Sidestep a rapidly approaching threat instead of trying to outrun it.
        auto side = away;
        const bool clockwise = away.cross(*mTargetVel_d).y >= 0.0f;
        const f32 spread = sead::Mathf::deg2rad(5.0f);
        const f32 jitter = sead::GlobalRandom::instance()->getF32Range(-spread, spread);
        const f32 yaw =
            jitter - (clockwise ? sead::Mathf::deg2rad(90.0f) : sead::Mathf::deg2rad(-90.0f));
        sead::Matrix33f rotation;
        rotation.makeR({0.0f, yaw, 0.0f});
        side.mul(rotation);
        found = pickRandomEscapePoint(side, min_distance, 0.0f);
    } else {
        for (s32 i = 0; i < 100 && !found; ++i) {
            const f32 distance =
                sead::GlobalRandom::instance()->getF32Range(min_distance, max_distance);
            found = pickRandomEscapePoint(away, distance, angular_range);
        }
    }
    if (!found) {
        const f32 distance =
            sead::GlobalRandom::instance()->getF32Range(min_distance, max_distance);
        // The fallback passes a radian value to the same degree-based sampler.
        found = pickRandomEscapePoint(-away, distance, sead::Mathf::deg2rad(15.0f));
    }

    auto* nav = mActor->getNavMeshCharacter();
    if (!found || !nav) {
        setFailed();
        return;
    }
    nav->setGoalDistanceTolerance(5.0f);
    nav->setPathOptimizationDistance(std::numeric_limits<f32>::infinity());
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

// NON_MATCHING: The compiler loads the default search tolerance after the direction vector and
// schedules the target copy and query arguments differently.
bool NPCEscape::pickRandomEscapePoint(const sead::Vector3f& direction, f32 distance,
                                      f32 angular_range) {
    auto dir = direction;
    const f32 yaw = sead::GlobalRandom::instance()->getF32Range(-angular_range, angular_range);
    sead::Matrix33f rotation;
    rotation.makeR({0.0f, sead::Mathf::deg2rad(yaw), 0.0f});
    dir.mul(rotation);
    const auto candidate = mStartPos + dir * distance;
    if (*mTerritoryArea_m > 0.0f) {
        sead::Vector3f home;
        mActor->getHomePos(&home);
        const f32 dx = candidate.x - home.x;
        const f32 dz = candidate.z - home.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mTerritoryArea_m)
            return false;
    }
    mEscapePos = candidate;
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return false;
    ksys::phys::NavMeshLineOfSightRequest request;
    request.mTarget = mEscapePos;
    // An unregistered character uses the application manager passed to NavMeshCharacter::init.
    auto* havok = nav->mHavokAI ? nav->mHavokAI : ksys::phys::HavokAI::instance();
    return havok->queryNavMeshLineOfSight(nav, request, nullptr);
}

void NPCEscape::updateSwimFormAndPlayAS() {
    if (!mNPC)
        return;

    const bool swimming = mNPC->mFlags & (1 << 27);
    auto* controller = mActor->getCharacterController();
    auto* physics = mActor->getPhysics();
    if (swimming) {
        if (controller && physics) {
            const s32 idx = physics->findFormIdx("Swimming");
            if (idx >= 0)
                controller->setForm(idx);
        }
        playAS("Swim_Escape", true, 0, 0, -1.0f);
    } else {
        if (controller && physics) {
            const s32 idx = physics->findFormIdx("Standing");
            if (idx >= 0)
                controller->setForm(idx);
        }
        playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
    }
}

void NPCEscape::leave_() {
    auto* controller = mActor->getCharacterController();
    auto* physics = mActor->getPhysics();
    if (controller && physics) {
        const s32 idx = physics->findFormIdx("Standing");
        if (idx >= 0)
            controller->setForm(idx);
    }
    RandomMoveAction::leave_();
}

s32 NPCEscape::collectTargetPosCandidates(TargetPosCandidateList* list,
                                          ksys::phys::NavMeshCharacter* nav_mesh) {
    list->add(mEscapePos);
    return -1;
}

void NPCEscape::loadParams_() {
    RandomMoveAction::loadParams_();
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mStopTime_s, "StopTime");
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mMinDistance_s, "MinDistance");
    getStaticParam(&mAngularRange_s, "AngularRange");
    getStaticParam(&mVerticalEscapeSpeed_s, "VerticalEscapeSpeed");
    getStaticParam(&mIsTurnToTargetPos_s, "IsTurnToTargetPos");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

void NPCEscape::calc_() {
    RandomMoveAction::calc_();
}

}  // namespace uking::action

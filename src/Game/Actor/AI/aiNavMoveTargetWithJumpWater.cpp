#include "Game/Actor/AI/aiNavMoveTargetWithJumpWater.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

NavMoveTargetWithJumpWater::NavMoveTargetWithJumpWater(const InitArg& arg) : NavMoveTarget(arg) {}

NavMoveTargetWithJumpWater::~NavMoveTargetWithJumpWater() = default;

bool NavMoveTargetWithJumpWater::init_(sead::Heap* heap) {
    return NavMoveTarget::init_(heap);
}

void NavMoveTargetWithJumpWater::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMoveTarget::enter_(params);
}

// NON_MATCHING: The parameter pack and the two look-ahead positions swap stack slots.
void NavMoveTargetWithJumpWater::calc_() {
    NavMoveTarget::calc_();
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;
    if (!isCurrentChild("移動") && !isCurrentChild("直進"))
        return;

    f32 distance = *mWaterCheckDist_s;
    if (distance < 0.0f)
        distance = *mJumpDist_s;
    sead::Vector3f check_pos;
    calcLookAheadPos(&check_pos, distance);
    if (!shouldJumpAtPos(check_pos))
        return;

    sead::Vector3f target;
    calcLookAheadPos(&target, *mJumpDist_s);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("ジャンプ", &pack);
}

inline bool NavMoveTargetWithJumpWater::isInDeepWater() const {
    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 pos_y = mActor->getMtx().getTranslation().y;
        depth = mActor->getWaterSurfaceY() - pos_y;
    }
    return depth >= *mInWaterDepth_s;
}

// NON_MATCHING: The two exit paths duplicate the depth check and compare before face destruction.
bool NavMoveTargetWithJumpWater::shouldJumpAtPos(const sead::Vector3f& pos) const {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    const auto leaves_deep_water = [&](s32 water_type, f32 radius) {
        auto face = ksys::phys::HavokAI::instance()->queryNavMeshLineOfSight(nullptr, pos, radius);
        if (!face.isValid())
            return false;
        if (ksys::phys::getNavMeshFaceType(&face) != water_type)
            return true;
        f32 depth;
        if (!calcWaterSurfaceDrop(&depth, pos) || depth >= *mInWaterDepth_s)
            return false;
        return true;
    };

    const u16 type = nav_mesh->getNavMeshInfo() & 0xffff;
    if (type == 6 && isInDeepWater())
        return leaves_deep_water(6, 1.0f);
    if (*mIsCheckDamage_s && type == 7 && isInDeepWater()) {
        if (!mActor)
            return false;
        return leaves_deep_water(7, mActor->getWaterSurfaceY() + 0.5f);
    }

    auto face = ksys::phys::HavokAI::instance()->queryNavMeshLineOfSight(nullptr, pos, 1.0f);
    if (!face.isValid() || ksys::phys::getNavMeshFaceType(&face) != 6)
        return false;
    f32 depth;
    return !calcWaterSurfaceDrop(&depth, pos) || depth >= *mInWaterDepth_s;
}

static sead::Vector3f getUpDir(ksys::act::Actor* actor) {
    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    auto up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

// NON_MATCHING: The normalized components are scheduled differently and X/Y stores are split.
void NavMoveTargetWithJumpWater::calcLookAheadPos(sead::Vector3f* out, f32 distance) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    out->set(pos);
    sead::Vector3f dir;
    auto* nav_mesh = isCurrentChild("直進") ? nullptr : mActor->getNavMeshCharacter();
    if (nav_mesh) {
        nav_mesh->mCS.lock();
        dir.set(nav_mesh->getSearchDirection());
        nav_mesh->mCS.unlock();
    } else {
        dir = *getTargetPos() - pos;
    }

    ksys::util::projectOnPlane(&dir, dir, getUpDir(mActor));
    dir.normalize();
    *out = dir * distance + *out;
}

void NavMoveTargetWithJumpWater::leave_() {
    NavMoveTarget::leave_();
}

void NavMoveTargetWithJumpWater::loadParams_() {
    NavMoveTarget::loadParams_();
    getStaticParam(&mJumpDist_s, "JumpDist");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mWaterCheckDist_s, "WaterCheckDist");
    getStaticParam(&mIsCheckDamage_s, "IsCheckDamage");
}

bool NavMoveTargetWithJumpWater::isTargetReachable() {
    auto* actor = mActor;
    if (!actor)
        return false;
    if (isInDeepWater())
        return act::checkNavMeshLineOfSightFromActorToTarget(actor, getTargetPos(), nullptr, 3.0f);
    return NavMoveTarget::isTargetReachable();
}

}  // namespace uking::ai

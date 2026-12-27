#include "Game/Actor/AI/aiNavMoveNearTarget.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

NavMoveNearTarget::NavMoveNearTarget(const InitArg& arg) : NavMoveTarget(arg) {}

NavMoveNearTarget::~NavMoveNearTarget() = default;

bool NavMoveNearTarget::init_(sead::Heap* heap) {
    return NavMoveTarget::init_(heap);
}

void NavMoveNearTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mApproachPos = *mTargetPos_d;
    copyTargetPos(nullptr);
    NavMoveTarget::enter_(params);
}

void NavMoveNearTarget::calc_() {
    if (isCurrentChild("直進"))
        copyTargetPos(nullptr);

    if (getCurrentChild()->isFinished() && isCurrentChild("直進")) {
        setFinished();
        return;
    }
    if (getCurrentChild()->isChangeable() && (isCurrentChild("直進") || isCurrentChild("移動")) &&
        isTargetWithinReach()) {
        setFinished();
        return;
    }
    NavMoveTarget::calc_();
}

void NavMoveNearTarget::leave_() {
    NavMoveTarget::leave_();
}

void NavMoveNearTarget::loadParams_() {
    NavMoveTarget::loadParams_();
    getStaticParam(&mTargetVMax_s, "TargetVMax");
    getStaticParam(&mTargetVMin_s, "TargetVMin");
}

sead::Vector3f* NavMoveNearTarget::getTargetPos() {
    return &mApproachPos;
}

// NON_MATCHING: The validity test short-circuits the height checks instead of being combined
// with their result. The query may leave pos unwritten only when it returns an invalid face;
// in either case the face is released before the cached position is read or changed.
void NavMoveNearTarget::copyTargetPos(sead::Vector3f* out) {
    f32 distance = 0.0f;
    if (!getApproachDist(&distance))
        return;

    sead::Vector3f pos;
    auto* ai = ksys::phys::HavokAI::instance();
    if (ai->queryNavMeshLineOfSight(&pos, *mTargetPos_d, distance).isValid()) {
        const f32 height = mTargetPos_d->y - pos.y;
        if (*mTargetVMin_s <= height && height < *mTargetVMax_s) {
            mApproachPos = pos;
            if (out)
                out->set(pos);
            return;
        }
    }
    if (out)
        out->set(mApproachPos);
}

bool NavMoveNearTarget::getApproachDist(f32* distance) {
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return false;
    const f32 range = act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    const f32 radius = nav->getSearchRadius() * nav->getSearchRadiusScale();
    const f32 approach = sead::Mathf::max(range, radius);
    *distance = *mReachTargetArea_s + approach;
    return true;
}

}  // namespace uking::ai

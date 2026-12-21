#include "Game/Actor/AI/aiFlyMoveToTarget.h"

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryResult.h"

namespace uking::ai {

// NON_MATCHING: codegen differences only: the stores that initialise the waypoint ring buffer are
// merged into wider stores and ordered differently; every field ends up with the same value.
FlyMoveToTarget::FlyMoveToTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

FlyMoveToTarget::~FlyMoveToTarget() = default;

bool FlyMoveToTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen differences only: the stores for the timer rate and the fail counter are
// merged into one wide store, and the loads and stores for the target position are scheduled
// differently; the same values are written to the same fields.
void FlyMoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mFailCount = 0;
    mWaypointStart = 0;
    mWaypointNum = 0;
    mTargetPosReachable = false;
    mTimer.reset(0.0f, 1.0f);
    mTargetPos.set(mTargetPos_d->x, mTargetPos_d->y + *mOffsetHeight_s, mTargetPos_d->z);
    selectMoveChild();
}

void FlyMoveToTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: codegen differences only: the position temporaries are assigned different stack
// slots (the original reuses the slots of temporaries that are already dead), some vector copies
// are merged into wide stores and the order in which independent stores are emitted differs.
// The calls, conditions and stored values are identical.
void FlyMoveToTarget::selectMoveChild() {
    sead::Vector3f target_pos;
    calcTargetPos(&target_pos);

    const bool hit = uking::act::raycastEntityGroundObjectRopeWithYOffset(
        mActor->getMtx().getTranslation(), target_pos, 0, nullptr, nullptr, nullptr, 0.0f);
    mTargetPosReachable = !hit;
    if (!hit) {
        changeToTargetPosMove();
        return;
    }

    if (mWaypointNum != 0) {
        changeToWaypointMove();
        return;
    }

    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (nav_mesh == nullptr) {
        changeChild("待機", nullptr);
        return;
    }

    nav_mesh->mCS.lock();
    if ((nav_mesh->mNavMeshInfo & 0xffff) != 0x17) {
        const f32 nav_mesh_height = nav_mesh->mNavMeshPos.y;
        nav_mesh->mCS.unlock();
        if (mActor->getMtx().getTranslation().y > nav_mesh_height + 1.0f)
            changeToDescend(nav_mesh_height + 1.0f);
        else
            changeToNavMeshMove();
        return;
    }
    nav_mesh->mCS.unlock();

    // The actor is over a usable nav mesh: look for the ground below it so it can descend to it.
    // `pos` is where the actor wants to go: the ground hit position, or the end of the ray when
    // nothing was hit.
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f pos = actor_pos;
    sead::Vector3f start_pos = actor_pos;
    start_pos.y += 3.0f;
    sead::Vector3f end_pos = actor_pos;
    end_pos.y -= 10.0f;

    sead::Vector3f hit_pos;
    if (uking::act::raycastEntityGroundAndWaterWithYOffset(start_pos, end_pos, &hit_pos, nullptr,
                                                           nullptr, 0.0f))
        pos = hit_pos;
    else
        pos = end_pos;

    bool has_ground;
    {
        auto result = ksys::phys::HavokAI::instance()->queryNavMeshLineOfSight(&end_pos, pos, 0.5f);
        has_ground = result.isValid();
    }

    if (has_ground)
        changeToDescend(end_pos.y + 1.0f);
    else if (actor_pos.y < mTargetPos_d->y + *mOffsetHeight_s)
        changeChild("上昇", nullptr);
    else
        changeToDescend(pos.y);
}

// NON_MATCHING: codegen differences only: some vector copies are merged into wide stores and the
// increment of the fail counter is ordered before the flag stores; the calls, conditions and
// stored values are identical.
void FlyMoveToTarget::calc_() {
    auto* child = getCurrentChild();

    // The waypoints are refreshed every 15 seconds, except while the actor is already on a
    // long-range move.
    if (!isCurrentChild("遠距離移動") && mTimer.value >= 15.0f) {
        updateWaypoints();
        mTimer.reset(0.0f, 1.0f);
    } else {
        mTimer.update();
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("目標位置移動")) {
            if (child->isFinished()) {
                mFailCount = 0;
                setFinished();
                return;
            }

            mTargetPosReachable = false;
            mWaypointStart = 0;
            mWaypointNum = 0;
            ++mFailCount;
            if (*mMoveFailCount_s > 0 && mFailCount >= *mMoveFailCount_s) {
                setFailed();
                return;
            }
            changeChild("見回し", nullptr);
            return;
        }

        if (isCurrentChild("経由点移動")) {
            if (mWaypointNum > 0) {
                mWaypointStart = mWaypointStart + 1 >= mWaypointCapacity ? 0 : mWaypointStart + 1;
                --mWaypointNum;
            }
            // The waypoint move failed, so the actor starts over from the first waypoint.
            if (child->isFailed()) {
                mWaypointStart = 0;
                mWaypointNum = 0;
            }

            const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
            sead::Vector3f target_pos;
            calcTargetPos(&target_pos);
            const bool hit = uking::act::raycastEntityGroundObjectRopeWithYOffset(
                actor_pos, target_pos, 0, nullptr, nullptr, nullptr, 0.0f);
            mTargetPosReachable = !hit;
            if (!hit)
                changeToTargetPosMove();
            else if (mWaypointNum != 0)
                changeToWaypointMove();
            else
                changeChild("見回し", nullptr);
            return;
        }

        if (isCurrentChild("上昇")) {
            if (calcDistanceToTargetPos() > *mFarDist_s)
                changeToLongRangeMoveChild();
            else
                changeChild("見回し", nullptr);
            return;
        }

        if (isCurrentChild("下降")) {
            auto* nav_mesh = mActor->getNavMeshCharacter();
            if (nav_mesh != nullptr && (nav_mesh->mNavMeshInfo & 0xffff) != 0x17)
                changeToNavMeshMove();
            else
                changeChild("見回し", nullptr);
            return;
        }

        if (isCurrentChild("遠距離移動")) {
            if (child->isFinished())
                selectMoveChild();
            else
                changeChild("上昇", nullptr);
            return;
        }

        if (isCurrentChild("見回し")) {
            changeChild("待機", nullptr);
            return;
        }

        if (isCurrentChild("ナビメッシュ移動")) {
            if (child->isFinished())
                setFinished();
            else
                changeChild("上昇", nullptr);
            return;
        }

        if (isCurrentChild("待機"))
            setFailed();
        return;
    }

    if (child->isChangeable()) {
        if (isCurrentChild("目標位置移動")) {
            if (!mTargetPosReachable) {
                if (mWaypointNum != 0)
                    changeToWaypointMove();
                else
                    changeChild("見回し", nullptr);
                return;
            }
        } else if (mTargetPosReachable) {
            changeToTargetPosMove();
            return;
        }

        if (isCurrentChild("遠距離移動")) {
            if (calcDistanceToTargetPos() > *mOutDist_s)
                setFailed();
        } else if (!isCurrentChild("上昇") && !isCurrentChild("下降") &&
                   !isCurrentChild("ナビメッシュ移動")) {
            if (calcDistanceToTargetPos() > *mFarDist_s)
                changeToLongRangeMoveChild();
        }
    }

    if (isCurrentChild("目標位置移動")) {
        sead::Vector3f target_pos;
        calcTargetPos(&target_pos);
        child->setDynamicParam(target_pos, "TargetPos");
    }
}

// NON_MATCHING: codegen differences only: the position temporaries are assigned the other stack
// slots, the comparison of the distance to the last waypoint branches the other way around, the
// new waypoint is copied with wider stores and stored in a different order, and the counter of
// stored waypoints is updated in a different order; the calls, conditions and stored values are
// identical.
void FlyMoveToTarget::updateWaypoints() {
    const sead::Vector3f target_pos = getTargetPos();

    const bool hit = uking::act::raycastEntityGroundObjectRopeWithYOffset(
        mActor->getMtx().getTranslation(), getTargetPos(), 0, nullptr, nullptr, nullptr, 0.0f);
    mTargetPosReachable = !hit;
    if (!hit) {
        if (isCurrentChild("目標位置移動"))
            getCurrentWaypoint() = target_pos;
        return;
    }

    if (mWaypointNum == 0 || mWaypointNum >= mWaypointCapacity)
        return;

    if ((getLastWaypoint() - target_pos).length() <= 0.5f)
        return;

    if (uking::act::raycastEntityGroundObjectRopeWithYOffset(getLastWaypoint(), target_pos, 0,
                                                             nullptr, nullptr, nullptr, 0.0f))
        return;

    if (mWaypointNum >= mWaypointCapacity)
        return;

    s32 idx = mWaypointStart + mWaypointNum;
    if (idx >= mWaypointCapacity)
        idx -= mWaypointCapacity;
    mWaypoints[idx] = target_pos;
    ++mWaypointNum;
}

void FlyMoveToTarget::changeToTargetPosMove() {
    sead::Vector3f pos;
    calcTargetPos(&pos);

    mWaypointStart = 0;
    mWaypointNum = 0;
    if (mWaypointCapacity > 0) {
        mWaypointNum = 1;
        mWaypoints[0] = pos;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("目標位置移動", &pack);
}

void FlyMoveToTarget::changeToWaypointMove() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(getCurrentWaypoint(), "TargetPos", -1);
    changeChild("経由点移動", &pack);
}

void FlyMoveToTarget::changeToLongRangeMoveChild() {
    sead::Vector3f pos;
    calcTargetPos(&pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("遠距離移動", &pack);
}

void FlyMoveToTarget::changeToNavMeshMove() {
    sead::Vector3f pos;
    calcTargetPos(&pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("ナビメッシュ移動", &pack);
}

void FlyMoveToTarget::changeToDescend(f32 target_height) {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    const sead::Vector3f pos{actor_pos.x, target_height, actor_pos.z};

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    pack.addFloat(target_height, "TargetHeight", -1);
    changeChild("下降", &pack);
}

void FlyMoveToTarget::loadParams_() {
    getStaticParam(&mMoveFailCount_s, "MoveFailCount");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai

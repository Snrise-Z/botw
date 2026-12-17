#include "Game/Actor/AI/aiNavMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNavSearchControl.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

NavMove::NavMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NavMove::~NavMove() = default;

bool NavMove::init_(sead::Heap* heap) {
    requestEnemyNavSearchControl(mActor);
    return true;
}

void NavMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mSearchControl = getEnemyNavSearchControl(mActor);
    // The actor's nav mesh character is fetched but not used here.
    mActor->getNavMeshCharacter();
    if (initNavMeshQueryMaybe())
        searchTargetPos();
    else
        changeChild("見まわす", nullptr);
}

bool NavMove::initNavMeshQueryMaybe() {
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return false;

    if (!nav->mHavokAI)
        ksys::phys::HavokAI::instance()->unregisterCharacter(nav);

    if (!mSearchControl)
        return false;

    if (auto* impl = mSearchControl->getImpl())
        impl->setGoalDistanceTolerance(0.5f);

    return true;
}

void NavMove::leave_() {
    if (auto* control = mSearchControl) {
        if (auto* impl = control->getImpl())
            impl->resetSearchResult();
    }
}

s32 NavMove::getPathState() const {
    return mSearchControl ? mSearchControl->getState() : -1;
}

void NavMove::clearPathState() {
    if (mSearchControl)
        mSearchControl->setState(-1);
}

bool NavMove::getFoundPathPosLockedMaybe(sead::Vector3f* out) {
    auto* control = mSearchControl;
    if (!control)
        return false;

    auto* impl = control->getImpl();
    if (!impl)
        return false;

    if (control->getState() == -1)
        return false;

    impl->mCS.lock();
    out->set(impl->getSearchGoalPos());
    impl->mCS.unlock();
    return true;
}

bool NavMove::getFoundPathPos(sead::Vector3f* out) {
    auto* control = mSearchControl;
    if (!control)
        return false;

    if (control->getState() != 1)
        return false;

    auto* nav = mActor->getNavMeshCharacter();
    if (!nav)
        return false;

    const sead::Vector3f pos = nav->getSearchGoalPos();
    if (pos.isNan())
        return false;

    if (out)
        *out = pos;
    return true;
}

f32 NavMove::getReachDist() {
    return *mReachTargetArea_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

bool NavMove::isCurrentChildMove() {
    return isCurrentChild("移動");
}

bool NavMove::isCurrentChildGoStraight() {
    return isCurrentChild("直進");
}

bool NavMove::isCurrentChildGoStraightOrMove() {
    if (isCurrentChild("直進"))
        return true;
    return isCurrentChild("移動");
}

bool NavMove::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void NavMove::changeToLookAround() {
    changeChild("見まわす", nullptr);
}

void NavMove::changeToMove(const sead::Vector3f& pos) {
    clearPathState();
    mTargetPos = pos;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: the temporary parameter pack is placed at the top of the stack frame instead of
// the bottom, so the frame slots of the pack and of the direction/position temporaries are
// swapped (all other instructions are identical).
void NavMove::changeToMoveToTargetPos(const sead::Vector3f& pos) {
    clearPathState();
    if (mSearchControl) {
        if (auto* impl = mSearchControl->getImpl())
            impl->resetSearchResult();
    }

    mTargetPos = pos;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);

    // The actor goes straight if it is already moving, has no actor, or is facing the target.
    bool go_straight = isCurrentChild("移動") || !mActor;
    if (!go_straight) {
        const sead::Vector3f dir = mActor->getMtx().getBase(2);
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        go_straight =
            uking::act::isHorizontalDirWithinAngle(mTargetPos, actor_pos, dir, *mTurnStartAng_s);
    }

    if (go_straight)
        changeChild("直進", &pack);
    else
        changeChild("回転", &pack);
}

void NavMove::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ジャンプ")) {
            searchTargetPos();
            return;
        }
        if (isCurrentChild("見まわす")) {
            onLookAroundFinished();
            return;
        }
        if (isCurrentChild("回転")) {
            searchTargetPos();
            return;
        }
        if (isCurrentChild("直進") || isCurrentChild("移動")) {
            if (!mSearchControl || mSearchControl->getState() == -1) {
                onMoveFinished();
                return;
            }
        }
    }

    if (isCurrentChild("直進") || isCurrentChild("移動")) {
        if (!getCurrentChild()->isChangeable()) {
            updateTarget();
            return;
        }
        if (isCurrentChild("移動") && mSearchControl && mSearchControl->getState() == 3) {
            onMoveFinished();
            return;
        }

        sead::Vector3f pos;
        if (getFoundPathPos(&pos)) {
            changeToMove(pos);
            return;
        }
        if (mSearchControl && mSearchControl->getState() == 2) {
            changeChild("見まわす", nullptr);
            return;
        }
        updateTarget();
        return;
    }

    if (isCurrentChild("見まわす")) {
        sead::Vector3f pos;
        if (getFoundPathPos(&pos))
            changeToMove(pos);
    }
}

// NON_MATCHING: our build places the temporary target position before the reachable-candidate
// list instead of after it, which shifts the candidate list by 0x10 bytes, and it does not hoist
// the vtable lookup for findReachablePosInList above the list copy. The logic is identical.
void NavMove::searchTargetPos() {
    TargetPosList candidates;
    collectTargetPosCandidates(candidates);
    if (candidates.isEmpty()) {
        changeChild("見まわす", nullptr);
        return;
    }

    TargetPosList reachable;
    reachable.copyFrom(candidates);
    sead::Vector3f pos;
    if (findReachablePosInList(reachable, &pos)) {
        if (!isCurrentChild("直進"))
            changeToMoveToTargetPos(pos);
        return;
    }

    if (!isCurrentChild("直進") && !isCurrentChild("移動"))
        changeChild("見まわす", nullptr);

    TargetPosList path_candidates;
    path_candidates.copyFrom(candidates);
    requestPathToCandidates(path_candidates);
}

bool NavMove::findReachablePosInList(TargetPosList& candidates, sead::Vector3f* out) {
    for (auto it = candidates.begin(); it != candidates.end(); ++it) {
        if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &*it, nullptr, -1)) {
            *out = *it;
            return true;
        }
    }
    return false;
}

void NavMove::requestPathToCandidates(TargetPosList& candidates) {
    if (!mActor->getNavMeshCharacter())
        return;

    auto* control = mSearchControl;
    if (!control)
        return;

    auto* impl = control->getImpl();
    if (!impl)
        return;

    const sead::ObjList<sead::Vector3f>::iterator end = candidates.end();
    const sead::ObjList<sead::Vector3f>::iterator begin = candidates.begin();
    impl->setTargetPositions(begin, end);
    control->setState(0);
}

void NavMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mTurnStartAng_s, "TurnStartAng");
}

}  // namespace uking::ai

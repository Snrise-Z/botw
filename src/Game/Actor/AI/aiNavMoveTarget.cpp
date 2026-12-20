#include "Game/Actor/AI/aiNavMoveTarget.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actNavSearchControl.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryResult.h"

namespace uking::ai {

NavMoveTarget::~NavMoveTarget() = default;

bool NavMoveTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void NavMoveTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NavMoveTarget::loadParams_() {
    getStaticParam(&mVibrateCheckTime_s, "VibrateCheckTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mUseCharacterRadius_s, "UseCharacterRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateCheckerForAI_a, "RefPosVibrateCheckerForAI");
    getAITreeVariable(&mRefVelRotVibrateCheckerforAI_a, "RefVelRotVibrateCheckerforAI");
    getStaticParam(&mIsLastLineReachCheck_s, "IsLastLineReachCheck");
    getStaticParam(&mRotVibrateCheckTime_s, "RotVibrateCheckTime");
}

bool NavMoveTarget::isTargetWithinReach() {
    const sead::Vector3f target_pos = *getTargetPos();
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    sead::Vector3f dir = target_pos - actor_pos;
    // When the actor goes straight it only moves horizontally.
    if (isCurrentChild("直進"))
        dir.y = 0.0f;

    if (dir.length() <=
        *mReachTargetArea_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s))
        return true;

    return mSearchControl->getState() == 3;
}

// NON_MATCHING: codegen differences only: the redundant read of the nav search state is merged
// into a single read, two of the position temporaries are given one shared stack slot instead of
// two separate ones, one temporary is spilled to the stack, and the order of some independent
// stores differs. All calls, conditions and stored values are the same.
void NavMoveTarget::calc_() {
    if (!mSearchControl) {
        setFailed();
        return;
    }

    if (isFinished() || isFailed())
        return;

    // The vibrate checkers are only updated while the actor is supposed to move.
    bool is_moving = false;
    if (isCurrentChild("直進") || isCurrentChild("移動")) {
        updateVibrateChecker();
        if (isVibrateDetected())
            setFailed();

        is_moving = true;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        // The child that was moving is done: either something else took over or the move failed.
        if (isCurrentChild("ジャンプ") || isCurrentChild("脱出")) {
            selectMoveChild();
            return;
        }

        if (isCurrentChild("見まわす")) {
            if (mSearchControl && mSearchControl->getState() == 0)
                changeToLookAround();
            else
                setFailed();
            return;
        }

        if (is_moving) {
            if (isTargetWithinReach() || mSearchControl->getState() == 3) {
                if ((*mIsLastLineReachCheck_s == 0 || isTargetReachable()) &&
                    isTargetStillValid()) {
                    setFinished();
                    return;
                }

                sead::Vector3f pos;
                const sead::Vector3f target_pos = *getTargetPos();
                auto* nav = mActor->getNavMeshCharacter();
                if (!nav) {
                    setFailed();
                    return;
                }

                bool is_valid = false;
                {
                    auto result = nav->queryNearestPosition(&pos, target_pos, 3.0f);
                    is_valid = result.isValid();
                }
                if (!is_valid) {
                    setFailed();
                    return;
                }
            }

            if (getCurrentChild()->isFailed() && mSearchControl->getState() == -1) {
                if (!isCurrentChild("直進")) {
                    selectMoveChild();
                    return;
                }

                mTimer.reset(*mRepathTime_s);
                trySetGoalToClosestNavMeshPos();
                changeToLookAround();
                return;
            }

            if (!getCurrentChild()->isFinished()) {
                setFailed();
                return;
            }
            if (!isCurrentChild("移動")) {
                setFailed();
                return;
            }
            if (isTargetWithinReach()) {
                setFailed();
                return;
            }
            if (mSearchControl->getState() == 0)
                return;

            // Search for a new path towards the target position.
            mTimer.reset(*mRepathTime_s);
            trySetGoalToClosestNavMeshPos();
            const sead::Vector3f target_pos = *getTargetPos();
            mSearchControl->setState(-1);
            mTimer.reset(*mRepathTime_s);

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("移動", &pack);

            getCurrentChild()->setDynamicParam(*getTargetPos(), "TargetPos");
            return;
        }
    } else if (is_moving) {
        if (getCurrentChild()->isChangeable() &&
            (isTargetWithinReach() || mSearchControl->getState() == 3)) {
            const bool is_still_valid = isTargetStillValid();
            const bool is_reachable = *mIsLastLineReachCheck_s == 0 || isTargetReachable();
            if (is_still_valid && is_reachable) {
                setFinished();
                return;
            }

            sead::Vector3f pos;
            const sead::Vector3f target_pos = *getTargetPos();
            auto* nav = mActor->getNavMeshCharacter();
            if (!nav) {
                setFailed();
                return;
            }

            bool is_valid = false;
            {
                auto result = nav->queryNearestPosition(&pos, target_pos, 3.0f);
                is_valid = result.isValid();
            }
            if (!is_valid) {
                setFailed();
                return;
            }

            const s32 state = mSearchControl->getState();
            if (state == -1) {
                selectMoveChild();
                return;
            }
            if (state == 3) {
                setFinished();
                return;
            }
        }

        // The search ended too far away from the actor while it is already moving.
        if (getCurrentChild()->isChangeable()) {
            if (auto* nav = mActor->getNavMeshCharacter()) {
                if (nav->getSearchResultValue() >= *mTooFarDist_s && isCurrentChild("移動")) {
                    setFailed();
                    return;
                }
            }
        }

        if (mSearchControl->getJumpState() == 1) {
            changeToJumpChild();
            return;
        }

        // A path to the target was found: make the move child head for the goal.
        if (mSearchControl->getState() == 1) {
            auto* nav = mActor->getNavMeshCharacter();
            if (nav) {
                const sead::Vector3f goal = nav->getSearchGoalPos();
                if (!goal.isNan()) {
                    const bool is_current_child_move = isCurrentChild("移動");
                    mSearchControl->setState(-1);
                    mTimer.reset(*mRepathTime_s);

                    if (is_current_child_move) {
                        getCurrentChild()->setDynamicParam(goal, "TargetPos");
                    } else {
                        ksys::act::ai::InlineParamPack pack;
                        pack.addVec3(goal, "TargetPos", -1);
                        changeChild("移動", &pack);
                    }
                    return;
                }
            }
        }

        // Nothing could be found for a while: look around for a new target.
        if (mSearchControl->getState() == 2) {
            changeToLookAround();
            return;
        }

        if (mTimer.value <= sead::Mathf::epsilon()) {
            selectMoveChild();
            return;
        }

        mTimer.update();

        // Only the "直進" child keeps following the target position while it moves.
        if (!isCurrentChild("直進"))
            return;

        getCurrentChild()->setDynamicParam(*getTargetPos(), "TargetPos");
        return;
    }

    // Without a move child the actor can only look around for a new target or wait.
    if (isCurrentChild("見まわす")) {
        if (mSearchControl->getState() != 1)
            return;

        auto* nav = mActor->getNavMeshCharacter();
        if (!nav)
            return;

        const sead::Vector3f goal = nav->getSearchGoalPos();
        if (goal.isNan())
            return;

        nav = mActor->getNavMeshCharacter();
        if (nav && nav->getSearchResultValue() >= *mTooFarDist_s) {
            setFailed();
            return;
        }

        mSearchControl->setState(-1);
        mTimer.reset(*mRepathTime_s);

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(goal, "TargetPos", -1);
        changeChild("移動", &pack);
        return;
    }

    if (isCurrentChild("待機")) {
        if (isTargetWithinReach() || mSearchControl->getState() == 3) {
            if (*mIsLastLineReachCheck_s == 0 || isTargetReachable())
                setFinished();
            return;
        }

        selectMoveChild();
    }
}

}  // namespace uking::ai

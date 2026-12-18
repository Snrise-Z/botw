#include "Game/Actor/AI/aiEnemyHide.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNavSearchControl.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

EnemyHide::EnemyHide(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyHide::~EnemyHide() {
    EnemyHideMgr::instance()->releaseHidePosition(mActor);
}

bool EnemyHide::init_(sead::Heap* heap) {
    requestEnemyNavSearchControl(mActor);
    return true;
}

void EnemyHide::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mSearchControl = getEnemyNavSearchControl(actor);

    auto* nav = actor->getNavMeshCharacter();
    if (!nav) {
        setFailed();
        changeChild("待機", nullptr);
        return;
    }

    if (!nav->mHavokAI)
        ksys::phys::HavokAI::instance()->unregisterCharacter(nav);

    if (mSearchControl && mSearchControl->getImpl())
        mSearchControl->getImpl()->setGoalDistanceTolerance(0.2f);

    mHidePositions.clear();

    if (collectFreeHidePositions() == 2 && !mHidePositions.isEmpty()) {
        auto* control = mSearchControl;
        if (control && control->getImpl()) {
            const auto end = mHidePositions.positionsEnd();
            const auto begin = mHidePositions.positionsBegin();
            control->getImpl()->setTargetPositions(begin, end);
            control->setState(0);
        }
    }

    changeChild("見まわす", nullptr);
    EnemyHideMgr::instance()->releaseHidePosition(mActor);
}

void EnemyHide::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyHide::loadParams_() {
    if (mActor->getParam()) {
        getDynamicParam(&mTargetPos_d, "TargetPos");
        getStaticParam(&mTurnStartAng_s, "TurnStartAng");
        getStaticParam(&mRepathTime_s, "RepathTime");
    }
}

s32 EnemyHide::collectFreeHidePositions() {
    mHidePositions.clear();

    EnemyHideMgr::HidePointList candidate_list;
    if (!collectEnemyHideLinkPos(mActor, &candidate_list))
        return -1;

    return EnemyHideMgr::instance()->collectFreeHidePositions(
        mActor, mActor->getNavMeshCharacter(), &candidate_list, &mHidePositions, 3.0f);
}

bool EnemyHide::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void EnemyHide::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("隠れる")) {
            setFinished();
            changeChild("待機", nullptr);
            return;
        }
        if (isCurrentChild("見まわす")) {
            setFailed();
            changeChild("待機", nullptr);
            return;
        }
        if (isCurrentChild("回転")) {
            mTimer.reset(*mRepathTime_s);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mTargetPos, "TargetPos", -1);
            changeChild("隠れる", &pack);
            return;
        }
    }

    if (!getCurrentChild()->isChangeable())
        return;

    if (isCurrentChild("隠れる")) {
        auto* control = mSearchControl;
        if (control) {
            const s32 state = control->getState();
            if (state == 3) {
                setFinished();
                changeChild("待機", nullptr);
                return;
            }
            if (state == 2) {
                setFailed();
                changeChild("待機", nullptr);
                return;
            }
        }

        if (mTimer.value <= sead::Mathf::epsilon()) {
            mTimer.reset(*mRepathTime_s);
            if (control && control->getImpl()) {
                control->getImpl()->setGoalPosition(mTargetPos);
                control->setState(0);
            }
            return;
        }

        mTimer.update();
        return;
    }

    if (isCurrentChild("見まわす")) {
        if (!mSearchControl || mSearchControl->getState() != 1)
            return;

        auto* nav = mActor->getNavMeshCharacter();
        if (!nav)
            return;

        const sead::Vector3f goal = nav->getSearchGoalPos();
        if (goal.isNan())
            return;

        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        if ((actor_pos - goal).length() <= 1.0f) {
            setFinished();
            changeChild("待機", nullptr);
            return;
        }

        changeToHideOrTurnTowardsHidePos(this);
    }
}

void EnemyHide::changeToLookAround() {
    if (collectFreeHidePositions() != 2 || mHidePositions.isEmpty()) {
        changeChild("見まわす", nullptr);
        return;
    }

    auto* control = mSearchControl;
    if (control && control->getImpl()) {
        const auto end = mHidePositions.positionsEnd();
        const auto begin = mHidePositions.positionsBegin();
        control->getImpl()->setTargetPositions(begin, end);
        control->setState(0);
    }

    if (!isCurrentChild("見まわす"))
        changeChild("見まわす", nullptr);
}

}  // namespace uking::ai

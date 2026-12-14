#include "Game/Actor/AI/aiEnemyMoveToGround.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNavSearchControl.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

EnemyMoveToGround::EnemyMoveToGround(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTimer(mActor, 0.0f, 0.0f) {}

EnemyMoveToGround::~EnemyMoveToGround() = default;

bool EnemyMoveToGround::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyMoveToGround::changeToFoundChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("発見", &pack);
}

void EnemyMoveToGround::changeToNotFoundChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("未発見", &pack);
}

void EnemyMoveToGround::clearNavSearchResult() {
    auto* control = getEnemyNavSearchControl(mActor);
    if (control && control->getImpl())
        control->getImpl()->resetSearchResult();
}

void EnemyMoveToGround::resetRetryTimer() {
    mTimer.reset(static_cast<f32>(*mRetryTime_s));
}

// NON_MATCHING: the stores that reset the retry timer's value and previous value are emitted in
// the opposite order; the same values are written either way.
void EnemyMoveToGround::enter_(ksys::act::ai::InlineParamPack* params) {
    resetRetryTimer();
    mState = 2;

    if (updateNavGoalNearEnemyTarget(this))
        changeToFoundChild();
    else
        changeToNotFoundChild();
}

// NON_MATCHING: the child's vtable pointer is reloaded after each branch instead of being loaded
// once before it; an instruction scheduling difference only.
void EnemyMoveToGround::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            clearNavSearchResult();
            setFailed();
            return;
        }

        if (isCurrentChild("発見")) {
            clearNavSearchResult();
            setFinished();
            return;
        }

        changeToNotFoundChild();
        return;
    }

    if (child->isChangeable() && isCurrentChild("未発見")) {
        auto* control = getEnemyNavSearchControl(mActor);
        if (control) {
            switch (mState) {
            case 1:
                // The nav search control reports 1 or 3 once a target has been found.
                if ((control->getState() | 2) == 3)
                    changeToFoundChild();
                else if (control->getState() != 0) {
                    mState = 0;
                    resetRetryTimer();
                }
                break;
            case 3:
                if ((control->getState() | 2) == 3)
                    changeToFoundChild();
                else if (control->getState() != 0) {
                    mState = 2;
                    resetRetryTimer();
                }
                break;
            default:
                if (mTimer.getValue() <= sead::Mathf::epsilon() &&
                    updateNavGoalNearEnemyTarget(this)) {
                    changeToFoundChild();
                    return;
                }
                break;
            }
        }
    }

    if (isCurrentChild("未発見")) {
        // States 0 and 2 are the ones where the retry timer is still running.
        if ((mState | 2) == 2)
            mTimer.update();

        auto* current = getCurrentChild();
        current->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
    }
}

void EnemyMoveToGround::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyMoveToGround::loadParams_() {
    getStaticParam(&mRetryTime_s, "RetryTime");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mSearchRadius_s, "SearchRadius");
}

}  // namespace uking::ai

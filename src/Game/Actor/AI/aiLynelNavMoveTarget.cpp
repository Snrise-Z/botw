#include "Game/Actor/AI/aiLynelNavMoveTarget.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelNavMoveTarget::LynelNavMoveTarget(const InitArg& arg) : LynelNavMoveNoStop(arg) {}

LynelNavMoveTarget::~LynelNavMoveTarget() = default;

bool LynelNavMoveTarget::init_(sead::Heap* heap) {
    return LynelNavMoveNoStop::init_(heap);
}

void LynelNavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    LynelNavMoveNoStop::enter_(params);
}

void LynelNavMoveTarget::leave_() {
    LynelNavMoveNoStop::leave_();
}

void LynelNavMoveTarget::loadParams_() {
    LynelNavMoveNoStop::loadParams_();
    getStaticParam(&mStopGear_s, "StopGear");
    getStaticParam(&mCliffCheckDist_s, "CliffCheckDist");
}

/// Selects a straight approach, a path or a turn towards the next move direction (0x7100493790).
bool updateMoveOrTurnToTarget(LynelNavMoveTarget* ai, bool skip_turn);

inline bool LynelNavMoveTarget::isAtStopGear() const {
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable)
        return false;
    const auto& controller = rideable->mASController;
    const s32 gear =
        controller.mRequestedGear == 0 ? controller.mCurrentGear : controller.mRequestedGear;
    return gear <= *mStopGear_s;
}

inline void LynelNavMoveTarget::changeToLookAround() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("見まわす", &pack);
}

// NON_MATCHING: At both stop-gear checks the compiler compares the selected gear and threshold
// directly instead of spilling and reloading both values.
void LynelNavMoveTarget::startMove() {
    auto* actor = mActor;
    sead::Vector3f forward;
    actor->getMtx().getBase(forward, 2);
    if (act::checkNavMeshLineOfSightAlongDir(*mCliffCheckDist_s, actor, forward, nullptr, 1,
                                             nullptr)) {
        if (updateMoveOrTurnToTarget(this, false))
            return;
        setGoalFromParams();
        if (isAtStopGear()) {
            changeToLookAround();
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("ブレーキ", &pack);
        }
    } else if (isAtStopGear() && !hasNavPath()) {
        setGoalFromParams();
        changeToLookAround();
    } else {
        LynelNavMoveNoStop::startMove();
    }
}

void LynelNavMoveTarget::calc_() {
    auto* child = getCurrentChild();
    if (isCurrentChild("ブレーキ")) {
        if (child->isFinished() || child->isFailed()) {
            if (updateMoveOrTurnToTarget(this, false))
                return;
            if (hasNavSearchFailed()) {
                resetNavSearch();
                setFailed();
            } else {
                changeToLookAround();
            }
            return;
        }
    } else if (isCurrentChild("回転")) {
        if (child->isFinished() || child->isFailed()) {
            if (act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, mTargetPos_d, nullptr,
                                                                -1)) {
                changeToGoStraight();
            } else if (hasNavPath()) {
                changeToMove();
            } else if (hasNavSearchFailed()) {
                resetNavSearch();
                setFailed();
            } else {
                changeToLookAround();
            }
        } else {
            refreshNavGoalOnInterval();
        }
        return;
    } else if (isCurrentChild("見まわす")) {
        if (child->isFinished() || child->isFailed()) {
            if (!updateMoveOrTurnToTarget(this, false)) {
                resetNavSearch();
                setFailed();
            }
            return;
        }
        if (child->isChangeable() && updateMoveOrTurnToTarget(this, false))
            return;
    } else {
        LynelNavMoveNoStop::calc_();
        return;
    }
    refreshNavGoalOnInterval();
    updateChildTargetPos();
}

bool LynelNavMoveTarget::canStop() const {
    return true;
}

}  // namespace uking::ai

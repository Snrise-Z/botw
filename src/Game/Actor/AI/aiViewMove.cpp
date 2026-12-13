#include "Game/Actor/AI/aiViewMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

ViewMove::ViewMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ViewMove::~ViewMove() = default;

bool ViewMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ViewMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isFacingTarget())
        changeToMove();
    else
        changeToTurn();
}

sead::Vector3f* ViewMove::getTargetPos() {
    return mTargetPos_d;
}

void ViewMove::changeToMove() {
    mIsWaitingToTurn = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getTargetPos(), "TargetPos", -1);
    changeChild("移動", &pack);
}

void ViewMove::changeToTurn() {
    mIsWaitingToTurn = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getTargetPos(), "TargetPos", -1);
    changeChild("回転", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the forward direction across the
// character controller gravity lookup in floating-point registers rather than general-purpose ones
// and schedules the floating-point operations in a different order; the computed values are
// identical.
bool ViewMove::isFacingTarget() {
    sead::Vector3f front_dir(mActor->getMtx()(0, 2), 0.0f, mActor->getMtx()(2, 2));
    front_dir.normalize();

    sead::Vector3f up_dir;
    if (auto* cc = mActor->getCharacterController()) {
        up_dir = -cc->mGravity;
        if (up_dir.normalize() < sead::Mathf::epsilon())
            up_dir = sead::Vector3f::ey;
    } else {
        up_dir = sead::Vector3f::ey;
    }

    sead::Vector3f dir = *getTargetPos() - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up_dir);
    dir.y = 0.0f;
    dir.normalize();

    return front_dir.dot(dir) >= sead::Mathf::cos(*mTurnStartAngle_s);
}

void ViewMove::calc_() {
    mTimer.update();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
        } else if (isCurrentChild("回転")) {
            changeToMove();
            return;
        }
    }

    if (!*mCheckOnce_s && isCurrentChild("移動")) {
        if (isFacingTarget()) {
            mIsWaitingToTurn = false;
        } else if (mIsWaitingToTurn) {
            mTimer.update();
        } else {
            mIsWaitingToTurn = true;
            const s32 wait_time = sead::GlobalRandom::instance()->getU32(3) + 4;
            mTimer.reset(wait_time);
        }

        if (child->isChangeable() && mIsWaitingToTurn && mTimer.value <= sead::Mathf::epsilon()) {
            changeToTurn();
            return;
        }
    }

    child->setDynamicParam(*getTargetPos(), "TargetPos");
}

bool ViewMove::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool ViewMove::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("移動"))
        return false;
    return getCurrentChild()->isFinished();
}

void ViewMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ViewMove::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
